# 05 — Build e ambiente

## Arduino IDE

1. Instale o **Arduino IDE 2.x**.
2. Em *Gerenciador de Placas*, instale **esp32 (Espressif)**, versão **3.x** (o CI usa a 3.1.1).
3. Em *Gerenciador de Bibliotecas*, instale as versões da Tabela 1.

**Tabela 1 — Bibliotecas (iguais ao `sketch_printer_face/sketch.yaml`)**

| Biblioteca | Versão | Para quê |
|---|---|---|
| Adafruit GFX Library | 1.11.11 | Primitivas de desenho |
| Adafruit SSD1306 | 2.5.13 | Driver da OLED |
| Adafruit BusIO | 1.16.2 | Dependência das duas acima |
| PubSubClient | 2.8 | Cliente MQTT |
| ArduinoJson | 7.4.2 | Parse do relatório com filtro |

## Credenciais (`secrets.h`)

1. Copie `sketch_printer_face/secrets_example.h` para `sketch_printer_face/secrets.h`.
2. Preencha:
   - `WIFI_SSID` / `WIFI_SENHA` — rede **2,4 GHz**;
   - `A1_IP` — IP da impressora (reserve no roteador);
   - `A1_SERIAL` — número de série (tela da A1 ou app);
   - `A1_CODIGO_ACESSO` — código de acesso do **modo LAN** (tela da A1 → Rede).
3. O `secrets.h` está no `.gitignore`: **nunca** suba esse arquivo — o repositório é público.

## Upload

1. Abra `sketch_printer_face/sketch_printer_face.ino` (o IDE compila `a1_parser.cpp` e `humor.cpp` da mesma pasta automaticamente).
2. *Tools → Board → ESP32 Dev Module*, partição padrão, porta COM do ESP32.
3. **Upload** (`Ctrl+U`). Abra o Serial Monitor em 115200 baud para ver avisos (por exemplo, OLED não encontrada).

## Linha de comando (igual ao CI)

```bash
cp sketch_printer_face/secrets_example.h sketch_printer_face/secrets.h   # se ainda não existir
arduino-cli compile --profile ci sketch_printer_face
```

O perfil `ci` do `sketch.yaml` instala o core e as bibliotecas nas versões fixadas.
