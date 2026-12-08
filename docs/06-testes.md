# 06 — Testes

## O que é testado

A lógica de decisão roda no PC, sem placa, com o framework **Unity** e o **ArduinoJson 7.4.2** (mesma versão do firmware), ambos copiados em `tests/vendor/`. Rede, OLED e botão ficam para o teste manual na placa.

**Tabela 1 — Suítes**

| Arquivo | Testes | O que cobre |
|---|:---:|---|
| `tests/test_humor.cpp` | 17 | Os 8 humores; `FAILED` + `50348044` = cancelada; Feliz expirando após 10 min (inclusive no overflow do `millis()`); Esquentando com camada ≤ 1 e bico frio (margem de 8 °C); `PREPARE`; fase desconhecida = ociosa |
| `tests/test_a1_parser.cpp` | 14 | `pushall` completo; delta parcial que não apaga campos antigos; sequência de uma impressão inteira; `FINISH` repetido não reinicia o Feliz; primeira mensagem já em `FINISH`; JSON de ~17 KB com campos extras; mensagem sem `print`; JSON truncado; tipos errados; fase comprida demais |

## Fixtures

Os relatórios em `tests/fixtures/` imitam mensagens reais da A1:

| Arquivo | Conteúdo |
|---|---|
| `pushall_running.json` | Relatório completo durante a impressão (AMS, câmera, upgrade...) |
| `pushall_idle.json`, `pushall_finish.json` | Relatórios completos parado / terminado |
| `pushall_grande.json` | ~17 KB com HMS, AMS repetido e campos desconhecidos |
| `delta_*.json` | Deltas: temperatura, camada, PREPARE, PAUSE, FINISH, FAILED (cancelada e erro) |
| `info_sem_print.json` | Mensagem `info` (versões de firmware), sem `print` |
| `truncado.json` | JSON cortado no meio |

## Como rodar

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

O `Makefile` compila cada `test_*.cpp` junto com todos os `.cpp` do sketch (`-Wall -Wextra -Werror`) e para no primeiro teste que falhar.

## CI

O workflow [`.github/workflows/ci.yml`](../.github/workflows/ci.yml) roda em todo push e pull request:

1. **Testes unitários (host):** `make -C tests` no Ubuntu.
2. **Compilar firmware (ESP32):** `arduino-cli compile --profile ci`, com um `secrets.h` gerado a partir do exemplo.

## Como adicionar um teste

1. Se precisar de um relatório novo, salve o JSON em `tests/fixtures/`.
2. Escreva uma função `static void test_...()` no arquivo da suíte e registre com `RUN_TEST(...)` no `main()`.
3. Para um módulo novo, crie `tests/test_<modulo>.cpp`; o `Makefile` acha sozinho.
4. Rode a suíte e só abra o PR com tudo verde.
