# 01 — Visão geral

## Objetivo

Dar uma "cara" para a impressora 3D. Um ESP32 com uma OLED SSD1306 128×64 fica ao lado da **Bambu Lab A1** e mostra, por expressões, o que ela está fazendo de verdade, sem abrir o app nem ligar o PC.

## Como funciona, em alto nível

1. O ESP32 entra no Wi-Fi 2,4 GHz da casa (a mesma rede da A1).
2. Conecta no **broker MQTT da própria A1** (modo LAN, porta `8883`, TLS, usuário `bblp`, senha = código de acesso).
3. Assina `device/<serial>/report` e publica um `pushall` em `device/<serial>/request` para receber o estado completo. Depois disso a A1 só manda **deltas** (o que mudou).
4. Cada mensagem atualiza a struct `EstadoA1`; a máquina de humor escolhe a expressão e a OLED redesenha ~20 vezes por segundo.
5. Um botão (GPIO4) alterna para a tela de detalhes, que volta sozinha após 15 s.

**Figura 1 — Fluxo de dados**

```mermaid
flowchart LR
    A1["Bambu Lab A1<br/>(broker MQTT, modo LAN)"] -- "report (JSON)<br/>MQTT/TLS :8883" --> ESP["ESP32"]
    ESP -- "pushall" --> A1
    ESP --> P["a1_parser<br/>filtro + deltas"]
    P --> E[("EstadoA1")]
    E --> H["humor<br/>8 expressões"]
    H --> OLED["OLED SSD1306<br/>128x64 I2C"]
    BTN["Botão GPIO4"] --> OLED
```

## Os 8 humores

**Tabela 1 — Estado da A1 × carinha**

| Estado da A1 (`gcode_state`) | Carinha | Detalhe na tela |
|---|---|---|
| Sem Wi-Fi/MQTT ou sem relatório | 😴 Dormindo | O que está esperando (Wi-Fi, A1) |
| `IDLE` (ou fase desconhecida) | 🙂 Ociosa | Pisca de tempos em tempos |
| `PREPARE`, ou `RUNNING` na camada ≤ 1 com bico frio | 😅 Esquentando | Gota de suor e `Bico 185/220C` |
| `RUNNING` | 😤 Trabalhando | Olhos acompanham, `%`, tempo restante e barra |
| `PAUSE` | 😮 Pausada | Ícone `||` |
| `FINISH` | 😄 Feliz | Por 10 min; depois volta a ociosa |
| `FAILED` com `print_error = 50348044` | 😑 Cancelada | Olhos achatados |
| `FAILED` (outro erro) | 😵 Erro | Olhos em X e boca triste |

![Humores](prints/telas_oled.png)

## O que o projeto **não** faz

- Não pausa, cancela nem inicia impressões: é **somente leitura**.
- Não usa a nuvem da Bambu Lab: tudo acontece na rede local.
