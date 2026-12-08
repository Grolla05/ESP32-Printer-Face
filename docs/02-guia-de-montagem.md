# 02 — Guia de montagem

## Peças

**Tabela 1 — Lista de peças** (lista completa em [MATERIALS.md](../MATERIALS.md))

| Qtd | Componente | Especificação |
|:---:|---|---|
| 1 | ESP32 DevKit | ESP32-WROOM-32, Wi-Fi 2,4 GHz |
| 1 | Display OLED SSD1306 | 128×64, I2C, endereço `0x3C` |
| 1 | Push button | Normalmente aberto |
| 2 | Resistor 4,7 kΩ *(opcional)* | Pull-up de SDA/SCL (muitos módulos já trazem) |
| — | Protoboard, jumpers, cabo USB, fonte 5 V | — |

## Passo a passo (siga o esquemático `Esquemático/printer_face.asc`)

1. Encaixe o ESP32 no meio da protoboard, um lado de pinos em cada metade.
2. Ligue o **GND** do ESP32 no barramento azul (−) da protoboard.
3. **OLED:** VCC no **3V3** do ESP32, GND no barramento GND, **SDA no GPIO21**, **SCL no GPIO22**.
4. *(Opcional)* Se o seu módulo OLED não tiver pull-ups: R1 4,7 kΩ entre SCL e 3V3, R2 4,7 kΩ entre SDA e 3V3.
5. **Botão:** um terminal no **GPIO4**, o outro no GND. Não precisa de resistor: o firmware liga o pull-up interno.
6. Alimente o ESP32 só pelo **USB (5 V)** — carregador ou power bank. Não puxe energia da impressora.

**Tabela 2 — Ligações**

| ESP32 | Componente |
|---|---|
| GPIO21 (SDA) | OLED SDA (+ R2 para 3V3, opcional) |
| GPIO22 (SCL) | OLED SCL (+ R1 para 3V3, opcional) |
| GPIO4 | Botão → GND |
| 3V3 | OLED VCC |
| GND | OLED GND, botão |
| USB / VIN | Fonte 5 V |

## Checklist antes de ligar

- [ ] OLED no **3V3**, não no 5 V
- [ ] SDA e SCL não invertidos (21 = SDA, 22 = SCL)
- [ ] Botão entre GPIO4 e GND (não no 3V3)
- [ ] Nenhum curto entre 3V3 e GND (meça com o multímetro)
- [ ] `secrets.h` preenchido antes do upload ([05](05-build-e-ambiente.md))

## Onde fixar

O cabeçote da A1 se move: peso extra e cabo em movimento atrapalham a impressão e desgastam o fio. Prefira uma moldura fixa ao lado da impressora (veja [MATERIALS.md](../MATERIALS.md)).
