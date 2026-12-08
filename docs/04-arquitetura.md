# 04 — Arquitetura do firmware

## Divisão em módulos

A regra é simples: **toda decisão fica em C++ puro**, sem `Arduino.h`, com o tempo entrando como parâmetro. O `.ino` só mexe em hardware, rede e desenho. Assim a lógica roda no PC com testes ([06](06-testes.md)).

**Tabela 1 — Arquivos de `sketch_printer_face/`**

| Arquivo | Tipo | Papel |
|---|---|---|
| `a1_parser.h/.cpp` | C++ puro | `EstadoA1` e `a1AplicarRelatorio(est, payload, tamanho, agora)`: filtro ArduinoJson, deltas, marca o fim da impressão |
| `humor.h/.cpp` | C++ puro | `Humor`, `calcularHumor(est, conectado, agora)`, constantes de tempo e limiares |
| `sketch_printer_face.ino` | Arduino | Wi-Fi, MQTT/TLS, botão, desenho na OLED, laço com `millis()` |
| `secrets_example.h` | Config | Modelo das credenciais (o `secrets.h` real não é versionado) |
| `sketch.yaml` | Config | Core e bibliotecas fixados para o CI |

**Figura 1 — Dependências**

```mermaid
flowchart TD
    INO["sketch_printer_face.ino"] --> PARSER["a1_parser.h/.cpp"]
    INO --> HUMOR["humor.h/.cpp"]
    HUMOR --> PARSER
    PARSER --> AJ["ArduinoJson 7"]
    INO --> LIBS["WiFiClientSecure · PubSubClient · Adafruit SSD1306/GFX"]
```

## Parsing do relatório (`a1_parser`)

O relatório completo da A1 tem vários KB (AMS, HMS, câmera...). O parser usa um **filtro** do ArduinoJson que guarda só 10 campos de `print`: `gcode_state`, `mc_percent`, `layer_num`, `total_layer_num`, `mc_remaining_time`, `print_error`, `nozzle_temper`, `nozzle_target_temper`, `bed_temper`, `bed_target_temper`.

Como a A1 manda **deltas**, cada campo só é atualizado se veio na mensagem e com o tipo certo. O retorno diz o que aconteceu:

| Retorno | Quando | Efeito |
|---|---|---|
| `A1_OK` | Mensagem com `print` | Estado atualizado |
| `A1_SEM_PRINT` | JSON de outro tipo (`info`, `system`...) | Ignorada |
| `A1_JSON_INVALIDO` | Truncado ou sem memória | Ignorada, estado intacto |

Ao ver `FINISH` pela primeira vez (inclusive se já for a primeira mensagem), o parser grava `fimEm = agora`; `FINISH` repetido no `pushall` periódico não reinicia a contagem.

## Máquina de humor (`humor`)

**Figura 2 — Decisão do humor**

```mermaid
flowchart TD
    S{"MQTT conectado<br/>e já recebeu?"} -- não --> D["Dormindo"]
    S -- sim --> F{"gcode_state"}
    F -- PREPARE --> Q["Esquentando"]
    F -- RUNNING --> R{"camada ≤ 1 e<br/>bico < alvo − 8 °C?"}
    R -- sim --> Q
    R -- não --> T["Trabalhando"]
    F -- PAUSE --> P["Pausada"]
    F -- FINISH --> X{"agora − fimEm<br/>&lt; 10 min?"}
    X -- sim --> HF["Feliz"]
    X -- não --> O["Ociosa"]
    F -- FAILED --> E{"print_error =<br/>50348044?"}
    E -- sim --> C["Cancelada"]
    E -- não --> ER["Erro"]
    F -- "IDLE / outra" --> O
```

A conta `agora - fimEm` é feita em `uint32_t`, então continua certa quando o `millis()` dá a volta (~49 dias).

## Rede

- **Wi-Fi** não bloqueante: nova tentativa a cada 10 s.
- **MQTT/TLS**: `WiFiClientSecure` com `setInsecure()` (o certificado da A1 é autoassinado), nova tentativa a cada 5 s, buffer de 16 KB, keep-alive 30 s.
- **`pushall`** ao conectar e a cada 5 min (`PUSHALL_INTERVALO`).
- O laço nunca usa `delay()`: tudo é agendado com `millis()` (quadro a cada 50 ms).

## Personalização

| Constante | Arquivo | Padrão |
|---|---|---|
| `FELIZ_DURACAO_MS` | `humor.h` | 10 min |
| `ERRO_CANCELADO` | `humor.h` | `50348044` |
| `BICO_FRIO_MARGEM` | `humor.h` | 8 °C |
| `PUSHALL_INTERVALO` | `.ino` | 5 min |
| `DETALHES_TIMEOUT_MS` | `.ino` | 15 s |
| `MQTT_BUFFER_BYTES` | `.ino` | 16 KB |
| `OLED_ENDERECO` | `.ino` | `0x3C` |
| `PIN_SDA`, `PIN_SCL`, `PIN_BOTAO` | `.ino` | 21, 22, 4 |
