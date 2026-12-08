#!/usr/bin/env python3
"""
oled_preview.py — gera PNGs ILUSTRATIVOS das telas da OLED (128x64) do Printer Face,
reproduzindo com PIL as mesmas primitivas que desenharCarinha()/desenharDetalhes()
usam no sketch (Adafruit GFX). Não é captura da placa: serve para a documentação.

Uso:
    python tools/oled_preview.py            # gera docs/prints/telas_oled.png e tela_detalhes.png
"""
import os

from PIL import Image, ImageDraw, ImageFont

W, H = 128, 64
OLHO_E_X, OLHO_D_X, OLHO_Y = 38, 90, 26
ESCALA = 4
COR_PIXEL = (120, 200, 255)       # OLED azul-clara
COR_FUNDO = (8, 10, 16)


class Oled:
    """Imitação mínima da API Adafruit GFX usada no sketch (coordenadas da tela 128x64)."""

    def __init__(self, fator=1):
        # fator 2: canvas 256x128 só para texto (a fonte do PIL é mais alta que a 5x7 da GFX)
        self.img = Image.new("1", (W * fator, H * fator), 0)
        self.d = ImageDraw.Draw(self.img)
        self.fonte = ImageFont.load_default()

    def fillRoundRect(self, x, y, w, h, r, c=1):
        self.d.rounded_rectangle([x, y, x + w - 1, y + h - 1], radius=max(0, r), fill=c)

    def fillRect(self, x, y, w, h, c=1):
        if w > 0 and h > 0:
            self.d.rectangle([x, y, x + w - 1, y + h - 1], fill=c)

    def drawRect(self, x, y, w, h, c=1):
        self.d.rectangle([x, y, x + w - 1, y + h - 1], outline=c)

    def drawLine(self, x0, y0, x1, y1, c=1):
        self.d.line([x0, y0, x1, y1], fill=c)

    def fillCircle(self, x, y, r, c=1):
        self.d.ellipse([x - r, y - r, x + r, y + r], fill=c)

    def fillTriangle(self, x0, y0, x1, y1, x2, y2, c=1):
        self.d.polygon([(x0, y0), (x1, y1), (x2, y2)], fill=c)

    def text(self, x, y, t):
        self.d.text((x, y - 2), t, fill=1, font=self.fonte)

    def largura(self, t):
        b = self.d.textbbox((0, 0), t, font=self.fonte)
        return b[2] - b[0]

    def textoCentro(self, t, y):
        self.text((W - self.largura(t)) // 2, y, t)


# ------------------------------------------------------------- mesmas funções do .ino
def olhoSolido(o, cx, h, dx=0):
    h = max(h, 3)
    r = h // 2 if h < 16 else 8
    o.fillRoundRect(cx - 13 + dx, OLHO_Y - h // 2, 26, h, r)


def olhosX(o, cx):
    for k in (-1, 0, 1):
        o.drawLine(cx - 10, OLHO_Y - 10 + k, cx + 10, OLHO_Y + 10 + k)
        o.drawLine(cx - 10, OLHO_Y + 10 + k, cx + 10, OLHO_Y - 10 + k)


def olhoFeliz(o, cx):
    for k in (-1, 0, 1):
        o.drawLine(cx - 11, OLHO_Y + 7 + k, cx, OLHO_Y - 6 + k)
        o.drawLine(cx, OLHO_Y - 6 + k, cx + 11, OLHO_Y + 7 + k)


def bocaSorriso(o):
    o.fillCircle(64, 42, 9)
    o.fillRect(52, 30, 26, 12, 0)


def bocaTriste(o):
    o.fillCircle(64, 54, 9)
    o.fillRect(52, 54, 26, 10, 0)


def bocaReta(o, largura):
    o.fillRect(64 - largura // 2, 46, largura, 3)


def barraProgresso(o, pct):
    o.drawRect(4, 57, 120, 6)
    o.fillRect(6, 59, (116 * pct) // 100, 2)


def dormindo(o):
    olhoSolido(o, OLHO_E_X, 3); olhoSolido(o, OLHO_D_X, 3)
    o.text(106, 10, "Z")
    o.textoCentro("aguardando a A1...", 54)


def ociosa(o):
    olhoSolido(o, OLHO_E_X, 26); olhoSolido(o, OLHO_D_X, 26)
    bocaReta(o, 10)


def esquentando(o):
    olhoSolido(o, OLHO_E_X, 16); olhoSolido(o, OLHO_D_X, 16)
    bocaReta(o, 14)
    o.fillCircle(116, 15, 2)
    o.fillTriangle(116, 8, 113, 14, 119, 14)
    o.textoCentro("Bico 185/220C", 54)


def trabalhando(o):
    dx, altura = 4, 24
    olhoSolido(o, OLHO_E_X, altura, dx); olhoSolido(o, OLHO_D_X, altura, dx)
    topo = OLHO_Y - altura // 2
    o.fillTriangle(OLHO_E_X - 14 + dx, topo - 1, OLHO_E_X + 14 + dx, topo - 1, OLHO_E_X + 14 + dx, topo + 9, 0)
    o.fillTriangle(OLHO_D_X - 14 + dx, topo - 1, OLHO_D_X + 14 + dx, topo - 1, OLHO_D_X - 14 + dx, topo + 9, 0)
    bocaReta(o, 8)
    o.text(0, 0, "37%")
    t = "1h23"
    o.text(W - o.largura(t), 0, t)
    barraProgresso(o, 37)


def pausada(o):
    olhoSolido(o, OLHO_E_X, 26, 4); olhoSolido(o, OLHO_D_X, 26, 4)
    o.fillCircle(64, 47, 4); o.fillCircle(64, 47, 2, 0)
    o.fillRect(112, 0, 4, 12); o.fillRect(120, 0, 4, 12)
    o.textoCentro("pausada", 54)


def feliz(o):
    olhoFeliz(o, OLHO_E_X); olhoFeliz(o, OLHO_D_X)
    bocaSorriso(o)
    o.text(6, 6, "*"); o.text(118, 8, "*")


def erro(o):
    olhosX(o, OLHO_E_X); olhosX(o, OLHO_D_X)
    bocaTriste(o)


def cancelada(o):
    olhoSolido(o, OLHO_E_X, 4); olhoSolido(o, OLHO_D_X, 4)
    bocaReta(o, 14)
    o.textoCentro("cancelada", 54)


def detalhes(o):
    linhas = ["A1: RUNNING  37%", "Camada 42/118", "Falta: 1h23", "Bico: 219/220 C",
              "Mesa: 64/65 C", "Erro: 0", "Wi-Fi: -52 dBm", "MQTT: ok"]
    for i, l in enumerate(linhas):
        o.text(4, i * 16 + 2, l)          # canvas 2x: linha de 8 px = 16


TELAS = [("Dormindo", dormindo), ("Ociosa", ociosa), ("Esquentando", esquentando),
         ("Trabalhando", trabalhando), ("Pausada", pausada), ("Feliz", feliz),
         ("Cancelada", cancelada), ("Erro", erro)]


# ------------------------------------------------------------- composição
def painel(fn, legenda, fonte_leg, fator=1):
    o = Oled(fator)
    fn(o)
    tela = o.img.resize((W * ESCALA, H * ESCALA), Image.NEAREST)
    cor = Image.new("RGB", tela.size, COR_FUNDO)
    cor.paste(Image.new("RGB", tela.size, COR_PIXEL), mask=tela)
    borda, rodape = 16, 40
    p = Image.new("RGB", (cor.width + 2 * borda, cor.height + 2 * borda + rodape), (30, 32, 38))
    p.paste(cor, (borda, borda))
    d = ImageDraw.Draw(p)
    tw = d.textbbox((0, 0), legenda, font=fonte_leg)[2]
    d.text(((p.width - tw) // 2, cor.height + 2 * borda + 4), legenda, fill=(230, 230, 230), font=fonte_leg)
    return p


def fonte(tam):
    for nome in ("DejaVuSans.ttf", "arial.ttf", "C:/Windows/Fonts/arial.ttf"):
        try:
            return ImageFont.truetype(nome, tam)
        except OSError:
            pass
    return ImageFont.load_default()


def main():
    raiz = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    saida = os.path.join(raiz, "docs", "prints")
    os.makedirs(saida, exist_ok=True)
    f = fonte(24)
    paineis = [painel(fn, nome, f) for nome, fn in TELAS]
    cols, gap = 4, 12
    pw, ph = paineis[0].size
    grade = Image.new("RGB", (cols * pw + (cols + 1) * gap, 2 * ph + 3 * gap), (255, 255, 255))
    for i, p in enumerate(paineis):
        grade.paste(p, (gap + (i % cols) * (pw + gap), gap + (i // cols) * (ph + gap)))
    grade.save(os.path.join(saida, "telas_oled.png"))
    painel(detalhes, "Tela de detalhes (botao GPIO4)", f, fator=2).save(os.path.join(saida, "tela_detalhes.png"))
    print("PNGs em", saida)


if __name__ == "__main__":
    main()
