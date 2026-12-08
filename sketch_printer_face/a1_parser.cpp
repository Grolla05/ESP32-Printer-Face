#include "a1_parser.h"

#include <ArduinoJson.h>
#include <string.h>

const char* const A1_PAYLOAD_PUSHALL =
    "{\"pushing\":{\"sequence_id\":\"1\",\"command\":\"pushall\"}}";

namespace {

// Só guarda os campos que usamos: o relatório completo da A1 tem vários KB
// (AMS, HMS, câmera...) e não caberia inteiro na RAM do ESP32.
const JsonDocument& filtro() {
  static JsonDocument f;
  if (f.isNull()) {
    JsonObject p = f["print"].to<JsonObject>();
    p["gcode_state"] = true;        p["mc_percent"] = true;
    p["layer_num"] = true;          p["total_layer_num"] = true;
    p["mc_remaining_time"] = true;  p["print_error"] = true;
    p["nozzle_temper"] = true;      p["nozzle_target_temper"] = true;
    p["bed_temper"] = true;         p["bed_target_temper"] = true;
  }
  return f;
}

void copiar(char* dst, size_t n, const char* src) {
  strncpy(dst, src, n - 1);
  dst[n - 1] = '\0';
}

template <typename T>
void seVeio(JsonObject p, const char* chave, T& destino) {
  JsonVariant v = p[chave];
  if (v.is<T>()) destino = v.as<T>();
}

}  // namespace

ResultadoA1 a1AplicarRelatorio(EstadoA1& est, const char* payload, size_t tamanho,
                               uint32_t agora) {
  JsonDocument doc;
  DeserializationError e = deserializeJson(doc, payload, tamanho,
                                           DeserializationOption::Filter(filtro()));
  if (e) return A1_JSON_INVALIDO;

  JsonObject p = doc["print"];
  if (p.isNull()) return A1_SEM_PRINT;   // a A1 também manda outros tipos de mensagem

  JsonVariant fase = p["gcode_state"];
  if (fase.is<const char*>()) {
    const char* nova = fase.as<const char*>();
    if (strcmp(nova, "FINISH") == 0 && strcmp(est.fase, "FINISH") != 0) est.fimEm = agora;
    copiar(est.fase, sizeof(est.fase), nova);
  }
  seVeio(p, "mc_percent",           est.percentual);
  seVeio(p, "layer_num",            est.camada);
  seVeio(p, "total_layer_num",      est.camadasTotal);
  seVeio(p, "mc_remaining_time",    est.restanteMin);
  seVeio(p, "print_error",          est.erro);
  seVeio(p, "nozzle_temper",        est.bico);
  seVeio(p, "nozzle_target_temper", est.bicoAlvo);
  seVeio(p, "bed_temper",           est.mesa);
  seVeio(p, "bed_target_temper",    est.mesaAlvo);

  if (!est.recebeu) {
    est.recebeu = true;
    if (strcmp(est.fase, "FINISH") == 0) est.fimEm = agora;
  }
  return A1_OK;
}
