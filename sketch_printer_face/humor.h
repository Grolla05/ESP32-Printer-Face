// Máquina de humor: transforma o estado da A1 numa expressão da carinha.
// C++ puro (sem Arduino.h): conexão e tempo entram como parâmetro.
#pragma once

#include <stdint.h>

#include "a1_parser.h"

enum Humor : uint8_t {
  H_DORMINDO, H_OCIOSA, H_ESQUENTANDO, H_TRABALHANDO,
  H_PAUSADA, H_FELIZ, H_ERRO, H_CANCELADA
};

// Fica feliz por 10 min depois de terminar; depois volta a ociosa.
constexpr uint32_t FELIZ_DURACAO_MS = 600000UL;

// print_error observado quando o usuário cancela a impressão (AINDA NÃO CONFERIDO
// na A1 real, igual ao backend do Bubble Studio). Se for outro código, o
// cancelamento aparecerá como erro.
constexpr long ERRO_CANCELADO = 50348044L;

// "Bico frio" no começo da impressão: abaixo do alvo por mais que isso (°C).
constexpr float BICO_FRIO_MARGEM = 8.0f;

// `conectado` = MQTT conectado na A1; `agora` = relógio em ms (millis()).
Humor calcularHumor(const EstadoA1& est, bool conectado, uint32_t agora);

const char* nomeHumor(Humor h);
