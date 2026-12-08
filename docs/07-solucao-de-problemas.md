# 07 — Solução de problemas

**Tabela 1 — Sintoma → causa → solução**

| Sintoma | Causa provável | Solução |
|---|---|---|
| OLED apagada, Serial diz "OLED nao encontrada" | Fios SDA/SCL trocados ou endereço `0x3D` | Confira GPIO21 = SDA e GPIO22 = SCL; troque `OLED_ENDERECO` para `0x3D` |
| Carinha dormindo com "conectando Wi-Fi..." | Rede 5 GHz, SSID/senha errados | Use a rede 2,4 GHz e revise `secrets.h` |
| Fica em "conectando na A1..." | Modo LAN desligado, IP ou código de acesso errados | Ative o modo LAN na A1, confira `A1_IP` e `A1_CODIGO_ACESSO` |
| Fica em "aguardando a A1..." | Relatório maior que o buffer MQTT ou serial errado | Aumente `MQTT_BUFFER_BYTES`; confira `A1_SERIAL` (o tópico usa o serial) |
| App ou outro cliente cai quando o ESP32 conecta | Limite de conexões MQTT simultâneas da A1 | Teste um cliente por vez |
| Cancelei e apareceu "Erro" | Código de cancelamento diferente de `50348044` | Veja `print_error` na tela de detalhes e ajuste `ERRO_CANCELADO` em `humor.h` |
| Botão não troca a tela | Botão ligado no 3V3 em vez do GND | Ligue entre GPIO4 e GND |
| Feliz some rápido / demora | Tempo padrão de 10 min | Ajuste `FELIZ_DURACAO_MS` em `humor.h` |
| CI falha no "Compilar firmware" | Biblioteca nova sem entrada no `sketch.yaml` | Adicione com o nome exato do Library Manager e versão existente |
| `make` falha no Windows com erro de TMP | `make` do MSYS descarta TMP | Use `mingw32-make -C tests` |
