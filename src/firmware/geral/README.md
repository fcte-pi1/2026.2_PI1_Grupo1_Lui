# Firmware Geral Unificado (`src/firmware/geral`)

Combina em um único binário para o ESP32 do robô:
- **Prova autônoma completa** (`CicloProva` + `Navegador` Flood Fill + `ExecutorMovimentoRobo`, idênticos a [`src/firmware/robo`](../robo));
- **Comissionamento e testes de bancada** (sensores ToF, motores manuais, encoders, avanço 1 célula, curvas 90°/180°, bateria, scan I²C/XSHUT e diagnóstico).

## Gravação

```bash
# Padrão validado nos 3 labirintos oficiais (CAL_ODOM_ESCALA_RETO = 0.95)
src/backend/.venv/bin/pio run -d src/firmware/geral -e esp32dev -t upload

# Variante geral-alto (CAL_ODOM_ESCALA_RETO = 0.96)
src/backend/.venv/bin/pio run -d src/firmware/geral -e geral-alto -t upload

# Variante geral-baixo (CAL_ODOM_ESCALA_RETO = 0.94)
src/backend/.venv/bin/pio run -d src/firmware/geral -e geral-baixo -t upload
```

## Comandos (Serial 115200 bps ou ESP-NOW via Gateway / Site)

*(Não há botão de largada nem LED ligados a GPIOs: a chave física é apenas liga/desliga geral e o LED fica direto em `3,3 V`. A largada é acionada por software/rádio.)*

- **Prova autônoma:**
  - `k`: inicia o labirinto remotamente (usado também pelo botão **Resolver** no painel Web, por `scripts/controle_remoto.py` e por `./run.sh`).
  - `g`: alterna a geometria (`4x4` → `8x4` → `12x4`) quando em `AGUARDANDO`.
  - `j` / `l` / `n`: seleciona diretamente `4x4` / `8x4` / `12x4` quando em `AGUARDANDO` (usado pelo seletor do painel Web).
  - `r`: reinicia para `AGUARDANDO` após estado terminal (`CONCLUIDO`/`TRAVADO`/`COLISAO`/`TIMEOUT`).
  - `s` ou espaço: parada de emergência (freia e trava os motores em prova, ou cancela o teste ativo).
- **Bancada (disponíveis quando fora de corrida ativa):**
  - `1`: leitura contínua dos 3 ToF em mm (`x` sai)
  - `2`: controle manual de motores (`e`/`E`, `d`/`D`, `a`/`A`, `+`/`-`, `s`, `x` sai — compatível com `scripts/teste_motores_remoto.py`)
  - `3`: leitura contínua dos encoders (`z` zera, `x` sai)
  - `4` / `5` / `6` / `7`: avança 1 célula / curva 90° dir / curva 90° esq / meia-volta 180° usando `ExecutorMovimentoRobo`
  - `8`: avanço lento com parada anti-colisão (`<= CAL_LIMIAR_PAREDE_MM`)
  - `9`: relatório da bateria
  - `0`: telemetria resumida a 10 Hz (`x` sai)
  - `i`: varredura individual dos XSHUT no I²C e reinicialização dos ToF
  - `d`: diagnóstico rápido em 1 linha
  - `w`: dispara pacote ESP-NOW imediatamente
  - `m` ou `h`: reexibe o menu

> Antes da largada com `k`, confira as orientações válidas nos 4 cantos do labirinto em [`hw/CHECKLIST_POSICIONAMENTO_LABIRINTO.md`](../../../hw/CHECKLIST_POSICIONAMENTO_LABIRINTO.md).
