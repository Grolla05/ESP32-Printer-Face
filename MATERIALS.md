# 🧰 Lista de Materiais — Printer Face

Tudo o que é preciso para montar a carinha da impressora 3D (ESP32 + OLED lendo o estado da Bambu Lab A1).

**Legenda:** ✅ essencial · ➕ opcional · 🔮 extensão futura · 📦 já no estoque (segundo o roadmap de ESP32 do vault)

---

## 1. Eletrônica

### ✅ Essenciais

| Qtd | Componente | Especificação | Função no projeto | Estoque |
|:---:|---|---|---|:---:|
| 1x | Placa ESP32 DevKit | ESP32-WROOM-32 (30 ou 38 pinos), Wi-Fi 2,4 GHz | Conecta na A1 por MQTT/TLS e desenha a carinha | 📦 |
| 1x | Display OLED | SSD1306 0,96" 128×64, **I2C**, endereço `0x3C` | Mostra a carinha, o progresso e a tela de detalhes | 📦 |
| 1x | Botão tátil (push button) | 6×6 mm, normalmente aberto | Alterna entre a carinha e os detalhes (GPIO4 → GND) | 📦 |
| 1x | Cabo USB de dados | Conector da sua placa (micro-USB ou USB-C) | Gravar o firmware e alimentar | — |
| 1x | Fonte USB 5 V | ≥ 1 A (carregador de celular ou power bank) | Alimenta o ESP32 e a OLED | — |
| 4+ | Jumpers Dupont | Fêmea-fêmea (ou macho-fêmea, conforme a placa) | OLED: VCC, GND, SDA, SCL; botão: GPIO4 e GND | — |

### ➕ Opcionais

| Qtd | Componente | Especificação | Função | Estoque |
|:---:|---|---|---|:---:|
| 2x | Resistores | 4,7 kΩ | Pull-up de SDA/SCL (a maioria dos módulos OLED já traz) | 📦 |
| 1x | Protoboard mini | 400 pontos (ou 170 pontos) | Montagem de bancada antes do case | — |
| 1x | Capacitor eletrolítico | 100–470 µF / 10 V | Estabiliza a alimentação nos picos de Wi-Fi do ESP32 | 📦 |
| 1x | Conector JST-PH | 2 pinos, 2,0 mm, macho + fêmea | Cabo de alimentação destacável do case | — |
| 1x | Cabo flexível de silicone | 24–26 AWG, vermelho e preto | Alimentação até o case se ele ficar no cabeçote | — |

### 🔮 Extensões futuras (não usadas no firmware atual)

| Qtd | Componente | Para quê | Estoque |
|:---:|---|---|:---:|
| 1x | Buzzer | Bipe ao terminar ou falhar a impressão | 📦 |
| 1x | LDR + resistor 10 kΩ | Brilho automático da OLED conforme a luz do ambiente | 📦 |
| 1x | Display redondo 1,28" GC9A01 (SPI) | Versão com display redondo, como na foto de referência | — |

> **Sobre o display redondo:** a foto de referência usa uma tela redonda. Telas redondas coloridas (GC9A01) são TFT, não OLED. Com a SSD1306 o projeto funciona com o que você já tem. Trocar para a GC9A01 muda a biblioteca gráfica e a pinagem (SPI em vez de I2C).

---

## 2. Parte mecânica (case e fixação)

| Qtd | Item | Especificação | Observação |
|:---:|---|---|---|
| 1x | Case impresso em 3D | Corpo + tampa com janela para a OLED, saída para o USB | Modelar no Fusion e fatiar no Bambu Studio (fluxo `generate-bambu`) |
| ~50 g | Filamento | PLA ou PETG (branco/cinza, como na foto) | Do próprio estoque do Bubble Studio |
| 2–4x | Parafusos | M2 × 6 mm (placa/OLED) e M3 × 8 mm (tampa) | Dependem do desenho do case |
| 1x | Fita dupla face ou velcro | Espuma 3M ou similar | Fixar o case na moldura ou na lateral |
| 2–3x | Abraçadeiras de nylon | 2,5 mm × 100 mm | Prender o cabo na estrutura |
| 1x | Espiral/organizador de cabo | 6–8 mm | Proteger o cabo se ele acompanhar o movimento do cabeçote |

> A A1 move o cabeçote no eixo X. Se o case for no cabeçote, o cabo sofre flexão e vibração, e o peso extra pode afetar a impressão. A alternativa mais segura é fixar o case na moldura ou na lateral, com o cabo curto.

---

## 3. Ferramentas

| Item | Observação |
|---|---|
| Ferro de solda + estanho | Só se não for usar jumpers/conectores |
| Alicate de corte e descascador de fios | Para o cabo de alimentação |
| Chaves de fenda pequenas (Phillips) | Parafusos M2/M3 |
| Multímetro | Conferir 5 V e 3,3 V antes de ligar a OLED |

---

## 4. Software e bibliotecas

| Item | Versão sugerida | Observação |
|---|---|---|
| Arduino IDE | 2.x | — |
| Pacote de placas **esp32 (Espressif)** | 3.1.1 (testado no CI) | Gerenciador de Placas; selecionar `ESP32 Dev Module` |
| Adafruit GFX Library | 1.11.11 | Desenho da carinha |
| Adafruit SSD1306 | 2.5.13 | Driver da OLED |
| Adafruit BusIO | 1.16.2 | Dependência das duas acima |
| PubSubClient | 2.8 | Cliente MQTT |
| ArduinoJson | **7.4.2** | Parse do JSON da A1 com filtro |

---

## 5. Dados da impressora (não é compra, mas é necessário)

| Dado | Onde achar | Observação |
|---|---|---|
| IP da A1 | Tela da impressora → Rede | Reserve o IP fixo no roteador |
| Número de série | Tela da impressora → Dispositivo | Usado no tópico `device/<serial>/report` |
| Código de acesso (LAN) | Tela da impressora → Rede | Fica em `secrets.h`, **nunca no Git** |
| Modo LAN ativo | Já usado pelo backend do Bubble Studio | O MQTT local usa o código de acesso desse modo |
| Wi-Fi 2,4 GHz | Roteador | O ESP32 não conecta em 5 GHz |
