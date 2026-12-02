# Firmware Final Micromouse - ESP32-WROOM-32D (30 Pinos)
## Grupo 1 - PI1 2026.2 (Prof. Lui - FCTE/UnB)

Este diretório contém o firmware completo, homologado e modular do robô Micromouse, adaptado e configurado para a **pinagem unificada e sem conflitos** da placa ESP32 DevKit V1 (30 pinos), integrando os **2 Motores N20 com Encoders em Quadratura**, a **Ponte H TB6612FNG**, os **3 Sensores de Distância VL53L0X (ToF I2C)** e o **Monitor de Bateria 2S (ADC)**.

Além da operação normal, o firmware inclui um **Menu de Testes Graduais e Comissionamento Interativo** pelo Monitor Serial (115200 bps), permitindo testar cada subsistema isoladamente (sensores, motores, encoders na mão, avanço de 1 célula, curvas de 90° e freio anti-colisão) antes de rodar o robô no labirinto.

---

## 1. Mapeamento Unificado de Portas e Pinos

> **Fonte única no código:** [`PinosRobo.h`](../lib/calibracao/src/PinosRobo.h) e [`CalibracaoRobo.h`](../lib/calibracao/src/CalibracaoRobo.h), adaptados via [`include/pinout.h`](include/pinout.h). *(Não há botão de largada nem LED de estado em GPIOs; GPIOs 14 e 15 ficam livres.)*

| GPIO ESP32 | Função Atribuída | Periférico Conectado | Observações de Hardware |
|:---:|:---|:---|:---|
| **GPIO 4** | XSHUT - Sensor 1 | Sensor VL53L0X #1 (Esquerdo) | Habilitação e reset digital individual (I2C: `0x30`). |
| **GPIO 13** | STBY (Standby) | Ponte H (`TB6612FNG`) | Mantido em nível `HIGH` para habilitar os motores. |
| **GPIO 16** | XSHUT - Sensor 2 | Sensor VL53L0X #2 (Frontal) | Habilitação e reset digital individual (I2C: `0x31`). |
| **GPIO 17** | XSHUT - Sensor 3 | Sensor VL53L0X #3 (Direito) | Habilitação e reset digital individual (I2C: `0x32`). |
| **GPIO 18** | BIN1 (Direção Canal B) | `TB6612FNG` | Controle de sentido do canal B (`CAL_RODAS_LADOS_TROCADOS = true`). |
| **GPIO 19** | BIN2 (Direção Canal B) | `TB6612FNG` | Controle de sentido do canal B. |
| **GPIO 21** | SDA (I2C) | Sensores ToF (1, 2 e 3) | Linha de dados I2C compartilhada (`100 kHz`). |
| **GPIO 22** | SCL (I2C) | Sensores ToF (1, 2 e 3) | Linha de clock I2C compartilhada. |
| **GPIO 23** | PWMB (PWM Canal B) | `TB6612FNG` | Frequência de modulação de `20 kHz` (Canal LEDC 1). |
| **GPIO 25** | PWMA (PWM Canal A) | `TB6612FNG` | Frequência de modulação de `20 kHz` (Canal LEDC 0). |
| **GPIO 26** | AIN1 (Direção Canal A) | `TB6612FNG` | Controle de sentido do canal A. |
| **GPIO 27** | AIN2 (Direção Canal A) | `TB6612FNG` | Controle de sentido do canal A. |
| **GPIO 32** | Encoder Direito - Canal A (`EDA`) | Motor Direito (N20) | Interrupção externa (`RISING`). |
| **GPIO 33** | Encoder Direito - Canal B (`EDB`) | Motor Direito (N20) | Leitura de quadratura e sentido. |
| **GPIO 34** | Encoder Esquerdo - Canal A (`EEA`) | Motor Esquerdo (N20) | Entrada pura sem pull-up interno; interrupção externa (`RISING`). *(Pausada durante leitura do ADC1)* |
| **GPIO 35** | Encoder Esquerdo - Canal B (`EEB`) | Motor Esquerdo (N20) | Entrada pura sem pull-up interno para quadratura. |
| **GPIO 36 (VP)** | Leitura Analógica (`ADC1_CH0`) | Divisor de Tensão Bateria (`30k / 7,5k`) | Monitoramento da bateria LiPo 2S. |

---

## 2. Resoluções Críticas de Engenharia

### A. Chicotes Físicos Trocados e Calibração Centralizada
* Todas as inversões de polaridade, troca esquerda ↔ direita (`CAL_RODAS_LADOS_TROCADOS = true`), diâmetro efetivo da roda (`23,0 mm`), pulsos por volta (`141`) e regressões lineares dos 3 sensores ToF ficam em [`CalibracaoRobo.h`](../lib/calibracao/src/CalibracaoRobo.h) e são compartilhados entre `robo`, `geral` e `bancada`.
* O `GPIO 34` (Encoder Esquerdo A) é pausado brevemente apenas durante leituras do ADC1 (`GPIO 36`) para contornar a errata de hardware do ESP32 no ADC1.

### B. Arquitetura de Alimentação, Buck MP1584 e Segurança
1. **Ajuste prévio do Buck MP1584:** Antes de conectar à ESP32, alimente o MP1584 com a bateria LiPo 2S e regule o trimpot com multímetro até obter **5,0 V** nos pinos `OUT+` e `OUT-`.
2. **Conexão na ESP32:** ligue `OUT+` no pino **VIN** e `OUT-` no **GND**. Nunca ligue cabo USB com a chave da bateria ligada (sem diodo de proteção).
3. **Alimentação dos Motores (Pino VM da TB6612FNG):** ligue o **VM** diretamente no positivo da LiPo 2S com capacitor eletrolítico de `470 µF / 16 V` entre `VM` e `GND`, nunca passando pelo Buck. Veja o checklist completo em [`hw/CHECKLIST_SEGURANCA_PONTE_H.md`](../../../hw/CHECKLIST_SEGURANCA_PONTE_H.md).

---

## 3. Estrutura Modular do Código (`src/firmware/bancada`)

```text
src/firmware/bancada/
├── platformio.ini        # Configuração de build PlatformIO para esp32dev
├── README.md             # Esta documentação técnica
├── include/
│   ├── pinout.h          # Adaptador para PinosRobo.h e CalibracaoRobo.h (lib/calibracao)
│   ├── tb6612_driver.h   # Declaração do driver da ponte H (PWM 20 kHz e freio)
│   ├── encoder_driver.h  # Declaração do decodificador de pulsos por interrupção
│   ├── vl53l0x_manager.h # Gerenciador dos 3 sensores ToF com I2C dinâmico
│   ├── battery_monitor.h # Monitor de tensão analógica e porcentagem da bateria
│   └── radio_telemetria.h# Transmissão ESP-NOW do pacote de telemetria
├── src/
│   ├── tb6612_driver.cpp
│   ├── encoder_driver.cpp
│   ├── vl53l0x_manager.cpp
│   ├── battery_monitor.cpp
│   ├── radio_telemetria.cpp
│   ├── main.cpp          # Console de testes graduais interativos e telemetria
│   └── testes_componentes/ # Um firmware de teste por componente (env:teste_*)
└── test/
    ├── test_firmware.cpp # Testes unitários de conformidade (pinos, bateria, odometria)
    └── run_tests.sh      # Script de compilação e execução nativa dos testes
```

---

## 4. Testes por Componente (`src/testes_componentes/`)

Cada componente tem um firmware de teste próprio, gravado por um ambiente do `platformio.ini`. A pinagem vem de [`include/pinout.h`](include/pinout.h) (reexportada de `PinosRobo.h` e `CalibracaoRobo.h`). Todo teste começa pondo o resto do robô em estado seguro: ponte H em standby e todos os VL53L0X desligados pelo XSHUT.

```bash
pio run -d src/firmware/bancada -e teste_tof_esquerdo -t upload -t monitor
```

| Ambiente | Componente | O que conferir |
|:---|:---|:---|
| `teste_motor_esquerdo` / `teste_motor_direito` | Um motor (TB6612FNG) | Ciclo frente, parado, ré e freio com o robô erguido; só o motor testado gira |
| `teste_encoder_esquerdo` / `teste_encoder_direito` | Um encoder | Ticks ao girar a roda na mão; bordas de A e B contadas em separado |
| `teste_tof_esquerdo` / `teste_tof_frontal` / `teste_tof_direito` | Um VL53L0X | Só ele ligado, em `0x29`; varredura I2C antes e depois de ligar o XSHUT |
| `teste_tof_sequencia` | Os 3 VL53L0X juntos | Sequência de endereçamento (`0x30`, `0x31`, `0x32`) com varredura a cada passo |
| `teste_tof_mapa_xshut` | XSHUT dos 3 VL53L0X | Descobre em qual GPIO está cada XSHUT e quais sensores ficam sempre ligados |
| `teste_bateria` | Divisor da bateria 2S | Tensão lida contra o multímetro |

Ordem sugerida para os sensores: rodar os três `teste_tof_*` isolados e só depois o `teste_tof_sequencia`. Se cada sensor passa sozinho e a sequência falha, o defeito está no endereçamento (XSHUT), não no sensor.

---

## 5. Menu de Testes Graduais (`main.cpp`)

Ao abrir o Monitor Serial a **115200 bps**, o firmware apresenta o console de testes passo a passo. Você pode acionar cada teste digitando o número correspondente:

```text
=======================================================
     MICROMOUSE PI1 2026.2 - MENU DE TESTES GRADUAIS   
=======================================================
[1] - Teste de Sensores VL53L0X (Leitura contínua em mm)
[2] - Teste Manual de Motores (Esquerdo/Direito passo a passo)
[3] - Teste de Encoders Manual (Gire as rodas na mão)
[4] - Teste de Movimento: Avançar 1 Célula (180 mm) e Parar
[5] - Teste de Curva: Giro de 90° Direita no próprio eixo
[6] - Teste de Curva: Giro de 90° Esquerda no próprio eixo
[7] - Teste de Manobra: Meia-Volta de 180° no próprio eixo
[8] - Teste Integrado: Avanço com Freio Anti-Colisão (<= 90 mm)
[9] - Calibração de Bateria (Leitura ADC bruta e tensão)
[0] - Modo Telemetria Contínua (Visão geral em tempo real)
[s] - Parada Imediata de Emergência (Freio ativo)
[m] - Exibir este menu novamente
=======================================================
```

### Roteiro Recomendado de Testes na Bancada:
1. **Passo 1 (`tecla 9`):** Verifique se a bateria está acima do corte mínimo de largada (`CAL_BATERIA_MINIMA_LARGADA_MV = 6800`, ideal $> 7,2\text{ V}$).
2. **Passo 2 (`tecla 1`):** Aproxime a mão de cada um dos 3 sensores ToF e confirme se as leituras em mm variam proporcionalmente e sem ruído. *(Pressione 'x' para sair)*.
3. **Passo 3 (`tecla 3`):** Com o robô erguido, gire a roda esquerda e a direita 1 volta completa para frente na mão. Cada volta deve acusar $\approx 141\text{ pulsos}$ (`CAL_ENCODER_PULSOS_POR_VOLTA`). Se o contador diminuir ao girar para frente, ajuste `CAL_ENCODER_ESQ_INVERTIDO` / `CAL_ENCODER_DIR_INVERTIDO` em [`CalibracaoRobo.h`](../lib/calibracao/src/CalibracaoRobo.h). *(Pressione 'x' para sair)*.
4. **Passo 4 (`tecla 2`):** Teste os motores individualmente no ar (`e` para motor esquerdo, `d` para direito) e verifique se giram no sentido correto.
5. **Passo 5 (`tecla 4`):** Coloque o robô no chão da pista e envie `4`. Ele avançará exatamente 1 célula oficial (`CAL_CELULA_MM = 180 mm`) e aplicará o freio ativo.
6. **Passo 6 (`tecla 5` e `6`):** Execute as curvas de 90°. Se o giro passar ou faltar alguns graus, calibre `CAL_BITOLA_MM` em [`CalibracaoRobo.h`](../lib/calibracao/src/CalibracaoRobo.h).
7. **Passo 7 (`tecla 8`):** Coloque um obstáculo à frente. O robô avançará e freará ao atingir `CAL_LIMIAR_PAREDE_MM` (`90 mm`).
