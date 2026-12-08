# 09 — Contribuindo

## Fluxo

1. Crie uma branch a partir de `main` (`feat/...`, `fix/...`, `docs/...`).
2. Faça a mudança. Lógica nova vai para `.h/.cpp` puros com teste; o `.ino` só chama.
3. Rode `make -C tests` (ou `mingw32-make -C tests`) e deixe verde.
4. Abra um pull request: o [template](../.github/PULL_REQUEST_TEMPLATE.md) já vem preenchido com as seções **Resumo**, **Tipo**, **Como testar** e o checklist.
5. O CI precisa ficar verde (testes + compilação do firmware) antes do merge.

## Checklist do PR

- [ ] `make -C tests` passa
- [ ] Sketch compila (CI verde)
- [ ] Testado na placa real (descreva como)
- [ ] Esquemático `.asc` atualizado se mudou hardware (e `docs/prints/esquematico.png` regenerado)
- [ ] README/docs atualizados
- [ ] `secrets.h` **não** versionado
- [ ] Fotos em `circuit_images/` se aplicável

## Convenções

- Código, comentários e documentação em **pt-BR**.
- Sem `delay()` com rede ativa; agende com `millis()`.
- Nunca adicione comandos que pausem/cancelem impressões sem testar com a impressora ociosa.
