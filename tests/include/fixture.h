// Lê um arquivo de tests/fixtures/ (o Makefile roda os testes dentro de tests/).
#pragma once

#include <stdio.h>
#include <string>

#include "unity.h"

inline std::string lerFixture(const char* nome) {
  std::string caminho = std::string("fixtures/") + nome;
  FILE* f = fopen(caminho.c_str(), "rb");
  if (!f) {
    std::string msg = "fixture nao encontrada: " + caminho;
    TEST_FAIL_MESSAGE(msg.c_str());
  }
  std::string conteudo;
  char buf[1024];
  size_t n;
  while ((n = fread(buf, 1, sizeof(buf), f)) > 0) conteudo.append(buf, n);
  fclose(f);
  return conteudo;
}
