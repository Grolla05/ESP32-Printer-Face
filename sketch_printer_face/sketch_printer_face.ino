/*
 * Printer Face — carinha da impressora 3D (Bambu Lab A1) em ESP32 + OLED SSD1306
 * Autor: Felipe Grolla
 *
 * O ESP32 conecta na A1 por MQTT/TLS (modo LAN, porta 8883, usuário "bblp",
 * senha = código de acesso), assina device/<serial>/report e transforma o
 * estado da impressora em expressões de uma carinha na OLED.
 *
 *   GPIO21 -> SDA da OLED          GPIO22 -> SCL da OLED
 *   GPIO4  -> botão (outro lado no GND, INPUT_PULLUP): carinha <-> detalhes
 *   3V3    -> VCC da OLED          GND    -> GND comum
 *
 * Bibliotecas: Adafruit GFX, Adafruit SSD1306 (+ BusIO), PubSubClient, ArduinoJson 7.
 * Credenciais: copie secrets_example.h para secrets.h e preencha.
 *
 * Lógica testável fora do .ino (C++ puro, testes em ../tests):
 *   a1_parser.h/.cpp -> parsing do relatório da A1 (filtro ArduinoJson, deltas)
 *   humor.h/.cpp     -> máquina de humor (8 expressões)
 *
 * Somente LEITURA: o único comando publicado é o "pushall" (pedir o estado
 * completo), porque a A1 só envia deltas depois da primeira mensagem.
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "a1_parser.h"
#include "humor.h"

// ---------------------------------------------------------------- Configuração
#define OLED_LARGURA   128
#define OLED_ALTURA     64
#define OLED_ENDERECO 0x3C          // ajuste para 0x3D se o módulo for diferente

const uint8_t PIN_SDA   = 21;
const uint8_t PIN_SCL   = 22;
const uint8_t PIN_BOTAO = 4;

#define MQTT_BUFFER_BYTES   16384   // o relatório completo da A1 é grande; maior que isso é descartado
#define PUSHALL_INTERVALO   300000UL // pede o estado completo a cada 5 min (e ao conectar)
#define DETALHES_TIMEOUT_MS  15000UL // volta sozinho para a carinha
#define FRAME_MS               50UL

// FELIZ_DURACAO_MS, ERRO_CANCELADO e BICO_FRIO_MARGEM ficam em humor.h.

// ---------------------------------------------------------------- Estado
EstadoA1 est;                       // struct em a1_parser.h

Adafruit_SSD1306 display(OLED_LARGURA, OLED_ALTURA, &Wire, -1);
WiFiClientSecure wifiSeguro;
PubSubClient     mqtt(wifiSeguro);

char topicoReport[64];
char topicoRequest[64];

uint32_t ultimaTentativaWiFi = 0;
uint32_t ultimaTentativaMqtt = 0;
uint32_t ultimoPushall       = 0;
uint32_t ultimoFrame         = 0;

bool     telaDetalhes   = false;
uint32_t detalhesDesde  = 0;
bool     botaoAnterior  = true;
uint32_t botaoDebounce  = 0;

uint32_t proximaPiscada = 0;
uint32_t piscadaAte     = 0;

// ---------------------------------------------------------------- MQTT
void publicarPushall() {
  mqtt.publish(topicoRequest, A1_PAYLOAD_PUSHALL);
  ultimoPushall = millis();
}

void aoReceber(char* topico, byte* payload, unsigned int tamanho) {
  (void)topico;
  // Filtro, deltas e FINISH ficam em a1_parser.cpp (testado no PC).
  a1AplicarRelatorio(est, reinterpret_cast<const char*>(payload), tamanho, millis());
}

void garantirConexao() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - ultimaTentativaWiFi > 10000UL || ultimaTentativaWiFi == 0) {
      ultimaTentativaWiFi = millis();
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_SENHA);
    }
    return;
  }
  if (!mqtt.connected()) {
    if (millis() - ultimaTentativaMqtt < 5000UL && ultimaTentativaMqtt != 0) return;
    ultimaTentativaMqtt = millis();
    char id[40];
    snprintf(id, sizeof(id), "printer-face-%08X", (uint32_t)ESP.getEfuseMac());
    if (mqtt.connect(id, "bblp", A1_CODIGO_ACESSO)) {
      mqtt.subscribe(topicoReport);
      publicarPushall();
    }
  }
}

// ---------------------------------------------------------------- Desenho
const int OLHO_E_X = 38;
const int OLHO_D_X = 90;
const int OLHO_Y   = 26;

void olhoSolido(int cx, int h, int dx) {
  if (h < 3) h = 3;
  int r = (h < 16) ? h / 2 : 8;
  display.fillRoundRect(cx - 13 + dx, OLHO_Y - h / 2, 26, h, r, WHITE);
}

void olhosX(int cx) {                              // olho "X" (erro)
  for (int o = -1; o <= 1; o++) {
    display.drawLine(cx - 10, OLHO_Y - 10 + o, cx + 10, OLHO_Y + 10 + o, WHITE);
    display.drawLine(cx - 10, OLHO_Y + 10 + o, cx + 10, OLHO_Y - 10 + o, WHITE);
  }
}

void olhoFeliz(int cx) {                           // olho "^"
  for (int o = -1; o <= 1; o++) {
    display.drawLine(cx - 11, OLHO_Y + 7 + o, cx, OLHO_Y - 6 + o, WHITE);
    display.drawLine(cx, OLHO_Y - 6 + o, cx + 11, OLHO_Y + 7 + o, WHITE);
  }
}

void bocaSorriso() {
  display.fillCircle(64, 42, 9, WHITE);
  display.fillRect(52, 30, 26, 12, BLACK);
}

void bocaTriste() {
  display.fillCircle(64, 54, 9, WHITE);
  display.fillRect(52, 54, 26, 10, BLACK);
}

void bocaReta(int largura) {
  display.fillRect(64 - largura / 2, 46, largura, 3, WHITE);
}

void textoCentro(const char* t, int y) {
  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds(t, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((OLED_LARGURA - w) / 2, y);
  display.print(t);
}

void formatarTempo(int min, char* out, size_t n) {
  if (min >= 60) snprintf(out, n, "%dh%02d", min / 60, min % 60);
  else           snprintf(out, n, "%dmin", min);
}

void barraProgresso(int pct) {
  pct = constrain(pct, 0, 100);
  display.drawRect(4, 57, 120, 6, WHITE);
  display.fillRect(6, 59, (116 * pct) / 100, 2, WHITE);
}

void desenharCarinha(Humor h) {
  uint32_t t = millis();
  bool piscando = (t < piscadaAte);
  if (!piscando && t >= proximaPiscada) {
    piscadaAte = t + 130;
    proximaPiscada = t + random(3000, 6500);
  }
  char buf[24];
  display.setTextSize(1);
  display.setTextColor(WHITE);

  switch (h) {
    case H_DORMINDO: {
      olhoSolido(OLHO_E_X, 3, 0); olhoSolido(OLHO_D_X, 3, 0);
      int fase = (t / 700) % 3;                    // "z" subindo
      display.setCursor(96 + fase * 5, 20 - fase * 5);  display.print(fase == 2 ? "Z" : "z");
      const char* msg = (WiFi.status() != WL_CONNECTED) ? "conectando Wi-Fi..."
                       : !mqtt.connected()              ? "conectando na A1..."
                                                         : "aguardando a A1...";
      textoCentro(msg, 54);
      break;
    }
    case H_OCIOSA:
      olhoSolido(OLHO_E_X, piscando ? 3 : 26, 0);
      olhoSolido(OLHO_D_X, piscando ? 3 : 26, 0);
      bocaReta(10);
      break;

    case H_ESQUENTANDO:
      olhoSolido(OLHO_E_X, piscando ? 3 : 16, 0);
      olhoSolido(OLHO_D_X, piscando ? 3 : 16, 0);
      bocaReta(14);
      display.fillCircle(116, 14 + (t / 300) % 3, 2, WHITE);        // gota de suor
      display.fillTriangle(116, 7 + (t / 300) % 3, 113, 13 + (t / 300) % 3,
                           119, 13 + (t / 300) % 3, WHITE);
      snprintf(buf, sizeof(buf), "Bico %d/%dC", (int)est.bico, (int)est.bicoAlvo);
      textoCentro(buf, 54);
      break;

    case H_TRABALHANDO: {
      int dx = (int)(6.0f * sinf(t / 900.0f));                      // olhos acompanham o trabalho
      int altura = piscando ? 3 : 24;
      olhoSolido(OLHO_E_X, altura, dx);
      olhoSolido(OLHO_D_X, altura, dx);
      if (!piscando) {                                              // "pálpebras" de concentração
        int topo = OLHO_Y - altura / 2;
        display.fillTriangle(OLHO_E_X - 14 + dx, topo - 1, OLHO_E_X + 14 + dx, topo - 1,
                             OLHO_E_X + 14 + dx, topo + 9, BLACK);
        display.fillTriangle(OLHO_D_X - 14 + dx, topo - 1, OLHO_D_X + 14 + dx, topo - 1,
                             OLHO_D_X - 14 + dx, topo + 9, BLACK);
      }
      bocaReta(8);
      snprintf(buf, sizeof(buf), "%d%%", est.percentual);
      display.setCursor(0, 0); display.print(buf);
      char tempo[12]; formatarTempo(est.restanteMin, tempo, sizeof(tempo));
      int16_t x1, y1; uint16_t w, hh;
      display.getTextBounds(tempo, 0, 0, &x1, &y1, &w, &hh);
      display.setCursor(OLED_LARGURA - w, 0); display.print(tempo);
      barraProgresso(est.percentual);
      break;
    }
    case H_PAUSADA:
      olhoSolido(OLHO_E_X, piscando ? 3 : 26, 4);
      olhoSolido(OLHO_D_X, piscando ? 3 : 26, 4);
      display.fillCircle(64, 47, 4, WHITE);                         // boquinha "o"
      display.fillCircle(64, 47, 2, BLACK);
      display.fillRect(112, 0, 4, 12, WHITE); display.fillRect(120, 0, 4, 12, WHITE);   // ||
      textoCentro("pausada", 54);
      break;

    case H_FELIZ:
      olhoFeliz(OLHO_E_X); olhoFeliz(OLHO_D_X);
      bocaSorriso();
      if ((t / 400) % 2) { display.setCursor(6, 6); display.print("*"); display.setCursor(118, 8); display.print("*"); }
      break;

    case H_ERRO:
      olhosX(OLHO_E_X); olhosX(OLHO_D_X);
      bocaTriste();
      break;

    case H_CANCELADA:
      olhoSolido(OLHO_E_X, 4, 0); olhoSolido(OLHO_D_X, 4, 0);
      bocaReta(14);
      textoCentro("cancelada", 54);
      break;
  }
}

void desenharDetalhes() {
  char tempo[12]; formatarTempo(est.restanteMin, tempo, sizeof(tempo));
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.printf("A1: %s  %d%%\n", est.recebeu ? est.fase : "---", est.percentual);
  display.printf("Camada %d/%d\n", est.camada, est.camadasTotal);
  display.printf("Falta: %s\n", tempo);
  display.printf("Bico: %d/%d C\n", (int)est.bico, (int)est.bicoAlvo);
  display.printf("Mesa: %d/%d C\n", (int)est.mesa, (int)est.mesaAlvo);
  display.printf("Erro: %ld\n", est.erro);
  display.printf("Wi-Fi: %d dBm\n", WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0);
  display.printf("MQTT: %s\n", mqtt.connected() ? "ok" : "off");
}

// ---------------------------------------------------------------- Botão
void lerBotao() {
  bool atual = digitalRead(PIN_BOTAO);
  if (atual != botaoAnterior && millis() - botaoDebounce > 40) {
    botaoDebounce = millis();
    botaoAnterior = atual;
    if (!atual) {                                   // pressionou (INPUT_PULLUP -> LOW)
      telaDetalhes = !telaDetalhes;
      detalhesDesde = millis();
    }
  }
  if (telaDetalhes && millis() - detalhesDesde > DETALHES_TIMEOUT_MS) telaDetalhes = false;
}

// ---------------------------------------------------------------- Setup / loop
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTAO, INPUT_PULLUP);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ENDERECO)) {
    Serial.println(F("OLED nao encontrada (confira fios e endereco)."));
    for (;;) delay(1000);
  }
  display.clearDisplay();
  display.display();

  snprintf(topicoReport,  sizeof(topicoReport),  "device/%s/report",  A1_SERIAL);
  snprintf(topicoRequest, sizeof(topicoRequest), "device/%s/request", A1_SERIAL);

  WiFi.mode(WIFI_STA);
  wifiSeguro.setInsecure();                         // certificado da A1 é autoassinado
  mqtt.setServer(A1_IP, 8883);
  mqtt.setBufferSize(MQTT_BUFFER_BYTES);
  mqtt.setKeepAlive(30);
  mqtt.setCallback(aoReceber);

  randomSeed(esp_random());
  proximaPiscada = millis() + 3000;
}

void loop() {
  garantirConexao();
  mqtt.loop();
  lerBotao();

  if (mqtt.connected() && millis() - ultimoPushall > PUSHALL_INTERVALO) publicarPushall();

  if (millis() - ultimoFrame >= FRAME_MS) {
    ultimoFrame = millis();
    display.clearDisplay();
    if (telaDetalhes) desenharDetalhes();
    else              desenharCarinha(calcularHumor(est, mqtt.connected(), millis()));
    display.display();
  }
}
