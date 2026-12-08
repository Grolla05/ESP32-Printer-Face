#include <string.h>

#include <string>

#include "a1_parser.h"
#include "fixture.h"
#include "humor.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static ResultadoA1 aplicar(EstadoA1& e, const char* fixture, uint32_t agora) {
  std::string json = lerFixture(fixture);
  return a1AplicarRelatorio(e, json.data(), json.size(), agora);
}

// ---------------------------------------------------------------- Relatório completo
static void test_pushall_running_preenche_todos_os_campos() {
  EstadoA1 e;
  TEST_ASSERT_EQUAL(A1_OK, aplicar(e, "pushall_running.json", 1000));
  TEST_ASSERT_TRUE(e.recebeu);
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);
  TEST_ASSERT_EQUAL(37, e.percentual);
  TEST_ASSERT_EQUAL(42, e.camada);
  TEST_ASSERT_EQUAL(118, e.camadasTotal);
  TEST_ASSERT_EQUAL(83, e.restanteMin);
  TEST_ASSERT_EQUAL(0, e.erro);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 219.9375f, e.bico);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 220.0f, e.bicoAlvo);   // inteiro no JSON
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 64.96875f, e.mesa);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 65.0f, e.mesaAlvo);
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 1000));
}

static void test_pushall_idle_fica_ociosa() {
  EstadoA1 e;
  TEST_ASSERT_EQUAL(A1_OK, aplicar(e, "pushall_idle.json", 0));
  TEST_ASSERT_EQUAL_STRING("IDLE", e.fase);
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 0));
}

// ---------------------------------------------------------------- Deltas
static void test_delta_parcial_nao_apaga_campos_antigos() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 1000);
  TEST_ASSERT_EQUAL(A1_OK, aplicar(e, "delta_temperatura.json", 2000));
  // só as temperaturas atuais mudaram
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 221.0625f, e.bico);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 65.03125f, e.mesa);
  // o resto continua igual ao pushall
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);
  TEST_ASSERT_EQUAL(37, e.percentual);
  TEST_ASSERT_EQUAL(42, e.camada);
  TEST_ASSERT_EQUAL(118, e.camadasTotal);
  TEST_ASSERT_EQUAL(83, e.restanteMin);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 220.0f, e.bicoAlvo);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 65.0f, e.mesaAlvo);
}

static void test_delta_de_camada_atualiza_progresso() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 1000);
  aplicar(e, "delta_camada.json", 2000);
  TEST_ASSERT_EQUAL(43, e.camada);
  TEST_ASSERT_EQUAL(38, e.percentual);
  TEST_ASSERT_EQUAL(81, e.restanteMin);
  TEST_ASSERT_EQUAL(118, e.camadasTotal);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 219.9375f, e.bico);
}

static void test_sequencia_de_humores_de_uma_impressao() {
  EstadoA1 e;
  aplicar(e, "pushall_idle.json", 0);
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 0));

  aplicar(e, "delta_prepare.json", 1000);
  TEST_ASSERT_EQUAL_STRING("PREPARE", e.fase);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 220.0f, e.bicoAlvo);
  TEST_ASSERT_EQUAL(H_ESQUENTANDO, calcularHumor(e, true, 1000));

  aplicar(e, "pushall_running.json", 2000);
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 2000));

  aplicar(e, "delta_pause.json", 3000);
  TEST_ASSERT_EQUAL(H_PAUSADA, calcularHumor(e, true, 3000));
  TEST_ASSERT_EQUAL(37, e.percentual);   // pausa não zera o progresso

  aplicar(e, "pushall_running.json", 4000);
  aplicar(e, "delta_finish.json", 5000);
  TEST_ASSERT_EQUAL_STRING("FINISH", e.fase);
  TEST_ASSERT_EQUAL_UINT32(5000, e.fimEm);
  TEST_ASSERT_EQUAL(100, e.percentual);
  TEST_ASSERT_EQUAL(H_FELIZ, calcularHumor(e, true, 5000 + 60000));
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 5000 + FELIZ_DURACAO_MS));
}

static void test_finish_repetido_nao_reinicia_o_feliz() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 1000);
  aplicar(e, "delta_finish.json", 5000);
  aplicar(e, "pushall_finish.json", 300000);    // pushall periódico ainda em FINISH
  TEST_ASSERT_EQUAL_UINT32(5000, e.fimEm);
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 5000 + FELIZ_DURACAO_MS));
}

static void test_primeira_mensagem_ja_em_finish() {
  EstadoA1 e;
  TEST_ASSERT_EQUAL(A1_OK, aplicar(e, "pushall_finish.json", 70000));
  TEST_ASSERT_EQUAL_STRING("FINISH", e.fase);
  TEST_ASSERT_EQUAL_UINT32(70000, e.fimEm);     // conta a partir de quando o ESP32 viu
  TEST_ASSERT_EQUAL(H_FELIZ, calcularHumor(e, true, 70000));
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 70000 + FELIZ_DURACAO_MS));
}

static void test_failed_cancelada_e_erro() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 0);
  aplicar(e, "delta_failed_cancelada.json", 1000);
  TEST_ASSERT_EQUAL(50348044L, e.erro);
  TEST_ASSERT_EQUAL(H_CANCELADA, calcularHumor(e, true, 1000));

  aplicar(e, "delta_failed_erro.json", 2000);
  TEST_ASSERT_EQUAL(117473281L, e.erro);
  TEST_ASSERT_EQUAL(H_ERRO, calcularHumor(e, true, 2000));
}

// ---------------------------------------------------------------- JSON grande / outros tipos
static void test_json_grande_com_campos_extras() {
  std::string json = lerFixture("pushall_grande.json");
  TEST_ASSERT_TRUE(json.size() > 16000);        // bem maior que o que o filtro guarda
  EstadoA1 e;
  TEST_ASSERT_EQUAL(A1_OK, a1AplicarRelatorio(e, json.data(), json.size(), 0));
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);
  TEST_ASSERT_EQUAL(64, e.percentual);
  TEST_ASSERT_EQUAL(77, e.camada);
  TEST_ASSERT_EQUAL(118, e.camadasTotal);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 220.5f, e.bico);
}

static void test_mensagem_sem_print_e_ignorada() {
  EstadoA1 e;
  TEST_ASSERT_EQUAL(A1_SEM_PRINT, aplicar(e, "info_sem_print.json", 0));
  TEST_ASSERT_FALSE(e.recebeu);
  TEST_ASSERT_EQUAL(H_DORMINDO, calcularHumor(e, true, 0));

  aplicar(e, "pushall_running.json", 1000);
  TEST_ASSERT_EQUAL(A1_SEM_PRINT, aplicar(e, "info_sem_print.json", 2000));
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);
  TEST_ASSERT_EQUAL(37, e.percentual);
}

static void test_json_truncado_nao_mexe_no_estado() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 0);
  TEST_ASSERT_EQUAL(A1_JSON_INVALIDO, aplicar(e, "truncado.json", 1000));
  TEST_ASSERT_EQUAL(37, e.percentual);
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);

  EstadoA1 vazio;
  TEST_ASSERT_EQUAL(A1_JSON_INVALIDO, a1AplicarRelatorio(vazio, "", 0, 0));
  TEST_ASSERT_FALSE(vazio.recebeu);
}

static void test_tipos_errados_sao_ignorados() {
  EstadoA1 e;
  aplicar(e, "pushall_running.json", 0);
  const char* json = "{\"print\":{\"gcode_state\":7,\"mc_percent\":\"50\",\"layer_num\":null}}";
  TEST_ASSERT_EQUAL(A1_OK, a1AplicarRelatorio(e, json, strlen(json), 1000));
  TEST_ASSERT_EQUAL_STRING("RUNNING", e.fase);
  TEST_ASSERT_EQUAL(37, e.percentual);
  TEST_ASSERT_EQUAL(42, e.camada);
}

static void test_fase_comprida_e_truncada_sem_estourar() {
  EstadoA1 e;
  const char* json = "{\"print\":{\"gcode_state\":\"UMA_FASE_MUITO_COMPRIDA_DEMAIS\"}}";
  TEST_ASSERT_EQUAL(A1_OK, a1AplicarRelatorio(e, json, strlen(json), 0));
  TEST_ASSERT_EQUAL(sizeof(e.fase) - 1, strlen(e.fase));
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 0));
}

static void test_payload_do_pushall() {
  TEST_ASSERT_NOT_NULL(strstr(A1_PAYLOAD_PUSHALL, "\"command\":\"pushall\""));
  TEST_ASSERT_NOT_NULL(strstr(A1_PAYLOAD_PUSHALL, "\"pushing\""));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_pushall_running_preenche_todos_os_campos);
  RUN_TEST(test_pushall_idle_fica_ociosa);
  RUN_TEST(test_delta_parcial_nao_apaga_campos_antigos);
  RUN_TEST(test_delta_de_camada_atualiza_progresso);
  RUN_TEST(test_sequencia_de_humores_de_uma_impressao);
  RUN_TEST(test_finish_repetido_nao_reinicia_o_feliz);
  RUN_TEST(test_primeira_mensagem_ja_em_finish);
  RUN_TEST(test_failed_cancelada_e_erro);
  RUN_TEST(test_json_grande_com_campos_extras);
  RUN_TEST(test_mensagem_sem_print_e_ignorada);
  RUN_TEST(test_json_truncado_nao_mexe_no_estado);
  RUN_TEST(test_tipos_errados_sao_ignorados);
  RUN_TEST(test_fase_comprida_e_truncada_sem_estourar);
  RUN_TEST(test_payload_do_pushall);
  return UNITY_END();
}
