# Documentação do Printer Face

Bem-vindo à documentação do **Printer Face**, a carinha em OLED que mostra o que a impressora 3D Bambu Lab A1 está fazendo. Ela está dividida em **módulos**: cada arquivo trata de um assunto e pode ser lido sozinho, mas a ordem numérica conta o projeto do começo ao fim.

> **Fonte da verdade:** o código em `sketch_printer_face/` e os testes em `tests/`. Se algo aqui divergir do código, o código vale, e esta documentação deve ser corrigida.

---

## Por onde começar

**Tabela 1 — Trilhas de leitura**

| Quem é você | O que quer | Leia, nesta ordem |
| --- | --- | --- |
| Maker | Montar e usar a carinha | [01](01-visao-geral.md) → [02](02-guia-de-montagem.md) → [05](05-build-e-ambiente.md) → [07](07-solucao-de-problemas.md) |
| Curioso de eletrônica | Entender o circuito | [01](01-visao-geral.md) → [03](03-hardware-e-esquematico.md) |
| Desenvolvedor | Alterar o firmware com segurança | [04](04-arquitetura.md) → [05](05-build-e-ambiente.md) → [06](06-testes.md) → [09](09-contribuindo.md) |

---

## Mapa dos módulos

| # | Módulo | Do que trata |
| --- | --- | --- |
| 01 | [Visão geral](01-visao-geral.md) | Objetivo, os 8 humores e o fluxo ESP32 ↔ A1 |
| 02 | [Guia de montagem](02-guia-de-montagem.md) | Peças, passo a passo na protoboard, ligações e checklist |
| 03 | [Hardware e esquemático](03-hardware-e-esquematico.md) | Cada bloco do esquemático LTspice, pull-ups e simulação |
| 04 | [Arquitetura](04-arquitetura.md) | Módulos do firmware, parsing com filtro, máquina de humor e rede |
| 05 | [Build e ambiente](05-build-e-ambiente.md) | Arduino IDE, core, bibliotecas, `secrets.h`, upload e `arduino-cli` |
| 06 | [Testes](06-testes.md) | O que é testado, como rodar, CI e como adicionar teste |
| 07 | [Solução de problemas](07-solucao-de-problemas.md) | Sintoma → causa → solução |
| 09 | [Contribuindo](09-contribuindo.md) | Branch, PR, template e checklist |

---

## Convenções desta documentação

- **Código e nomes de arquivo** aparecem em `fonte monoespaçada`, por exemplo `humor.cpp`.
- **Diagramas** usam [Mermaid](https://mermaid.js.org/), que o GitHub desenha automaticamente.
- Tudo em **português (pt-BR)**, como o código e os comentários.

## Outros documentos do repositório

| Documento | Para quê |
| --- | --- |
| [README.md](../README.md) | Cartão de boas-vindas do projeto |
| [MATERIALS.md](../MATERIALS.md) | Lista completa de materiais, opcionais e mecânica |
| [post_linkedin.txt](../post_linkedin.txt) | Rascunho de post |
| [.github/PULL_REQUEST_TEMPLATE.md](../.github/PULL_REQUEST_TEMPLATE.md) | Template de pull request |
