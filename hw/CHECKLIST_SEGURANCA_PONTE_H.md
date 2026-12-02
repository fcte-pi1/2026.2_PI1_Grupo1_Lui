# Checklist de Segurança Elétrica — Ponte H (TB6612FNG), Capacitores e Buck (ESP32)

Guia prático de montagem e testes antes de energizar o robô com a bateria LiPo 2S (`7,4 V` nominal / até `8,4 V` carregada).

---

## 1. Onde colocar (e NÃO colocar) os capacitores

| Capacitor | Tipo | Onde ligar | Obrigatório? | Função |
|---|---|---|---|---|
| **`470 µF / 16 V`** *(ou `220–470 µF ≥ 16 V`)* | Eletrolítico **(tem polaridade)** | **`VM` (`+`) e `GND` (`-`)**, colado nos pinos de potência da ponte H `TB6612FNG` | **Sim (na prática)** | Evita quedas bruscas de tensão (*brownout*) e absorve picos de corrente na partida/frenagem dos motores |
| **`100 µF / 16 V`** | Eletrolítico **(tem polaridade)** | **Linha de `5 V` (`+`) e `GND` (`-`)** do Buck para o `VIN` do ESP32 *(se usar diodo `1N5819`, colocar **depois** do diodo, do lado do `VIN`)* | Recomendado | Estabiliza a linha de `5 V` contra ruídos dos motores e picos de TX do ESP-NOW |
| **`100 nF`** (`0,1 µF`) | Cerâmico *(sem polaridade)* | Entre **`VCC` (`3,3 V`) e `GND`** perto da lógica da ponte H e do ESP32 | Recomendado | Filtra ruído de alta frequência na alimentação lógica |
| **Saídas dos motores (`AO1/AO2`, `BO1/BO2`)** | **NENHUM** | **Não ligar capacitores nas saídas dos motores** | **Proibido** | O PWM de `20 kHz` faz o capacitor virar curto-circuito a cada pulso e queima o `TB6612FNG` |

> **Atenção à polaridade dos eletrolíticos:** o lado da **faixa branca/sinal `-`** (terminal mais curto) vai sempre no **`GND`**.

---

## 2. Regulador de tensão para o ESP32 (Conversor Buck Step-Down)

- **Peça:** Módulo **Conversor Buck DC-DC Step-Down `MP1584`** (ou equivalente compacto como `Mini-360`), regulado para **`5,0 V`**. *(Evitar `LM2596` se possível: além de maior, tem dropout de `~1,5–2 V`, ficando no limite perto de `6,8 V` da LiPo 2S).*
- **Conexão:**
  - Entrada (`IN+` / `IN-`): **`VM` (bateria `7,4 V–8,4 V`)** e **`GND`**;
  - Saída (`OUT+` / `OUT-`): **`VIN` (`5 V`)** do ESP32 DevKit V1 e **`GND`**. *(Não ligar direto no pino `3V3` para manter o regulador interno do DevKit como proteção extra).*
- **Cuidados com o Buck:**
  - Se o módulo tiver **trimpot** (parafuso de ajuste), regule para **`5,0 V` no multímetro antes de conectar o ESP32** e trave o parafuso com **uma gota de cola quente ou esmalte** (vibração pode desregular e mandar `8 V` para o ESP32).
  - Prefira a versão de **`5 V` fixo** se houver opção.
  - **Nunca inverta `+` e `-`** na entrada do Buck.
  - **Não ligue bateria + cabo USB ao mesmo tempo** sem o diodo de proteção (`1N5819`) entre a saída `5 V` do Buck e o pino `VIN` **e** sem confirmar que o ESP32 DevKit possui seu diodo interno na linha USB (ver Seção 6).

---

## 3. Interação da bateria com sensores e funcionamento da ponte H

- **Bateria × Sensores:** a bateria (`VM`) **não** alimenta os sensores diretamente. Ela vai para:
  1. `VM` da ponte H (`TB6612FNG`);
  2. Entrada do Buck (`MP1584`);
  3. Divisor resistivo (`30 kΩ / 7,5 kΩ` em [`CalibracaoRobo.h`](../src/firmware/lib/calibracao/src/CalibracaoRobo.h)) ligado ao `GPIO 36` para leitura de carga.
  - Os **3 sensores `VL53L0X`** e os **encoders** recebem **`3,3 V`** vindos do ESP32.
- **Sobre `AIN1` + `AIN2` ou `BIN1` + `BIN2` ligarem juntos:**
  - No `TB6612FNG`, colocar `IN1 = HIGH` e `IN2 = HIGH` ao mesmo tempo **não queima o chip** — é o modo oficial de **Freio Ativo (*Short Brake*)**, usado pelo firmware em `frear()` ([`PonteHTb6612.cpp`](../src/firmware/robo/src/drivers/PonteHTb6612.cpp) / [`tb6612_driver.cpp`](../src/firmware/bancada/src/tb6612_driver.cpp)).
  - Para girar, o firmware garante que apenas um dos pinos fica em `HIGH` e o outro em `LOW`.

---

## 4. Checklist de testes antes de rodar com a ponte H nova

### Etapa 1 — Testes a frio (TUDO desligado, sem bateria, sem USB e sem a ponte H encaixada)
- [ ] **Multímetro em continuidade (bip):** confirmar que **NÃO há curto** entre:
  - [ ] `VM` e `GND`
  - [ ] `5 V` (`VIN` do ESP32) e `GND`
  - [ ] `VM` e `5 V` (entrada e saída do Buck isoladas)
  - [ ] `3V3` e `GND`
  - [ ] `AO1` e `AO2` (com motores desconectados: deve dar circuito aberto)
  - [ ] `BO1` e `BO2` (com motores desconectados: deve dar circuito aberto)
  - [ ] Pinos vizinhos de controle (`PWMA`, `AIN1`, `AIN2`, `STBY`, `BIN1`, `BIN2`, `PWMB`)
  - *Nota:* com os capacitores eletrolíticos (`470 µF` / `100 µF`) já soldados na placa, é normal o multímetro **apitar por `~0,5–2 s`** enquanto carrega o capacitor e depois parar. Curto real é **bip contínuo** (`~0 Ω` fixo).
- [ ] **Resistência dos motores N20 (escala `200 Ω`, motores desplugados):**
  - [ ] Motor esquerdo e motor direito: **não** podem dar `~0 Ω` (curto) nem circuito aberto `OL` *(se der `OL`, gire levemente o eixo para sair de eventual ponto morto das escovas)*, e **os dois motores devem ter resistência parecida entre si**;
  - *Faixas típicas (descontando `~0,5–1 Ω` das pontas):* `~5–15 Ω` em N20 `6 V` padrão, `~3–4 Ω` em N20 `6 V HP` e `~20–40 Ω` em N20 `12 V`.

### Etapa 2 — Conferência de tensões (bateria conectada, USB desligada, **SEM** ponte H encaixada)
- [ ] **Saída do Buck (`VOUT+` / `VIN` do ESP32 vs `GND`):** se o ESP32 estiver em soquete, faça esta medição **sem o ESP32 encaixado primeiro** — confirmar **`4,95 V` a `5,05 V`** *(se houver diodo `1N5819`, ajustar o Buck para `~5,2–5,3 V` antes do diodo para chegar **`4,9–5,0 V` no `VIN`**; evitar abaixo de `4,7 V` pela margem do regulador `AMS1117-3.3` em picos de ESP-NOW)*.
  - *Dica:* com o multímetro conectado, dê batidinhas leves na placa/trimpot para garantir que a tensão não oscila.
  - *Se o ESP32 já estiver soldado definitivo:* use uma **fonte de bancada** em `7,4 V` com **limite de corrente em `100–200 mA`** ao ligar pela primeira vez e meça `5 V` e `3,3 V`.
- [ ] **Pino `3V3` do ESP32 vs `GND` (com ESP32 encaixado):** **`~3,30 V`**.
- [ ] **Soquete da ponte H:**
  - [ ] `VM`–`GND`: `~7,4 V–8,4 V`
  - [ ] `VCC`–`GND`: **`3,3 V`** *(obrigatório com ESP32: pelo datasheet do `TB6612FNG`, `V_IH(mín) = 0,7 × VCC`; em `5,0 V` exigiria `3,5 V`, acima dos `3,3 V` dos GPIOs do ESP32 — nunca ligar em `5,0 V` nem `7,4 V`!)*
  - [ ] `STBY` (quando habilitado pelo firmware): **`~3,3 V`**
- [ ] *(Opcional via firmware, **SOMENTE na USB com a bateria desconectada** — a menos que já haja proteção completa por diodos)* Rodar a análise de pinos (comando `i` / `executarAnaliseI2C` em [`BancadaGeral.h`](../src/firmware/geral/src/BancadaGeral.h)) e conferir na Serial se todos os GPIOs da ponte H aparecem como `OK` (nenhum `PRESO_LOW` ou `PRESO_HIGH`).

### Etapa 3 — Ligação progressiva da ponte H nova
> **Atenção entre testes:** sempre **desligue a bateria e aguarde `2–3 s`** para o capacitor de `470 µF` descarregar antes de encaixar a ponte H ou plugar/desplugar motores. Sem diodo de proteção instalado, envie comandos via **ESP-NOW** (sem conectar USB junto com a bateria).

- [ ] **Teste 1 — Ponte H encaixada, SEM os motores nas saídas (`AO1/AO2` e `BO1/BO2` abertos):**
  - [ ] Enviar comando de frente, ré e frear/parar;
  - [ ] Medir no multímetro entre `AO1`–`AO2` e `BO1`–`BO2`: tensão sobe positiva, inverte negativa na ré e zera em **`frear()`** (`0,00 V`) *(nota: em `soltar()`, as saídas ficam em alta impedância, então sem motor o multímetro pode mostrar tensão residual/flutuante)*;
  - [ ] Conferir que o chip `TB6612FNG` permanece **frio**.
- [ ] **Teste 2 — Conectar UM motor por vez com o robô suspenso (rodas no ar):**
  - [ ] Começar com **PWM baixo (`60` a `90` de `255`)** *(atenção: no firmware `geral`, o modo manual `2` em [`BancadaGeral.h`](../src/firmware/geral/src/BancadaGeral.h) começa em **`PWM = 160`** e os atalhos `e`/`p`/`t` usam no mínimo `140` — reduza com `-` antes de acionar os motores)*;
  - [ ] Se tiver fonte de bancada, limitar em **`0,5 A–1,0 A`** nos primeiros testes;
  - [ ] Conferir se o `TB6612FNG` não aquece rápido e se os encoders contam no sentido certo.
- [ ] **Teste 3 — Dois motores juntos no ar e depois no chão:**
  - [ ] Testar partida, reversão e frenagem;
  - [ ] Conferir se o ESP32 não reinicia (*brownout*) e se a leitura dos 3 ToF + telemetria permanece estável.

---

## 5. Cuidados extras de bancada (placa ilhada)

- [ ] **Retorno de `GND` de potência dedicado:** ligar o pino `GND` do lado de potência do `TB6612FNG` (ao lado de `VM`) com fio/trilha mais grossa direto ao `GND` da bateria e do capacitor de `470 µF`, sem fazer a corrente dos motores passar pelo pino `GND` lógico.
- [ ] **Conferir se o soquete da ponte H não ficou espelhado:** antes de encaixar o `TB6612FNG` novo, ler a serigrafia da plaquinha (`VM`, `VCC`, `GND`, `AO1`, `AO2`, `BO1`, `BO2`) e bater **pino por pino** no soquete com o multímetro.
- [ ] **Conferir polaridade do conector da bateria e posição de encaixe:** confirmar `+` (vermelho) no `VM`/chave e `-` (preto) no `GND`, além de garantir que o módulo `TB6612FNG` não foi encaixado girado 180°.
- [ ] **Verificar isolamento embaixo da placa ilhada:** conferir se nenhuma ponta de solda ou terminal de componente encosta em **parafusos, porcas ou na carcaça metálica dos motores N20**.
- [ ] **Teste de *brownout* sob tranco (só na bateria):** com o cabo USB desconectado e as rodas no ar, fazer aceleração rápida + reversão/frenagem e confirmar na telemetria/LED que o ESP32 não reinicia.
- [ ] **Regras de ouro na bancada:**
  - [ ] **Nunca soldar, plugar ou desplugar fios com a bateria conectada** (um esbarrão da ponteira do multímetro ou soldador entre `VM` e um pino lógico queima na hora).
  - [ ] **Regra dos 5 segundos:** na primeira ligada após mexer na placa, conferir rapidamente com o dedo perto/sobre `MP1584`, `TB6612FNG` e ESP32 — se qualquer um esquentar rápido sem carga, desligue imediatamente.

---

## 6. Peças extras de proteção recomendadas

Se ainda puderem incluir componentes de segurança na placa ilhada, estas 3 peças fazem muita diferença:

1. **Fusível na entrada da bateria (`3 A` rearmável PPTC ou porta-fusível `2 A–3 A`):**
   - Ligado em série logo após o positivo da bateria. Em um curto acidental na LiPo 2S, o fusível abre antes de derreter trilhas ou danificar a bateria. *(Nota: um PPTC de `3 A` desarma perto de `~6 A` em alguns segundos — protege bateria e trilhas contra curto/incêndio, mas não é rápido o suficiente para salvar CIs de erros de ligação).*
2. **Diodo Schottky `1N5819` na saída `5 V` do Buck para o `VIN` do ESP32:**
   - Impede retorno de corrente da USB do PC para o Buck/bateria caso os dois fiquem ligados juntos durante depuração. *(Ajustar o Buck para `~5,2–5,3 V` antes do diodo para chegar `~4,9–5,0 V` no `VIN`, e colocar o capacitor de `100 µF` **depois** do diodo, do lado do `VIN`).*
   - *Atenção ao sentido inverso (Buck → USB do PC):* essa proteção depende do diodo interno do próprio ESP32 DevKit V1 (que alguns clones baratos omitem). Para confirmar, ligue **só a USB** (sem bateria) e meça `VIN` vs `GND`: se marcar `~4,6–4,7 V` (em vez de `~5,0 V`), o DevKit possui o diodo interno.
3. **Chave geral física no positivo da bateria (corrente nominal ≥ `2–3 A DC`):**
   - Permite cortar toda a alimentação em menos de 1 segundo em caso de travamento de motor ou aquecimento anormal, sem precisar puxar o conector da bateria às pressas. *(Evitar mini chaves deslizantes de `0,3–0,5 A`, que derretem os contatos ou geram queda de tensão sob carga).*

> *(Nota: contra inversão de polaridade na entrada, o uso de **conector polarizado** como Deans/XT30 já resolve bem na placa ilhada sem adicionar queda de tensão; na Shield Rev 2.0 oficial foi usado o MOSFET Canal P `AO3401A` + resistor `10 kΩ`).*

---

## 7. Estado Atual Sem Capacitores no Carrinho (Diagnóstico e Pendências no Firmware)

> **⚠️ Montagem física atual:** os capacitores externos listados na Seção 1 (**`470 µF`** em `VM`, **`100 µF`** em `5 V` e **`100 nF`** em `3,3 V`) **foram removidos** do carrinho físico. Por isso, o barramento é mais sensível a picos de corrente e quedas bruscas de tensão (*brownout* / reinício do ESP32) durante manobras + TX do ESP-NOW.

### O que já está protegido no firmware atual
- `CAL_USAR_WALL_SQUARING = false` em [`CalibracaoRobo.h`](../src/firmware/lib/calibracao/src/CalibracaoRobo.h) e [`ExecutorMovimentoRobo.h`](../src/firmware/robo/src/movimento/ExecutorMovimentoRobo.h): desliga a ré contra a parede após curvas (evita corrente de *stall* com os `+2,5 cm` de fios traseiros).
- `TEMPO_RAMPA_PARTIDA_MS = 200 ms` (`55% → 100%`) e `DIST_DESACELERACAO_MM = 35 mm` aplicados no **avanço em reta** (`atualizarAvanco`).
- `tempoRampaCurvaMs = 120 ms` aplicada no início de **curvas** (`60% → 100%` sem quebrar a continuidade da meia-volta de `180°`) e do **recuo de desatolamento** (`65% → 100%`).
- `ajudaStallMaxPwm = 20` (reduzido de `40`), teto conservador (`CAL_PWM_BASE_MOVIMENTO = 90`, `CAL_PWM_MAXIMO_MOVIMENTO = 130`), curvas sem inversão no fim (`permitirReversao = false`), largada bloqueada abaixo de `6,80 V` e corte por travamento em `1 s` (`MonitorTravamento`).

### Pontos aplicados e validações pendentes em pista

| Ponto no firmware | Severidade real | Cenário de risco | Status |
|---|---|---|---|
| **`ajudaStallMaxPwm` (`40 → 20`)** | **Baixa** *(sem bater)* → **Média-Alta** *(se enroscar em parede/quina)* | Reduz o pico extra de PWM se a roda travar numa quina antes do corte de `1 s`. | ✅ Aplicado em [`ExecutorMovimentoRobo.h`](../src/firmware/robo/src/movimento/ExecutorMovimentoRobo.h) — validar em pista após gravar o firmware. |
| **Curva (`atualizarGiro`) com rampa curta (`120 ms`)** | **Baixa/Média** *(LiPo `≥ 7,7 V`)* → **Média** *(abaixo de `7,4 V`)* | Suaviza a partida da curva (`60% → 100%` em `120 ms`) sem alterar a desaceleração final nem a continuidade da meia-volta `180°`. | ✅ Aplicado em [`ExecutorMovimentoRobo.h`](../src/firmware/robo/src/movimento/ExecutorMovimentoRobo.h) — validar precisão de `90°`/`180°` em pista. |
| **Recuo de desatolamento (`atualizarRecuo`) com rampa (`120 ms`)** | **Baixa** | Suaviza a partida da ré de emergência (`65% → 100%` em `120 ms`). | ✅ Aplicado em [`ExecutorMovimentoRobo.h`](../src/firmware/robo/src/movimento/ExecutorMovimentoRobo.h). |
| **LiPo 2S + chave geral (regra operacional)** | **Crítica** | Nos testes de pista houve queda intermitente parado (`7,9 V → 4,5–5,2 V`) por mau contato. | - [ ] Rodar na pista com LiPo carregada (`≥ 7,7 V`) e revisar soldas/contatos da chave liga-desliga antes da prova. |
