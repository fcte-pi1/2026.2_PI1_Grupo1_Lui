# Relatório de encerramento do projeto

**Projeto Integrador 1 · Micromouse · Grupo 1 · FCTE/UnB · 2026.2**  
**Orientador:** Prof. Lui T. C. Habl

## Resumo executivo

O Grupo 1 desenvolveu um robô do tipo Micromouse para explorar, mapear e resolver labirintos de traçado desconhecido. O repositório registra a implementação de um painel web de telemetria com histórico de corridas.

O protótipo integrou um chassi em PETG, tração com motores e encoders, alimentação por bateria LiPo 2S e um ESP32 embarcado com sensores de distância VL53L0X. O firmware combinou odometria, detecção de paredes e o algoritmo Flood Fill. A telemetria seguiu do robô por ESP-NOW até um gateway ESP8266, que enviou os dados ao backend FastAPI e ao painel React. O histórico de corridas foi implementado com persistência em MySQL.

Na apresentação final de **3 de dezembro de 2026**, segundo o relato da equipe, o Micromouse chegou ao objetivo sem intervenção humana em três percursos. A bateria indicava 100% antes da primeira corrida e 88% após os três circuitos, uma queda de 12 pontos percentuais. A equipe informou um gasto final de **R$ 950,00**, incluindo o robô e o labirinto construído pelo grupo.

| Labirinto | Geometria | Tempo de conclusão informado | Resultado |
|---|---|---|---|
| 1 | 4 × 4 | 19 s | Chegou ao objetivo sem intervenção |
| 2 | 4 × 4 | 21 s | Chegou ao objetivo sem intervenção |
| 3 | 8 × 4 | 25 s | Chegou ao objetivo sem intervenção |

Os tempos foram registrados em segundos conforme a apuração da equipe na apresentação (19 s, 21 s e 25 s). O labirinto 1 teve o menor tempo registrado (**19 s**), com diferença de **2 s** entre os dois percursos 4 × 4, e os três circuitos foram concluídos dentro do limite de 3 minutos do RF-SFT03 e do teto de 10 minutos por tentativa. O detalhamento consta na [avaliação de desempenho](8%20-%20Avalia%C3%A7%C3%A3o%20de%20desempenho.md).

## Discussão de resultados

### Planejado x realizado

| Item | Planejado | Realizado |
|---|---|---|
| Objetivos | Desenvolver um Micromouse autônomo, com comprimento e largura de até 165 mm, e um painel web com histórico de telemetria, conforme o TAP. | A equipe relatou três conclusões autônomas na apresentação, em dois percursos de 4 × 4 e um de 8 × 4. O relatório de integração registra envelope de 125 × 125 mm e funcionamento da cadeia de telemetria nos ensaios. |
| Prazos | Período de 24/08/2026 a 04/12/2026 conforme o TAP, com marcos previstos no [cronograma](5%20-%20Cronograma.md): AP2 (08/09), AP3 (11/09), AP4 (16/09), AP5 (28/09), AP6 (30/09), AP12 (26/10), AP18 (23/11), APT (01/12; Gantt até 02/12) e AP20 (04/12/2026). | Os marcos de planejamento, subsistemas e integração (AP2 em 08/09, AP6 em 30/09, AP12 em 26/10 e AP18 em 23/11) foram entregues nas datas previstas. A calibração final ocorreu em 02/12/2026, a apresentação final (APT) aconteceu em 03/12/2026 (1 a 2 dias após o marco do cronograma, dentro do término de 04/12/2026 previsto no TAP) e o encerramento (AP20) foi concluído em 04/12/2026, no prazo. |
| Orçamento | O TAP estimou R$ 850,00. A AP6 previu R$ 1.086,20 em bens, serviços e contingência e estimou R$ 17.100,00 em mão de obra estudantil. | O desembolso informado pela equipe foi de R$ 950,00 para o robô e o labirinto construído pelo grupo. São R$ 100,00 acima da estimativa do TAP e R$ 136,20 abaixo da previsão da AP6 para bens, serviços e contingência. A mão de obra estudantil pertence à estimativa acadêmica da AP6. |
| Escopo | Desenvolver o protótipo físico, o firmware de navegação, o gateway de comunicação e o painel com histórico, conforme o TAP e a EAP. | O relatório de integração documenta o protótipo montado em placa ilhada e a cadeia de telemetria. O histórico do Git registra a implementação da navegação e do painel com histórico. |

Fontes do comparativo no repositório: [TAP](1%20-%20TAP.md), [requisitos](2%20-%20Requisitos.md), [EAP](3%20-%20EAP.md), [orçamento](6%20-%20Or%C3%A7amento.md) e [relatório de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md).

### Cronograma realizado

As datas dos commits e das integrações são as do registro no Git. A data da apresentação foi informada pela equipe.

| Data | Marco registrado | Fonte |
|---|---|---|
| 08/09/2026 | Integração do Termo de Abertura do Projeto no repositório. | [Commit `0f259e4`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/0f259e4) |
| 30/09/2026 | Revisão da planilha de orçamento. | [Commit `7e338a8`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/7e338a8) |
| 19/10/2026 | Integração do painel web com o backend por WebSocket. | [Commit `5a6627a`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/5a6627a) |
| 20/10/2026 | Integração da implementação da navegação autônoma. | [Commit `436f440`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/436f440) |
| 26/10/2026 | Integração dos relatórios de testes de Estruturas, Energia, Eletrônica e Software. | [Estruturas](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/ade55a9), [Energia](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/3483f53), [Eletrônica](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/62778c3) e [Software](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/974dfa8) |
| 04/11/2026 | Integração da consulta ao histórico com filtros e persistência de corridas. | [Commit `066e3e7`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/066e3e7) |
| 23/11/2026 | Registro do comissionamento, da calibração e dos testes de integração no relatório 7.5. | [Commit `22f89b1`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/22f89b1) |
| 27/11/2026 | Integração do cenário de speed run no simulador e da comparação no histórico do painel. | [Commit `8f339ad`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8f339ad) |
| 02/12/2026 | Registro do ajuste de odometria e controle lateral no firmware. | [Commit `8c3f292`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8c3f292) |
| 03/12/2026 | Apresentação final do Micromouse. | Relato da equipe |
| 04/12/2026 | Consolidação da avaliação de desempenho (arquivo 8) e do relatório de encerramento (arquivo 9) para a AP20. | Repositório (`docs/`) |

### Lições aprendidas

- **Registrar as correções de bancada.** O relatório de integração documenta a revisão das soldas e dos contatos no barramento I²C e a resposta conjunta dos sensores após os ajustes. [Relatório de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md)
- **Registrar os ensaios em simulação e em pista.** O histórico do Git identifica a versão do cenário simulado e a revisão de calibração de pista. Para comparar resultados, cada registro de corrida precisa identificar o ambiente e a versão usada. [Simulador](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8f339ad) · [Calibração](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8c3f292)
- **Preservar o registro original da cronometragem.** Padronizar a unidade de medida (segundos) e o critério de início e fim do percurso no momento da coleta evita ambiguidades de transcrição e facilita a conferência com a ficha dos professores.

### Recomendações para projetos futuros

1. Organizar a validação em etapas de bancada, corredor, labirinto completo e ensaio geral, com responsáveis e critérios de aceite definidos antes da execução.
2. Registrar, em cada corrida oficial, geometria, versão do firmware, tempo, tentativas, chegada, intervenções e leituras de bateria. Vincular esses dados aos vídeos ou às exportações do histórico.
3. Medir a tensão durante os picos de tração e verificar o comportamento do robô sob carga antes da prova. A montagem documentada no fim do projeto operou sem os capacitores externos de filtragem originalmente previstos.
4. Lançar compras e horas realizadas ao longo do semestre. Conciliar a diferença entre a estimativa inicial do TAP e a planilha detalhada da AP6 já na revisão do orçamento.
5. Atualizar o cronograma a partir das entregas registradas nas issues e fechar cada marco com data efetiva, versão do código e evidência de aceite.

### Evidências de prototipagem e apresentação

- [Montagem dos sensores de distância em protoboard](evidencias/ap20/sensores-em-protoboard.jpeg)
- [Protótipo integrado em bancada](evidencias/ap20/micromouse-na-bancada.jpeg) e [vídeo de bancada](evidencias/ap20/prototipo-em-bancada.mp4)
- [Equipe durante a montagem](evidencias/ap20/equipe-durante-a-montagem.jpeg) e [equipe com o Micromouse](evidencias/ap20/equipe-com-o-micromouse.jpeg)
- [Trechos de navegação e resultados por labirinto](8%20-%20Avalia%C3%A7%C3%A3o%20de%20desempenho.md#registros-em-video)

### Versão do firmware e corrida otimizada

O repositório identifica `src/firmware/robo/` como firmware oficial de prova e documenta `src/firmware/geral/` (ambiente padrão `esp32dev`, com `CAL_BITOLA_MM = 109.0f` e `CAL_ODOM_ESCALA_RETO = 0.95f` validado nos três labirintos oficiais no commit `8c3f292`, além das variantes `geral-alto` `0.96` e `geral-baixo` `0.94` do commit `306d262`) como o binário unificado usado em pista e bancada, em conjunto com `src/firmware/gateway/` (`esp8266`). [Documentação dos firmwares](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/blob/e229faf/src/firmware/README.md) · [Calibração final `8c3f292`](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8c3f292)

A `main` contém o cálculo da rota mais curta (PR `#204`), o cenário de speed run do simulador e a comparação no histórico do painel (PR `#205`). A implementação embarcada com curvas contínuas permanece registrada no commit `2887965` da branch `feat/196-57-speed-run-firmware`, sem integração ao firmware oficial da `main` utilizado na pista. [Simulador e painel #205](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/pull/205) · [Implementação embarcada](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/2887965)

### Questões em aberto

- **Ausência de capacitores de filtragem no circuito físico:** conforme registrado em `AGENTS.md`, os capacitores externos (`470 µF`, `100 µF` e `100 nF`) não compõem a montagem física final, exigindo partida com rampa suave e `CAL_USAR_WALL_SQUARING = false` para evitar quedas de tensão sob pico de tração.
- **Modo de largada espelhada (`D1 → A4/A8/A12`):** conforme documentado em `hw/CHECKLIST_POSICIONAMENTO_LABIRINTO.md`, a navegação atual opera com ponto de partida fixo em `A1`, ficando o modo espelhado como evolução futura.
- **Incorporação do speed run embarcado na `main`:** a branch `feat/196-57-speed-run-firmware` (`2887965`) permanece como evolução futura separada da versão oficial validada na apresentação.

## Conclusões

Na apresentação final de 3 de dezembro de 2026, o Micromouse concluiu de forma autônoma dois percursos de 4 × 4 (19 s e 21 s) e um de 8 × 4 (25 s). O menor tempo corresponde ao labirinto 1 (19 s), atendendo ao critério de tempo do requisito RF-SFT03 (< 3 minutos) e ao limite de 10 minutos da prova, com o encerramento da AP20 entregue em 04/12/2026 conforme o prazo previsto. O histórico do Git e os relatórios de ensaio documentam a evolução do protótipo e a integração da telemetria.
