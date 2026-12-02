# Checklist de Posicionamento no Labirinto, Largada Espelhada e Operação de Prova

Guia prático consolidado a partir dos testes de pista do Micromouse (`src/firmware/geral/` + `scripts/controle_remoto.py`), documentando como posicionar o robô em cada canto do labirinto, por que olhar "para fora" trava a navegação no firmware atual e o que conferir antes da apresentação.

---

## 1. Como o firmware enxerga a largada hoje (`A1 → D4 / D8 / D12`)

Atualmente, [`Navegador.h`](../src/firmware/robo/src/navegacao/Navegador.h) e [`ParadaObjetivo.h`](../src/firmware/robo/src/parada/ParadaObjetivo.h) assumem **sempre** a largada fixa em **`A1 (linha 0, coluna 0)` olhando para Leste (`B1`)**, buscando o canto diagonalmente oposto (**`D4`**, **`D8`** ou **`D12`**):

| Lado em relação ao robô na largada (`A1`, olhando `> L`) | Direção no mapa | Regra no `Mapa.h` |
|---|---|---|
| **Atrás** *(costas)* | **Oeste (`O`)** | Parede externa **fixa** do perímetro |
| **Esquerda** | **Norte (`N`)** | Parede externa **fixa** do perímetro |
| **Frente** | **Leste (`L`)** | Saída permitida (`A1 → B1`) ou parede interna |
| **Direita** | **Sul (`S`)** | Saída permitida (`A1 → A2`) ou parede interna |

### Regra de ouro (física e no terminal) antes de enviar `k`
- [ ] **Coloque o robô CENTRALIZADO na célula** — **não** encoste a traseira na parede de trás:
  - Em [`CalibracaoRobo.h`](../src/firmware/lib/calibracao/src/CalibracaoRobo.h), `CAL_COMPENSACAO_LARGADA_MM` já está em **`0.0f`** (justamente porque o avanço da primeira célula parte do centro);
  - Se o sensor frontal pegar parede na largada, o robô gira **no próprio eixo** logo ao largar — se estiver colado na parede de trás (ainda mais com os `+2,5 cm` dos fios traseiros), a traseira raspa/trava na madeira durante o giro.
- [ ] **Posição das bordas externas do canto:** uma parede externa fica **ATRÁS (nas costas)** do robô e a outra fica na **ESQUERDA** dele — **nunca** deixe borda externa na **direita** nem **nunca** aponte a frente direto para uma borda externa.
- [ ] **Lados voltados para o labirinto:** **FRENTE** e **DIREITA** apontam para dentro do labirinto (pelo menos uma das duas precisa estar aberta; a diagonal `Frente + Direita` será o `FINISH`).
- [ ] Confirmar a geometria correta (`4x4`, `8x4` ou `12x4`) com **`g`** no [`controle_remoto.py`](../scripts/controle_remoto.py) antes de apertar **`k`**.

> **Nota sobre a prévia em `AGUARDANDO` no firmware `geral`:** em [`src/firmware/geral/src/main.cpp`](../src/firmware/geral/src/main.cpp), a prévia ainda usa `definirPreviaAguardando(DIR_NORTE, 0)`. Enquanto parado em `AGUARDANDO (^ N)`, o terminal exibe:
> - **`N`** = sensor **Frontal** (`0` = saída livre na frente, `1` = parede interna na frente — **totalmente normal** se a saída for pela direita);
> - **`O`** = sensor **Esquerdo** (precisa mostrar **`O:1`**, indicando a borda externa na esquerda);
> - **`L`** = sensor **Direito** (`0` = saída livre na direita, `1` = parede interna na direita).
>
> **Combinações válidas em `AGUARDANDO`:**
> - `ToF[N:0 L:1 S:0 O:1]` → saída pela **frente**, borda externa na **esquerda** ✅
> - `ToF[N:1 L:0 S:0 O:1]` → parede interna na frente, saída pela **direita**, borda externa na **esquerda** ✅
> - `ToF[N:0 L:0 S:0 O:1]` → saída livre na **frente e direita**, borda externa na **esquerda** ✅
> - **Não largue** se aparecer **`O:0`** (saída à esquerda) ou **`N:1 L:1`** junto: gire o robô `90°` no mesmo canto até alinhar com a outra borda.

---

## 2. Orientação exata em cada extremidade (4 cantos, vista de cima)

Em **todos** os cantos, o robô **nunca** olha para fora contra a borda externa: ele fica **paralelo à borda que está na sua esquerda**, apontando no **sentido horário** ao longo do perímetro:

```text
  =====================================
  | ->  (1)                   (2)  |  |
  |                                v  |
  |                                   |
  | ^                                 |
  | |   (4)                   (3) <-  |
  =====================================
```

| Extremidade (canto) | Para onde o nariz aponta | Borda ATRÁS *(costas)* | Borda na ESQUERDA | Lados para dentro do labirinto | Onde fica o `FINISH` |
|---|---|---|---|---|---|
| **(1) Sup. esquerdo** *(padrão `A1` do site)* | **Para a DIREITA (`->`)** | Borda esquerda | Borda de cima | Frente (`->`) e Direita (`v`) | Canto inf. direito (`D4`) |
| **(2) Sup. direito** | **Para BAIXO (`v`)** | Borda de cima | Borda direita | Frente (`v`) e Direita (`<-`) | Canto inf. esquerdo |
| **(3) Inf. direito** | **Para a ESQUERDA (`<-`)** | Borda direita | Borda de baixo | Frente (`<-`) e Direita (`^`) | Canto sup. esquerdo |
| **(4) Inf. esquerdo** | **Para CIMA (`^`)** | Borda de baixo | Borda esquerda | Frente (`^`) e Direita (`->`) | Canto sup. direito |

### Diferença entre pista quadrada (`4x4`) e retangular (`8x4` / `12x4`)
- **Pista `4x4` (quadrada):** **todos os 4 cantos** acima funcionam sem alterar nada no firmware (o mapa no site apenas aparece rotacionado conforme o canto escolhido).
- **Pista `8x4` ou `12x4` (retangular):** além de manter as bordas externas **atrás e na esquerda**, o lado de **4 células** precisa ficar na **FRENTE** do robô (`A → D`) e o lado de **8 ou 12 células** precisa ficar na **DIREITA** do robô (`01 → 08/12`). Sem modo espelhado no código, apenas **2 dos 4 cantos** atendem essa proporção (ex.: `A1 → D8/D12` e o canto oposto `D8/D12 → A1`).

---

## 3. Por que a largada espelhada / "olhando para fora" falhou nos testes

### Cenário A — Largando no canto errado da quina (saída à esquerda: `ToF[N:1 L:1 S:0 O:0]`)
1. Ao colocar o robô no canto oposto/espelhado apontando perpendicularmente à saída, a borda externa fica na **direita** e a única saída da célula fica à **esquerda** (`O:0` na prévia).
2. Ao receber `k`, [`Navegador.h`](../src/firmware/robo/src/navegacao/Navegador.h) assume `A1` (`> L`), onde a esquerda (`N`) é perímetro externo fechado.
3. [`Mapa::registrarLeituras()`](../src/firmware/robo/src/mapa/Mapa.h) recusa qualquer passagem no perímetro. Com frente e direita com parede, `A1` fecha nos 4 lados (`ToF[N:1 L:1 S:1 O:1]`) e o robô entra imediatamente em **`TRAVADO` (`NAV_INALCANCAVEL`)**.

### Cenário B — Colocando de costas para dentro do labirinto e olhando para fora (`ToF[N:1 L:0 S:0 O:1]`)
1. Nos testes de pista (`17:43:04`–`17:43:10`), ao girar o robô com a frente voltada para a parede externa ("olhando pra fora") e as costas para o corredor interno, a saída caiu na **direita** (`L:0` na prévia), então ele **aceitou largar** e virou `90°` para a direita entrando no corredor ao longo da borda (`A01 → A04`).
2. **Por que travou no fim da reta (`A04`):** nessa orientação invertida, o **interior do labirinto** caiu no lado **`O` (Oeste)** do mapa interno (`coluna = 0`, `A01..A04`), enquanto a borda externa física ficou do lado `L` (Leste).
3. Como [`Mapa.h`](../src/firmware/robo/src/mapa/Mapa.h) **trava o lado `O` da coluna `A` como parede externa fixa (`O:1`)**, mesmo passando por aberturas reais para dentro do labirinto, o robô **ignorava todas elas**, enxergava corredor fechado até a borda da linha 4 e parava em **`TRAVADO` (`ToF[N:0 L:1 S:1 O:1]`)**.
4. **O jeito certo nesse mesmo canto** apareceu por 1 segundo enquanto o robô era girado às `17:42:51` (`ToF[N:0 L:1 S:0 O:1]`): apontar a **frente direto para o corredor aberto ao longo da borda** (mantendo uma borda externa **atrás** e a outra na **esquerda**), deixando todo o interior do labirinto livre do lado **direito** do robô (`A1 → B1 → C1 → D1` abrindo para a linha `02`).

---

## 4. Pendência aberta: implementar modo de largada espelhada (`D1 → A4/A8/A12`)

> **Status:** ainda **NÃO implementado** no código (necessário apenas se precisarem largar exatamente no canto espelhado em pista retangular `8x4` / `12x4`, ou manter o mapa do site sem rotação no `4x4`).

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

## 5. Checklist de pista e hardware antes da próxima rodada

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

### Atalhos rápidos no controle remoto (`scripts/controle_remoto.py` / `./run.sh`)
| Tecla | Ação |
|---|---|
| `k` | Iniciar labirinto (largada autônoma) |
| `s` ou `ESPAÇO` | Freio de emergência imediato |
| `g` | Alternar geometria da pista (`4x4` → `8x4` → `12x4`) |
| `r` | Reiniciar para `AGUARDANDO` após fim/falha |
| `d` | Diagnóstico 1-linha (ToF, encoders, bateria) |
| `9` | Relatório detalhado de bateria |

---

## 6. Calibração Fina no Labirinto Oficial (`18 cm` × `18 cm`)

### Dimensões oficiais vs. pista de teste
- **Labirinto oficial:** célula **`18,0 cm`** (`180 mm` centro-a-centro), paredes com **`5,0 cm`** de altura e **`1,2 cm`** de espessura (vão livre interno = `16,8 cm`).
- **Pista de teste local:** `~17 e pouco cm` (cerca de `1 cm` mais estreita que a oficial — normal o robô aparentar andar um pouco mais e dar leve correção lateral ao passar de 2 paredes → 1 parede).

### Desvios medidos no piso do labirinto (com `CAL_RODA_DIAMETRO_MM = 23.0f`, `CAL_BITOLA_MM = 110.0f`, `CAL_ODOM_ESCALA_RETO = 1.0f`)
1. **Avanço de 1 célula (`[4]`): `19,6 cm` medidos vs. `18,0 cm` oficiais (`+1,6 cm`):**
   - Causa física (mesmo com roda física de `22 mm`): `progressoAvancoPulsos()` aguarda a roda com menos pulsos/volta (`Dir = 138` PPR vs. `Esq = 143` PPR) + deslizamento por inércia na frenagem sobre o piso liso do labirinto.
2. **4 curvas de 90° (`4×[5]`): `~375°` medidos vs. `360°` (`+15°`, ou `~3,75°` por curva):**
   - Causa física: `CAL_BITOLA_MM` representa a distância **centro-a-centro dos pneus** (e não de extremidade externa a extremidade externa). Com `~110 mm` de fora a fora, o centro-a-centro efetivo fica em torno de **`~105,5 mm`**.
3. **Leve tendência inicial à esquerda que se corrige sozinha:**
   - Causada pela pequena assimetria natural entre os dois motores N20 + corredor de teste `~1 cm` mais estreito que `CAL_DIST_IDEAL_PAREDE_LATERAL_MM = 43.0f`; o `ControleReta` corrige automaticamente. Revalidar no labirinto oficial de `18 cm`.

### Ajuste fino pronto para aplicar em [`CalibracaoRobo.h`](../src/firmware/lib/calibracao/src/CalibracaoRobo.h) após medir no labirinto oficial
- [ ] **Medir no piso do labirinto oficial** um avanço de 1 célula (`[4]`) e 4 giros de 90° (`4×[5]`);
- [ ] Se mantiver **`~19,6 cm`** e **`~375°`**, ajustar sem alterar `CAL_RODA_DIAMETRO_MM`:
  - `CAL_ODOM_ESCALA_RETO`: `1.0f` → **`0.92f`** (`18,0 / 19,6`) → corrige **só a reta** para `18,0 cm`;
  - `CAL_BITOLA_MM`: `110.0f` → **`105.5f`** (`110 × 360 / 375`) → corrige **só o giro** para `360°` (centro-a-centro real).
- [ ] Se no piso oficial os valores medidos forem diferentes (`d_medido` cm e `ang_4x90` graus), usar a mesma regra de três:
  - `CAL_ODOM_ESCALA_RETO_novo = CAL_ODOM_ESCALA_RETO_atual * (18.0 / d_medido)`
  - `CAL_BITOLA_MM_novo = CAL_BITOLA_MM_atual * (360.0 / ang_4x90)`
