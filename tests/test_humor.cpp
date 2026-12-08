#include <string.h>

#include "humor.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static EstadoA1 estado(const char* fase) {
  EstadoA1 e;
  e.recebeu = true;
  strncpy(e.fase, fase, sizeof(e.fase) - 1);
  return e;
}

// ---------------------------------------------------------------- Dormindo
static void test_dormindo_sem_mqtt() {
  EstadoA1 e = estado("RUNNING");
  TEST_ASSERT_EQUAL(H_DORMINDO, calcularHumor(e, false, 1000));
}

static void test_dormindo_sem_relatorio() {
  EstadoA1 e;  // recebeu = false
  TEST_ASSERT_EQUAL(H_DORMINDO, calcularHumor(e, true, 1000));
}

// ---------------------------------------------------------------- Ociosa
static void test_ociosa_em_idle() {
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(estado("IDLE"), true, 0));
}

static void test_ociosa_em_fase_desconhecida() {
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(estado("SLICING"), true, 0));
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(estado(""), true, 0));
}

// ---------------------------------------------------------------- Esquentando
static void test_esquentando_em_prepare() {
  TEST_ASSERT_EQUAL(H_ESQUENTANDO, calcularHumor(estado("PREPARE"), true, 0));
}

static void test_esquentando_running_camada_baixa_bico_frio() {
  EstadoA1 e = estado("RUNNING");
  e.bicoAlvo = 220; e.bico = 150;
  e.camada = 0;
  TEST_ASSERT_EQUAL(H_ESQUENTANDO, calcularHumor(e, true, 0));
  e.camada = 1;
  TEST_ASSERT_EQUAL(H_ESQUENTANDO, calcularHumor(e, true, 0));
}

static void test_running_camada_2_com_bico_frio_ja_trabalha() {
  EstadoA1 e = estado("RUNNING");
  e.bicoAlvo = 220; e.bico = 150; e.camada = 2;
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 0));
}

static void test_margem_do_bico_frio() {
  EstadoA1 e = estado("RUNNING");
  e.camada = 1; e.bicoAlvo = 220;
  e.bico = 212.0f;   // exatamente alvo - 8: não é frio
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 0));
  e.bico = 211.9f;   // abaixo da margem: frio
  TEST_ASSERT_EQUAL(H_ESQUENTANDO, calcularHumor(e, true, 0));
}

static void test_running_sem_alvo_nao_e_bico_frio() {
  EstadoA1 e = estado("RUNNING");
  e.camada = 0; e.bicoAlvo = 0; e.bico = 25;
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 0));
}

// ---------------------------------------------------------------- Trabalhando / Pausada
static void test_trabalhando_running_quente() {
  EstadoA1 e = estado("RUNNING");
  e.camada = 42; e.bico = 219.9f; e.bicoAlvo = 220;
  TEST_ASSERT_EQUAL(H_TRABALHANDO, calcularHumor(e, true, 0));
}

static void test_pausada() {
  TEST_ASSERT_EQUAL(H_PAUSADA, calcularHumor(estado("PAUSE"), true, 0));
}

// ---------------------------------------------------------------- Feliz
static void test_feliz_logo_apos_finish() {
  EstadoA1 e = estado("FINISH");
  e.fimEm = 5000;
  TEST_ASSERT_EQUAL(H_FELIZ, calcularHumor(e, true, 5000));
  TEST_ASSERT_EQUAL(H_FELIZ, calcularHumor(e, true, 5000 + FELIZ_DURACAO_MS - 1));
}

static void test_feliz_expira_apos_10_min() {
  EstadoA1 e = estado("FINISH");
  e.fimEm = 5000;
  TEST_ASSERT_EQUAL_UINT32(600000UL, FELIZ_DURACAO_MS);
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 5000 + FELIZ_DURACAO_MS));
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, 5000 + 3 * FELIZ_DURACAO_MS));
}

static void test_feliz_sobrevive_overflow_do_millis() {
  EstadoA1 e = estado("FINISH");
  const uint32_t fim = 0xFFFFFF00u;               // pouco antes de millis() virar
  e.fimEm = fim;
  TEST_ASSERT_EQUAL(H_FELIZ, calcularHumor(e, true, 0x00001000u));
  const uint32_t expirou = static_cast<uint32_t>(fim + FELIZ_DURACAO_MS);  // dá a volta
  TEST_ASSERT_EQUAL(H_OCIOSA, calcularHumor(e, true, expirou));
}

// ---------------------------------------------------------------- Cancelada / Erro
static void test_failed_50348044_e_cancelada() {
  EstadoA1 e = estado("FAILED");
  e.erro = 50348044L;
  TEST_ASSERT_EQUAL(H_CANCELADA, calcularHumor(e, true, 0));
}

static void test_failed_outro_codigo_e_erro() {
  EstadoA1 e = estado("FAILED");
  e.erro = 117473281L;
  TEST_ASSERT_EQUAL(H_ERRO, calcularHumor(e, true, 0));
  e.erro = 0;
  TEST_ASSERT_EQUAL(H_ERRO, calcularHumor(e, true, 0));
}

// ---------------------------------------------------------------- Nomes
static void test_nomes_dos_8_humores() {
  TEST_ASSERT_EQUAL_STRING("dormindo", nomeHumor(H_DORMINDO));
  TEST_ASSERT_EQUAL_STRING("ociosa", nomeHumor(H_OCIOSA));
  TEST_ASSERT_EQUAL_STRING("esquentando", nomeHumor(H_ESQUENTANDO));
  TEST_ASSERT_EQUAL_STRING("trabalhando", nomeHumor(H_TRABALHANDO));
  TEST_ASSERT_EQUAL_STRING("pausada", nomeHumor(H_PAUSADA));
  TEST_ASSERT_EQUAL_STRING("feliz", nomeHumor(H_FELIZ));
  TEST_ASSERT_EQUAL_STRING("erro", nomeHumor(H_ERRO));
  TEST_ASSERT_EQUAL_STRING("cancelada", nomeHumor(H_CANCELADA));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_dormindo_sem_mqtt);
  RUN_TEST(test_dormindo_sem_relatorio);
  RUN_TEST(test_ociosa_em_idle);
  RUN_TEST(test_ociosa_em_fase_desconhecida);
  RUN_TEST(test_esquentando_em_prepare);
  RUN_TEST(test_esquentando_running_camada_baixa_bico_frio);
  RUN_TEST(test_running_camada_2_com_bico_frio_ja_trabalha);
  RUN_TEST(test_margem_do_bico_frio);
  RUN_TEST(test_running_sem_alvo_nao_e_bico_frio);
  RUN_TEST(test_trabalhando_running_quente);
  RUN_TEST(test_pausada);
  RUN_TEST(test_feliz_logo_apos_finish);
  RUN_TEST(test_feliz_expira_apos_10_min);
  RUN_TEST(test_feliz_sobrevive_overflow_do_millis);
  RUN_TEST(test_failed_50348044_e_cancelada);
  RUN_TEST(test_failed_outro_codigo_e_erro);
  RUN_TEST(test_nomes_dos_8_humores);
  return UNITY_END();
}
