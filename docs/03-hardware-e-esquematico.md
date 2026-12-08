# 03 — Hardware e esquemático

O arquivo [`Esquemático/printer_face.asc`](../Esquemático/printer_face.asc) abre no **LTspice**. O circuito é desenhado da esquerda para a direita em quatro blocos ligados por **rótulos de rede**: mesmo nome (`BTN`, `SDA`, `SCL`, `V33`, `+5V`) = mesmo fio; triângulo = GND comum.

![Esquemático](prints/esquematico.png)

## Bloco 1 — Alimentação

`V1` (5 V) existe **só na simulação**. Na bancada, o ESP32 é alimentado pelo USB; o regulador da placa gera os 3,3 V (`V33`) que alimentam a OLED.

## Bloco 2 — Botão

`SW1` liga `BTN` (GPIO4) ao GND. O firmware configura `INPUT_PULLUP` (~45 kΩ internos): solto = nível 1, apertado = nível 0. O debounce de 40 ms é feito no software.

## Bloco 3 — ESP32 DevKit

Símbolo compacto (`ESP32_FACE.asy`) só com os pinos usados: GPIO4 à esquerda, SDA/SCL à direita, VIN/3V3 em cima, GND embaixo. GPIO21/22 são o I2C padrão do ESP32; nenhum pino de strapping (0, 2, 12, 15) é usado.

## Bloco 4 — OLED I2C

SSD1306 128×64 no endereço `0x3C`. O I2C precisa de pull-ups em SDA e SCL. **R1/R2 (4,7 kΩ)** são opcionais porque quase todo módulo já traz resistores de ~10 kΩ.

**Conta rápida:** com 4,7 kΩ em paralelo com 10 kΩ, o pull-up efetivo fica em ~3,2 kΩ. A corrente quando a linha está em 0 é 3,3 V / 3,2 kΩ ≈ 1 mA, bem abaixo dos 3 mA que o padrão I2C permite. O firmware usa 400 kHz.

## Simular no LTspice

1. Mantenha juntos na pasta `Esquemático/`: `printer_face.asc`, `ESP32_FACE.asy`, `OLED_I2C.asy`, `BTN.asy` e `modelos_simulacao.lib`.
2. Abra o `.asc` e rode (**Run**). A diretiva `.op` calcula o ponto de operação usando os modelos simplificados de `modelos_simulacao.lib`.
3. Confira: `+5V` = 5 V, `V33` = 3,3 V, `BTN` ≈ 3,3 V (botão solto), `SDA`/`SCL` ≈ 3,3 V (barramento em repouso).

> Os modelos não representam o chip real; servem para o esquema "fechar" e mostrar as tensões de alimentação e os pull-ups.

## Conferir sem abrir o LTspice

```bash
python tools/asc_render.py "Esquemático/printer_face.asc" -o docs/prints/esquematico.png
```

O script desenha o esquemático em PNG e aponta fios soltos, diagonais e textos sobrepostos.
