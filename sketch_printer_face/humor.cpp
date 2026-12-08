#include "humor.h"

#include <string.h>

Humor calcularHumor(const EstadoA1& est, bool conectado, uint32_t agora) {
  if (!conectado || !est.recebeu) return H_DORMINDO;

  if (strcmp(est.fase, "PREPARE") == 0) return H_ESQUENTANDO;
  if (strcmp(est.fase, "RUNNING") == 0) {
    bool bicoFrio = est.bicoAlvo > 0 && est.bico < est.bicoAlvo - BICO_FRIO_MARGEM;
    return (est.camada <= 1 && bicoFrio) ? H_ESQUENTANDO : H_TRABALHANDO;
  }
  if (strcmp(est.fase, "PAUSE") == 0) return H_PAUSADA;
  if (strcmp(est.fase, "FINISH") == 0)
    return (agora - est.fimEm < FELIZ_DURACAO_MS) ? H_FELIZ : H_OCIOSA;  // unsigned: ok no overflow do millis()
  if (strcmp(est.fase, "FAILED") == 0)
    return (est.erro == ERRO_CANCELADO) ? H_CANCELADA : H_ERRO;
  return H_OCIOSA;                                   // IDLE e qualquer outra fase
}

const char* nomeHumor(Humor h) {
  switch (h) {
    case H_DORMINDO:    return "dormindo";
    case H_OCIOSA:      return "ociosa";
    case H_ESQUENTANDO: return "esquentando";
    case H_TRABALHANDO: return "trabalhando";
    case H_PAUSADA:     return "pausada";
    case H_FELIZ:       return "feliz";
    case H_ERRO:        return "erro";
    case H_CANCELADA:   return "cancelada";
  }
  return "?";
}
