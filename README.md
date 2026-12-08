<div align="center">

<img src="docs/prints/esquematico.png" alt="Esquemático do Printer Face" width="720">

# Printer Face

**Uma carinha em OLED para a impressora 3D: o ESP32 lê o estado da Bambu Lab A1 por MQTT/TLS na rede local e muda de expressão conforme a impressão.**

[![CI](https://github.com/Grolla05/ESP32-Printer-Face/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-Printer-Face/actions/workflows/ci.yml)
![ESP32](https://img.shields.io/badge/placa-ESP32-red)
![Arduino](https://img.shields.io/badge/framework-Arduino%20(C%2B%2B)-teal)
![LTspice](https://img.shields.io/badge/esquem%C3%A1tico-LTspice-blue)
[![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-green)](LICENSE)

[**🔌 Esquemático**](Esquemático/printer_face.asc) · [**📖 Documentação**](docs/README.md) · [**🛠️ Guia de montagem**](docs/02-guia-de-montagem.md)

</div>

---

## 👋 Bem-vindo

O **Printer Face** é um display de feedback para a impressora 3D: dorme quando está desconectado, sua enquanto o bico aquece, fica concentrado durante a impressão (com progresso e tempo restante), feliz ao terminar e triste se algo falha. Ele usa o **Wi-Fi com TLS** do ESP32 para assinar o relatório MQTT da **Bambu Lab A1** em modo LAN, sem depender de PC ligado. É o projeto #18 do roadmap **ESP32 Projects**.

## 📸 Telas

| Esquemático (LTspice) | Tela de detalhes (OLED) |
| :---: | :---: |
| ![Esquemático](docs/prints/esquematico.png) | ![Tela de detalhes](docs/prints/tela_detalhes.png) |

| Os 8 humores da carinha (OLED 128×64) |
| :---: |
| ![Humores da carinha](docs/prints/telas_oled.png) |

> Todos os prints estão em [docs/prints/](docs/prints/). As telas da OLED são ilustrações geradas por [`tools/oled_preview.py`](tools/oled_preview.py) com as mesmas primitivas do firmware. Fotos da montagem real ficam em [circuit_images/](circuit_images/) (pendente).

## ✨ Destaques

- Conexão direta com a A1 por **MQTT sobre TLS** (porta `8883`, modo LAN), somente leitura: o único comando é o `pushall`
- **Filtro do ArduinoJson** para o relatório de vários KB caber na RAM, juntando os **deltas** que a A1 manda
- Máquina de **8 humores** desenhada com primitivas do Adafruit GFX, sem bitmaps, a ~20 quadros por segundo
- Lógica em C++ puro (`humor.cpp`, `a1_parser.cpp`) com **31 testes Unity** usando relatórios JSON reais da A1
- **CI** no GitHub Actions: roda os testes e compila o firmware para ESP32 em todo push

## 🚀 Começar

**Montar:** ESP32, OLED SSD1306 I2C e um botão, seguindo o [guia de montagem](docs/02-guia-de-montagem.md).

**Gravar:** copie `sketch_printer_face/secrets_example.h` para `secrets.h`, preencha Wi-Fi, IP, número de série e código de acesso da A1, abra `sketch_printer_face/sketch_printer_face.ino` no Arduino IDE (placa *ESP32 Dev Module*, core 3.x) e envie. Bibliotecas e versões em [docs/05-build-e-ambiente.md](docs/05-build-e-ambiente.md).

**Testar no PC:** `make -C tests` (Linux/CI) ou `mingw32-make -C tests` (Windows/MSYS2).

## 📚 Documentação

Toda a parte técnica está em [**docs/**](docs/README.md): [visão geral](docs/01-visao-geral.md), [guia de montagem](docs/02-guia-de-montagem.md), [hardware e esquemático](docs/03-hardware-e-esquematico.md), [arquitetura do firmware](docs/04-arquitetura.md), [build e ambiente](docs/05-build-e-ambiente.md), [testes](docs/06-testes.md), [solução de problemas](docs/07-solucao-de-problemas.md) e [como contribuir](docs/09-contribuindo.md). A lista completa de materiais está em [MATERIALS.md](MATERIALS.md).

## 👥 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Parte do portfólio **ESP32 Projects** · [Licença MIT](LICENSE)

</div>
