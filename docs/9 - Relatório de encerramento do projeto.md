# Relatório de encerramento do projeto

**Projeto Integrador 1 · Micromouse · Grupo 1 · FCTE/UnB · 2026.2**  
**Orientador:** Prof. Lui T. C. Habl

## Resumo executivo

O Grupo 1 desenvolveu um robô do tipo Micromouse para explorar, mapear e resolver labirintos de traçado desconhecido. O repositório registra a implementação de um painel web de telemetria com histórico de corridas.

O protótipo integrou um chassi em PETG, tração com motores e encoders, alimentação por bateria LiPo 2S e um ESP32 embarcado com sensores de distância VL53L0X. O firmware combinou odometria, detecção de paredes e o algoritmo Flood Fill. A telemetria seguiu do robô por ESP-NOW até um gateway ESP8266, que enviou os dados ao backend FastAPI e ao painel React. O histórico de corridas foi implementado com persistência em MySQL.

Na apresentação final de **3 de dezembro de 2026**, segundo o relato da equipe, o Micromouse chegou ao objetivo sem intervenção humana em três percursos. A bateria indicava 100% antes da primeira corrida e 88% após os três circuitos, uma queda de 12 pontos percentuais. A equipe informou um gasto final de **R$ 950,00**, incluindo o robô e o labirinto construído pelo grupo.

| Labirinto | Geometria | Tempo de conclusão informado | Resultado |
|---|---|---|---|
| 1 | 4 × 4 | 0,19 s | Chegou ao objetivo sem intervenção |
| 2 | 4 × 4 | 0,21 s | Chegou ao objetivo sem intervenção |
| 3 | 8 × 4 | 0,25 s | Chegou ao objetivo sem intervenção |

Os tempos e a unidade foram transcritos conforme a informação mais recente da equipe. Conferência da unidade, do intervalo cronometrado e do número de tentativas na ficha dos professores: **[PENDENTE DE CONFIRMAÇÃO]**. O labirinto 1 teve o menor tempo informado. A diferença de 0,02 s entre os dois percursos 4 × 4 descreve os registros dessas corridas. Uma comparação de desempenho exige conhecer o traçado e usar o mesmo método de cronometragem. O detalhamento consta na [avaliação de desempenho](8%20-%20Avalia%C3%A7%C3%A3o%20de%20desempenho.md).

## Discussão de resultados

### Planejado x realizado

| Item | Planejado | Realizado |
|---|---|---|
| Objetivos | Desenvolver um Micromouse autônomo, com comprimento e largura de até 165 mm, e um painel web com histórico de telemetria, conforme o TAP. | A equipe relatou três conclusões autônomas na apresentação, em dois percursos de 4 × 4 e um de 8 × 4. O relatório de integração registra envelope de 125 × 125 mm e funcionamento da cadeia de telemetria nos ensaios. |
| Prazos | Datas-base dos marcos para aferir desvios: **[PENDENTE DE CONFIRMAÇÃO]**. | Os marcos documentados estão no cronograma realizado. A apresentação aconteceu em 3 de dezembro de 2026, conforme informação da equipe. |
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

### Lições aprendidas

- **Registrar as correções de bancada.** O relatório de integração documenta a revisão das soldas e dos contatos no barramento I²C e a resposta conjunta dos sensores após os ajustes. [Relatório de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md)
- **Registrar os ensaios em simulação e em pista.** O histórico do Git identifica a versão do cenário simulado e a revisão de calibração de pista. Para comparar resultados, cada registro de corrida precisa identificar o ambiente e a versão usada. [Simulador](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8f339ad) · [Calibração](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8c3f292)
- **Preservar o registro original da cronometragem.** A verificação dos tempos da apresentação depende da ficha com a unidade de medida e a definição do início e do fim do percurso.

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

O repositório identifica `src/firmware/robo/` como firmware oficial de prova e documenta `src/firmware/geral/` como a variante que combina navegação autônoma e funções de bancada. A versão gravada no ESP32 para a apresentação está **[PENDENTE DE CONFIRMAÇÃO]**. [Documentação dos firmwares](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/blob/e229faf/src/firmware/README.md)

A `main` contém o cenário de speed run do simulador e o suporte no painel e no histórico. A implementação embarcada com curvas contínuas está no commit `2887965` da branch `feat/196-57-speed-run-firmware`. A execução física desse modo na apresentação está **[PENDENTE DE CONFIRMAÇÃO]**. [Simulador e painel #205](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/pull/205) · [Implementação embarcada](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/2887965)

### Questões em aberto

- Ficha dos professores para conferir a unidade, o intervalo cronometrado e o número de tentativas: **[PENDENTE DE CONFIRMAÇÃO]**.
- Aprovação do orientador na AP18: **[PENDENTE DE CONFIRMAÇÃO]**, conforme o campo do relatório 7.5.
- Data da entrega da [AP20 #154](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/issues/154): **[PENDENTE DE CONFIRMAÇÃO]**.

## Conclusões

Segundo o relato da equipe, o Micromouse concluiu de forma autônoma dois percursos de 4 × 4 e um de 8 × 4 na apresentação. O menor tempo informado corresponde ao labirinto 1. A conformidade com o critério de tempo da prova depende da conferência da ficha dos professores. O histórico do Git e os relatórios de ensaio documentam a evolução do protótipo e a integração da telemetria.
