// Parsing do relatório MQTT da Bambu Lab A1 (device/<serial>/report).
// C++ puro (sem Arduino.h): o tempo entra como parâmetro para poder ser
// testado no PC com JSON real (tests/fixtures/).
#pragma once

#include <stddef.h>
#include <stdint.h>

// Estado acumulado da impressora. A A1 manda o relatório completo só depois de
// um "pushall"; no resto do tempo manda deltas, então cada mensagem atualiza
// apenas os campos presentes e o resto é mantido aqui.
struct EstadoA1 {
  bool     recebeu      = false;   // já chegou algum relatório com "print"
  char     fase[12]     = "";      // gcode_state: IDLE, PREPARE, RUNNING, PAUSE, FINISH, FAILED
  int      percentual   = 0;
  int      camada       = 0;
  int      camadasTotal = 0;
  int      restanteMin  = 0;
  long     erro         = 0;
  float    bico         = 0, bicoAlvo = 0;
  float    mesa         = 0, mesaAlvo = 0;
  uint32_t fimEm        = 0;       // instante (ms) em que vimos FINISH
};

enum ResultadoA1 : uint8_t {
  A1_OK,              // mensagem com "print": estado atualizado
  A1_SEM_PRINT,       // JSON válido, mas de outro tipo (info, system...): ignorado
  A1_JSON_INVALIDO    // não deu para ler (truncado, sem memória...): ignorado
};

// Aplica uma mensagem do tópico report em `est`. `agora` é o relógio em ms
// (millis() no ESP32). Mensagens inválidas ou sem "print" não mexem no estado.
ResultadoA1 a1AplicarRelatorio(EstadoA1& est, const char* payload, size_t tamanho,
                               uint32_t agora);

// Comando publicado em device/<serial>/request para pedir o estado completo.
extern const char* const A1_PAYLOAD_PUSHALL;
