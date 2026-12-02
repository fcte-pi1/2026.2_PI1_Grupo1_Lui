# Guia do Repositório para Agentes de IA

Projeto **Micromouse — Grupo 1 (PI1 2026.2, FCTE/UnB)**.

## Mapa do Código

- `run.sh` — Inicialização unificada no Linux/macOS: libera permissão da serial (`sudo chmod 666` no Linux se necessário), sobe Backend (`:8000`) + Frontend (`:5173`), abre o navegador e inicia `scripts/controle_remoto.py --backend` compartilhando a mesma conexão.
- `src/firmware/` — **Todos os firmwares ativos** (PlatformIO):
  - `src/firmware/robo/` — Firmware oficial de navegação e prova do robô (ESP32, `esp32dev` + testes `native` Unity).
  - `src/firmware/geral/` — Firmware unificado (ESP32 `esp32dev`) que combina a prova autônoma de `robo/` (incluindo comandos remotos `k`, `g`, `j`, `l`, `n`, `r`, `s`, `d`) com os testes/menu de bancada usando os mesmos drivers e `ExecutorMovimentoRobo`.
  - `src/firmware/gateway/` — Gateway receptor ESP-NOW -> Serial JSON (ESP8266/ESP32 + testes `native` Unity) e retransmissão de comandos seriais para broadcast ESP-NOW.
  - `src/firmware/bancada/` — Firmware interativo de comissionamento e testes de bancada via Serial (ESP32 `esp32dev`, ambientes isolados por componente `env:teste_*` em `src/testes_componentes/` + testes em `test/run_tests.sh`).
  - `src/firmware/diagnostico_tof/`, `teste_tofs/`, `teste_motor_unico/`, `teste_ponte_h/` — Firmwares mínimos para diagnóstico isolado de ToF/I2C, motor único e ponte H.
  - `src/firmware/lib/calibracao/` — **Fonte única de verdade** de hardware e calibração:
    - `src/PinosRobo.h` — pinagem oficial do ESP32 DevKit V1 (30 pinos, 3x VL53L0X).
    - `src/CalibracaoRobo.h` — parâmetros mecânicos, inversões/troca de lados, PWM, regressões/limiares ToF e bateria.
  - `src/firmware/lib/telemetria/` — Contrato binário congelado de 18 bytes (ESP-NOW) e conversão JSON (issue #139).
- `src/backend/` — API REST (`/api/corridas`, `/api/comandos/{largada,geometria,enviar}`), WebSocket `/ws/telemetria` e ingestão serial/simulador (Python 3.11+, FastAPI, pytest).
- `src/frontend/` — Painel web de telemetria, comandos remotos e histórico/replay (React, Vite, Vitest, Playwright).
- `scripts/` — Utilitários de bancada via gateway ESP-NOW (`controle_remoto.py` direto na serial ou `--backend`, `teste_motores_remoto.py`, `teste_sensores_remoto.py`, `monitor_telemetria.py`).
- `hw/` — **Apenas artefatos de hardware, checklists e referência** (KiCad PCB em `micromouse_shield/`, `CHECKLIST_SEGURANCA_PONTE_H.md`, `CHECKLIST_POSICIONAMENTO_LABIRINTO.md`, tabela de pinagem e simulador Python `testes/mms/`). Não há firmwares ativos em `hw/`.
- `docs/` — Documentação acadêmica e relatórios do projeto (não alterar relatórios fechados sem pedido explícito).

## Hardware Oficial e Cuidados Críticos

- **MCU do robô:** ESP32 DevKit V1 (30 pinos), alimentado por Buck step-down (5 V no `VIN`) a partir da bateria LiPo 2S. Sem botão físico ou LED de estado ligados a GPIOs (largada por comando `'k'`).
- **⚠️ SEM CAPACITORES NO CARRINHO (ATENÇÃO MÁXIMA):** todos os capacitores externos de reserva/filtragem (**`470 µF`** em `VM`, **`100 µF`** na linha `5 V` e cerâmicos **`100 nF`** em `3,3 V`) **foram removidos da montagem física atual do robô**.
  - Consequência direta: o barramento é extremamente sensível a picos de corrente e quedas bruscas de tensão (*brownout* / reinício do ESP32) na partida, reversão, frenagem ou *stall* dos motores N20 e em picos de TX do ESP-NOW.
  - **Nunca** presuma a existência de capacitores físicos no circuito ao diagnosticar resets, quedas de tensão ou sugerir manobras de bancada.
  - **Evite manobras de alto pico de corrente:** manter `CAL_USAR_WALL_SQUARING = false` por padrão (alinhamento traseiro encostando contra a parede + fios traseiros causa corrente de *stall* e reinicia o ESP32), preservar rampas suaves de aceleração (`TEMPO_RAMPA_PARTIDA_MS`) e evitar aumentos bruscos de PWM ou reversões secas sem necessidade.
  - **Nunca** conectar USB no ESP32 com a chave da bateria LiPo 2S ligada.
- **Sensores de distância:** exclusivamente **3x VL53L0X (ToF I2C)** — Esquerdo (`GPIO 4`, `0x30`), Frontal (`GPIO 16`, `0x31`) e Direito (`GPIO 17`, `0x32`). Não existe suporte a modo de 2 sensores ou sensor ultrassônico. *(Nota: os 3 sensores operam em leitura/calibração calibradas em `CalibracaoRobo.h`, sensíveis à luz solar direta.)*
- **Atuação e odometria:** Ponte H TB6612FNG + 2 motores N20 com encoders em quadratura (`CAL_RODAS_LADOS_TROCADOS = true` e inversões definidos em `CalibracaoRobo.h`).
- **Pinagem:** definida exclusivamente em `src/firmware/lib/calibracao/src/PinosRobo.h` (reexportada por `robo/src/hardware/Pinos.h` e `bancada/include/pinout.h`).

## Comandos Principais

```bash
# Subir tudo integrado (Linux/macOS): chmod serial + Backend + Site + Controle Remoto
./run.sh

# Testes nativos de firmware (use `pio` ou `src/backend/.venv/bin/pio`)
src/backend/.venv/bin/pio test -d src/firmware/robo -e native
src/backend/.venv/bin/pio test -d src/firmware/gateway -e native
./src/firmware/bancada/test/run_tests.sh

# Build ESP32 dos firmwares
src/backend/.venv/bin/pio run -d src/firmware/robo -e esp32dev
src/backend/.venv/bin/pio run -d src/firmware/geral -e esp32dev
src/backend/.venv/bin/pio run -d src/firmware/gateway -e esp32dev
src/backend/.venv/bin/pio run -d src/firmware/bancada -e esp32dev
src/backend/.venv/bin/pio run -d src/firmware/diagnostico_tof -e esp32dev

# Backend e Frontend
src/backend/.venv/bin/pytest src/backend
npm --prefix src/frontend run lint
npm --prefix src/frontend run test:coverage
npm --prefix src/frontend run build
```
