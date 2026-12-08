<div align="center">

# 🤖 Printer Face

**Uma carinha de OLED para a impressora 3D: ESP32 lê o estado da Bambu Lab A1 por MQTT e muda de expressão conforme o que ela está fazendo**

[![Arduino](https://img.shields.io/badge/Arduino-ESP32-00979D?style=for-the-badge&logo=Arduino&logoColor=white)](https://www.arduino.cc/)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![CI](https://github.com/Grolla05/ESP32-Printer-Face/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-Printer-Face/actions/workflows/ci.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](https://choosealicense.com/licenses/mit/)

</div>

---

> **Status:** 🟡 software pronto. Firmware, esquemático e **31 testes automatizados** da lógica estão prontos, e o CI compila o firmware para ESP32 a cada push. **Falta só** montar o circuito com base no esquemático LTspice e testar na A1 real. Os pontos a conferir estão em [Limitações](#️-segurança-e-limitações).

## 📋 Descrição

O **Printer Face** é um display de feedback para a impressora 3D. Um ESP32 conecta na **Bambu Lab A1** pela rede local (MQTT sobre TLS, modo LAN), lê o estado da impressão e desenha numa OLED SSD1306 de 128×64 uma carinha que **reflete o que a impressora está realmente fazendo**: dorme quando está desconectada, fica concentrada durante a impressão (com barra de progresso e tempo restante), sua enquanto aquece, fica feliz ao terminar e triste se a impressão falha.

O ESP32 assina o tópico `device/<serial>/report` e pede o estado completo (`pushall`) ao conectar, porque a A1 só envia **deltas** depois disso. O JSON da A1 é grande, então o firmware usa um **filtro do ArduinoJson** para guardar só os campos necessários. O projeto é **somente leitura**: o único comando publicado é o `pushall`.

O mesmo protocolo já é usado pelo backend do Bubble Studio (acompanhamento ao vivo); aqui o ESP32 faz o papel de um cliente independente, sem depender do PC ligado.

---

## ⚙️ Componentes Utilizados

A lista completa, com opcionais, mecânica, ferramentas e bibliotecas, está em [`MATERIALS.md`](MATERIALS.md). Resumo do essencial:

| Quantidade | Componente | Especificação |
|:---:|---|---|
| 1x | ESP32 DevKit | ESP32-WROOM-32, Wi-Fi 2,4 GHz |
| 1x | Display OLED SSD1306 | 128×64, I2C (GPIO21 = SDA, GPIO22 = SCL), endereço `0x3C` |
| 1x | Push button | Alterna entre a carinha e os detalhes (GPIO4) |
| 2x | Resistores 4,7 kΩ *(opcional)* | Pull-up de SDA/SCL (muitos módulos já trazem) |
| — | Jumpers, cabo USB, fonte 5 V | — |

---

## 🔌 Pinagem

```
ESP32 DevKit
├── GPIO21 ↔ SDA da OLED
├── GPIO22 → SCL da OLED
├── GPIO4  ← botão  [INPUT_PULLUP, outro terminal em GND]
├── 3V3    → VCC da OLED
├── GND    → GND comum (OLED e botão)
└── USB    → alimentação 5 V (carregador ou power bank)
```

---

## 🖼️ Esquemático

O arquivo `Esquemático/printer_face.asc` abre no **LTspice** e traz o esquema dividido em módulos (alimentação, botão, ESP32, OLED), ligados por rótulos de rede (`SDA`, `SCL`, `BTN`, `V33`: mesmo nome = mesmo fio), com uma legenda "COMO MONTAR" na própria folha. O ESP32, a OLED e o botão são símbolos próprios (`.asy`) e a simulação usa modelos simplificados (`modelos_simulacao.lib`); **mantenha todos esses arquivos na mesma pasta** `Esquemático/`. Como o circuito é só digital/I2C, a simulação (`.op`) serve apenas para conferir as tensões de alimentação.

Coloque as fotos e capturas do projeto em `circuit_images/` (por exemplo `image_simulador.png` e `Circuito_real.jpg`).

---

## 😀 Humores

| Estado da A1 (`gcode_state`) | Carinha | Detalhe |
|---|---|---|
| Sem Wi-Fi/MQTT ou sem relatório | 😴 Dormindo | Mostra o que está esperando (Wi-Fi, A1) |
| `IDLE` | 🙂 Ociosa | Pisca de tempos em tempos |
| `PREPARE`, ou `RUNNING` na camada ≤ 1 com bico frio | 😅 Esquentando | Gota de suor e `Bico 185/220C` |
| `RUNNING` | 😤 Concentrada | Olhos acompanham, `%`, tempo restante e barra de progresso |
| `PAUSE` | 😮 Pausada | Ícone `||` |
| `FINISH` | 😄 Feliz | Por 10 min; depois volta a ociosa |
| `FAILED` com `print_error = 50348044` | 😑 Cancelada | Olhos achatados |
| `FAILED` (outro erro) | 😵 Erro | Olhos em X e boca triste |

O **botão** (GPIO4) alterna para uma tela de detalhes (fase, camada, tempo restante, temperaturas, erro, Wi-Fi e MQTT) que volta sozinha para a carinha após 15 s.

---

## 💻 Como Funciona

### Conexão com a A1

```
ESP32 ──Wi-Fi 2,4 GHz──► roteador ──► A1 (modo LAN)
        MQTT/TLS :8883, usuário "bblp", senha = código de acesso
        assina  device/<serial>/report
        publica device/<serial>/request   {"pushing":{"command":"pushall"}}
```

O certificado da A1 é autoassinado, então o firmware usa `setInsecure()` (sem validar o certificado). Isso é aceitável numa rede doméstica, mas não exponha a A1 fora dela.

### Parse com filtro

```cpp
JsonObject f = filtroJson["print"].to<JsonObject>();
f["gcode_state"] = true;  f["mc_percent"] = true;  /* ... só o que o firmware usa */
deserializeJson(docJson, payload, tamanho, DeserializationOption::Filter(filtroJson));
```

Como a A1 manda só deltas, cada mensagem atualiza **apenas os campos presentes**; o estado completo vive na struct `EstadoA1`. Esse parsing fica em `a1_parser.cpp` (`a1AplicarRelatorio(est, payload, tamanho, agora)`), em C++ puro e sem `Arduino.h`: o `.ino` só repassa a mensagem do MQTT com `millis()`.

### Máquina de humor

`calcularHumor(est, conectado, agora)` (em `humor.cpp`) transforma o estado em um dos oito humores; `desenharCarinha()` desenha cada um com primitivas do Adafruit GFX (retângulos arredondados, linhas e círculos), sem bitmaps. O laço roda a ~20 quadros por segundo, com piscadas aleatórias e reconexão automática do Wi-Fi e do MQTT.

---

## 🧪 Testes e CI

Toda a lógica de decisão (parsing do relatório e máquina de humor) está fora do `.ino`, em C++ puro, com o tempo entrando como parâmetro. Assim ela roda no PC, sem placa, com o framework **Unity** e o **ArduinoJson 7.4.2** (mesma versão do firmware) vendorizados em `tests/vendor/`:

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

| Arquivo | Testes | O que cobre |
|---|:---:|---|
| `tests/test_humor.cpp` | 17 | Os 8 humores, `FAILED` + `50348044` = cancelada, Feliz expirando após 10 min (inclusive no overflow do `millis()`), Esquentando com camada ≤ 1 e bico frio (margem de 8 °C), `PREPARE` |
| `tests/test_a1_parser.cpp` | 14 | Relatórios reais da A1 em `tests/fixtures/`: `pushall` completo, delta parcial que não apaga campos antigos, sequência de uma impressão inteira, primeira mensagem já em `FINISH`, JSON de ~17 KB com campos extras, mensagem sem `print`, JSON truncado e tipos errados |

O **GitHub Actions** (`.github/workflows/ci.yml`) roda a suíte e compila o firmware com `arduino-cli compile --profile ci` (core ESP32 3.1.1 e bibliotecas com versão fixa em `sketch_printer_face/sketch.yaml`) em todo push e pull request.

---

## 🗂️ Estrutura dos Arquivos

```
printer_face/
├── README.md                          # Esta documentação
├── MATERIALS.md                       # Lista de materiais completa
├── post_linkedin.txt                  # Rascunho de post
├── .gitignore                         # Ignora secrets.h e artefatos de teste
├── .github/
│   ├── workflows/ci.yml               # Testes + compilação do firmware
│   └── PULL_REQUEST_TEMPLATE.md
├── Esquemático/
│   ├── printer_face.asc               # Esquema (LTspice)
│   ├── ESP32_FACE.asy, OLED_I2C.asy   # Símbolos do ESP32 e da OLED
│   ├── BTN.asy                        # Símbolo do botão
│   └── modelos_simulacao.lib          # Modelos simplificados p/ simulação
├── sketch_printer_face/
│   ├── sketch_printer_face.ino        # Firmware (hardware, rede e desenho)
│   ├── a1_parser.h / .cpp             # Parsing do relatório da A1 (C++ puro)
│   ├── humor.h / .cpp                 # Máquina de humor (C++ puro)
│   ├── sketch.yaml                    # Core e bibliotecas fixados (CI)
│   ├── secrets_example.h              # Modelo das credenciais (versionado)
│   └── secrets.h                      # Suas credenciais (NÃO versionado)
├── tests/
│   ├── test_humor.cpp, test_a1_parser.cpp
│   ├── fixtures/                      # Relatórios JSON da A1
│   ├── include/fixture.h              # Leitura das fixtures
│   ├── vendor/                        # Unity + ArduinoJson (single-file)
│   └── Makefile
└── circuit_images/                    # Fotos e capturas da montagem
```

---

## 🚀 Como Usar

1. **Instale o suporte ao ESP32** na Arduino IDE (Gerenciador de Placas → `esp32` da Espressif).
2. **Instale as bibliotecas** pelo Gerenciador de Bibliotecas: `Adafruit GFX Library`, `Adafruit SSD1306`, `Adafruit BusIO`, `PubSubClient` (2.8) e `ArduinoJson` (7.4.2). As versões testadas estão em `sketch_printer_face/sketch.yaml`.
3. **Monte o circuito** conforme a pinagem.
4. **Preencha as credenciais:** copie `sketch_printer_face/secrets_example.h` para `secrets.h` (mesma pasta) e informe Wi-Fi 2,4 GHz, IP, número de série e código de acesso da A1. Esse arquivo está no `.gitignore`; **nunca** suba-o para o GitHub.
5. **Abra o sketch:** `sketch_printer_face/sketch_printer_face.ino`.
6. **Selecione a placa:** `Tools → Board → ESP32 Dev Module` e a porta COM.
7. **Faça upload** (`Ctrl+U`).
8. **Teste:** a carinha começa dormindo ("conectando Wi-Fi...", depois "conectando na A1...") e muda para ociosa quando chegar o primeiro relatório. Inicie uma impressão para ver os demais humores.

---

## ⚠️ Segurança e Limitações

* **Credenciais:** o código de acesso da A1 e a senha do Wi-Fi ficam só em `secrets.h`. O repositório é público.
* **Somente leitura:** o firmware não pausa, cancela nem inicia impressões. Não adicione comandos sem testar com a impressora ociosa.
* **Conexões simultâneas:** não foi conferido quantos clientes MQTT a A1 aceita ao mesmo tempo (app, backend do Bubble Studio, ESP32). Se algum cair, teste um de cada vez.
* **Código de cancelamento:** `50348044` ainda não foi conferido na A1 real; se for outro código, o cancelamento aparecerá como erro (mesma ressalva do backend).
* **Tamanho do relatório:** mensagens maiores que `MQTT_BUFFER_BYTES` (16 KB) são descartadas pelo PubSubClient. Se a carinha ficar presa em "aguardando a A1", aumente o valor e confira o Serial.
* **Montagem no cabeçote:** o cabeçote da A1 se move; peso extra e cabo em movimento podem prejudicar a impressão e desgastar o fio. Veja a nota em [`MATERIALS.md`](MATERIALS.md).
* **Wi-Fi:** o ESP32 só conecta em 2,4 GHz.

---

## 🔧 Personalização

* **Tempo feliz:** `FELIZ_DURACAO_MS` (em `humor.h`).
* **Intervalo do `pushall`:** `PUSHALL_INTERVALO`.
* **Endereço da OLED:** `OLED_ENDERECO` (`0x3C` ou `0x3D`).
* **Pinos:** `PIN_SDA`, `PIN_SCL`, `PIN_BOTAO`.
* **Código de cancelamento:** `ERRO_CANCELADO` (em `humor.h`).
* **Margem do "bico frio":** `BICO_FRIO_MARGEM` (em `humor.h`).
* Depois de mexer na lógica, rode `make -C tests`.
* **Próximos passos:** buzzer ao terminar, brilho automático com LDR e versão com display redondo GC9A01 (ver [`MATERIALS.md`](MATERIALS.md)).

*Desenvolvido por Felipe Grolla*
