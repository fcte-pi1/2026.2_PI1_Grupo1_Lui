# Checklist de Posicionamento no Labirinto, Largada Espelhada e Operação de Prova

Guia prático consolidado a partir dos testes de pista do Micromouse (`src/firmware/geral/` + `scripts/controle_remoto.py`), documentando como posicionar o robô na largada, por que a largada espelhada falha no firmware atual e o que falta implementar/conferir antes da apresentação.

---

## 1. Como o firmware enxerga a largada hoje (`A1 → D4 / D8 / D12`)

Atualmente, [`Navegador.h`](../src/firmware/robo/src/navegacao/Navegador.h) e [`ParadaObjetivo.h`](../src/firmware/robo/src/parada/ParadaObjetivo.h) assumem **sempre** a largada fixa em **`A1 (linha 0, coluna 0)` olhando para Leste (`B1`)**, buscando o canto oposto (**`D4`**, **`D8`** ou **`D12`**):

| Lado em relação ao robô na largada (`A1`, olhando `> L`) | Direção no mapa | Regra no `Mapa.h` |
|---|---|---|
| **Atrás** | **Oeste (`O`)** | Parede externa **fixa** do perímetro |
| **Esquerda** | **Norte (`N`)** | Parede externa **fixa** do perímetro |
| **Frente** | **Leste (`L`)** | Saída permitida (`A1 → B1`) ou parede interna |
| **Direita** | **Sul (`S`)** | Saída permitida (`A1 → A2`) ou parede interna |

### Regra de ouro antes de enviar `k`
- [ ] A **parede externa do labirinto** precisa ficar **atrás** e na **esquerda** do robô;
- [ ] A **saída da célula inicial** precisa estar na **frente** ou na **direita** do robô (**nunca** apenas na esquerda);
- [ ] Confirmar a geometria correta (`4x4`, `8x4` ou `12x4`) com **`g`** no [`controle_remoto.py`](../scripts/controle_remoto.py) antes de apertar **`k`**.

> **Atenção à prévia em `AGUARDANDO` no firmware `geral`:** em [`src/firmware/geral/src/main.cpp`](../src/firmware/geral/src/main.cpp), a prévia ainda usa `definirPreviaAguardando(DIR_NORTE, 0)`. Por isso, enquanto parado em `AGUARDANDO (^ N)`, o terminal mapeia **Frente = `N`**, **Esquerda = `O`** e **Direita = `L`**, e só muda para `> L` ao receber `k`. Antes de largar, confira se `N:0` (frente livre) **ou** `L:0` (direita livre) aparece na prévia — se aparecer `N:1 L:1` com abertura só em `O:0` (esquerda), ele vai travar na hora.

---

## 2. Por que a largada espelhada (`D1 → A4/A8/A12`) falhou nos testes

### Cenário A — Largando no canto espelhado (`D1`) olhando para dentro do labirinto
1. No canto espelhado, a parede externa fica na **direita** e a saída fica à **esquerda** do robô (`O:0` na prévia).
2. Ao apertar `k`, o robô assume estar em `A1` (`> L`), onde a esquerda (`N`) é perímetro externo fechado.
3. [`Mapa::registrarLeituras()`](../src/firmware/robo/src/mapa/Mapa.h) ignora qualquer leitura de passagem no perímetro. Com frente e direita lendo parede (`L:1` e `S:1`), `A1` fica fechado nos 4 lados (`N:1 L:1 S:1 O:1`) e o navegador entra em **`TRAVADO` (`NAV_INALCANCAVEL`)** sem nem se mover.

### Cenário B — Virando o robô "para fora" do labirinto para forçar a largada
1. Ao girar o robô, a abertura cai na **direita** dele (lado `S` de `A1`), então ele finalmente aceita largar e gira para o corredor.
2. Porém o mapa interno continua espelhado/trocado em relação ao canto real da pista (`A01 → A02 → A03 → A04`). Ao atingir a borda da linha 4 (ou ao perder uma abertura lateral no corredor), ele enxerga um beco sem saída no limite da geometria e encerra em **`TRAVADO`**.

### Contorno imediato (somente para pista `4x4` quadrada)
- Em uma pista **`4x4`**, `D1 → A4` é uma rotação de 90° de `A1 → D4`.
- **Funciona sem alterar o firmware** se você posicionar o robô em `D1` olhando para **Sul (`D2`)** — assim a parede externa Leste fica à **esquerda** dele e a parede Norte fica **atrás** (exatamente como `A1` olhando para `B1`). A única diferença é que o mapa no painel web aparecerá girado 90°.
- **Não funciona** em pistas retangulares (**`8x4`** / **`12x4`**) nem largando de `D1` olhando para Oeste (`C1`).

---

## 3. Pendência aberta: implementar modo de largada espelhada (`D1 → A4/A8/A12`)

> **Status:** ainda **NÃO implementado** no código.

Quando for adicionar o modo espelhado (ex.: alternável em `AGUARDANDO` por uma tecla dedicada no controle remoto):

- [ ] **[`Navegador.h`](../src/firmware/robo/src/navegacao/Navegador.h):** aceitar modo/canto inicial (`A1` olhando `DIR_LESTE` → objetivo `(maxLinhas-1, 3)` vs. `D1` `(0, 3)` olhando `DIR_OESTE` → objetivo `(maxLinhas-1, 0)`).
- [ ] **[`ParadaObjetivo.h`](../src/firmware/robo/src/parada/ParadaObjetivo.h):** configurar célula de chegada em `COLUNA_A (0)` quando o modo espelhado estiver ativo (`A4`, `A8`, `A12`).
- [ ] **[`CicloProva.h`](../src/firmware/robo/src/app/CicloProva.h):** guardar a opção de largada espelhada em `AGUARDANDO`, atualizar `orientacaoAguardando_` / `mascaraFixaAguardando_` e repassar para `Navegador` e `ParadaObjetivo` em `darLargada()`.
- [ ] **[`src/firmware/geral/src/main.cpp`](../src/firmware/geral/src/main.cpp) e [`BancadaGeral.h`](../src/firmware/geral/src/BancadaGeral.h):**
  - [ ] Adicionar comando de alternância de canto inicial em `AGUARDANDO` (e espelhar em `src/firmware/robo/src/main.cpp` se usado);
  - [ ] Alinhar a prévia em `AGUARDANDO` para a orientação real de largada (`> L` no modo normal e `< O` no modo espelhado, em vez de `^ N` fixo).
- [ ] **[`scripts/controle_remoto.py`](../scripts/controle_remoto.py):** expor a tecla no menu de ajuda e indicar o modo selecionado.
- [ ] **Testes:** adicionar testes unitários em `src/firmware/robo/test/` cobrindo navegação e parada `D1 → A4/A8/A12` e rodar `pio test` + build `esp32dev`.

---

## 4. Checklist de pista e hardware antes da próxima rodada

### Firmware pendente de gravação no ESP32
- [ ] Gravar o firmware `geral` atualizado (com `CAL_LIMIAR_PAREDE_MM = 90`, `AMOSTRAS_PAREDE_CELULA = 3`, `ESPERA_LEITURA_PAREDES_MS = 300` e `CAL_USAR_WALL_SQUARING = false`), sempre com a **chave da bateria desligada**:
  ```bash
  src/backend/.venv/bin/pio run -d src/firmware/geral -e esp32dev -t upload
  ```
- [ ] Conferir em pista se aberturas laterais no padrão `__| _` agora são detectadas corretamente sem manter a parede lateral presa.

### Ambiente, mecânica e energia (lições dos testes)
- [ ] **Bloquear luz solar direta na pista:** luz do sol satura os sensores infravermelhos `VL53L0X` (`940 nm`) e gera leituras falsas.
- [ ] **Fios traseiros (+2,5 cm):** manter `CAL_USAR_WALL_SQUARING = false` em [`CalibracaoRobo.h`](../src/firmware/lib/calibracao/src/CalibracaoRobo.h) enquanto os cabos traseiros projetarem para fora da carcaça, evitando travamento na ré e reinício do ESP32 por *brownout*.
- [ ] **Revisar chave liga/desliga e conectores da LiPo 2S:** nos logs de pista houve queda intermitente de `7,9 V` para `4,5–5,2 V` com o robô parado (mau contato na chave/conector) e queda sob carga dos motores. Conferir soldas/contatos antes da prova oficial.
- [ ] **Regra elétrica:** nunca conectar o cabo USB com a chave da bateria ligada (ver [`CHECKLIST_SEGURANCA_PONTE_H.md`](./CHECKLIST_SEGURANCA_PONTE_H.md)).

### Atalhos rápidos no controle remoto (`scripts/controle_remoto.py`)
| Tecla | Ação |
|---|---|
| `k` | Iniciar labirinto (largada autônoma) |
| `s` ou `ESPAÇO` | Freio de emergência imediato |
| `g` | Alternar geometria da pista (`4x4` → `8x4` → `12x4`) |
| `r` | Reiniciar para `AGUARDANDO` após fim/falha |
| `d` | Diagnóstico 1-linha (ToF, encoders, bateria) |
| `9` | Relatório detalhado de bateria |
