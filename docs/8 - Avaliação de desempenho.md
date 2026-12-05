# Avaliação de Desempenho da Equipe

**PI1 · Micromouse · Grupo 1 · FCTE/UnB · 2026.2**

## Desempenho do protótipo na apresentação final

Na apresentação final de **3 de dezembro de 2026**, segundo o relato da equipe, o Micromouse chegou ao objetivo **sem intervenção humana** em três percursos, dois de **4 × 4** e um de **8 × 4** células.

| Labirinto | Geometria | Tempo de conclusão informado | Resultado |
|---|---|---|---|
| 1 | 4 × 4 | 19 s | Chegou ao objetivo sem intervenção |
| 2 | 4 × 4 | 21 s | Chegou ao objetivo sem intervenção |
| 3 | 8 × 4 | 25 s | Chegou ao objetivo sem intervenção |

Os tempos foram registrados em segundos conforme os dados apurados pela equipe na apresentação (19 s, 21 s e 25 s), todos concluídos em 3 de dezembro de 2026 sem intervenção humana.

A bateria estava em **100% antes da primeira corrida** e indicava **88% após os três circuitos**, uma queda de **12 pontos percentuais** no conjunto da apresentação.

### Comparação com os critérios de avaliação

| Critério | Resultado e evidência |
|---|---|
| Compatibilidade com as geometrias oficiais (RNF-SFT02) | Os resultados da apresentação abrangem duas geometrias, 4 × 4 e 8 × 4. A cobertura completa do requisito deve ser avaliada com os registros dos ensaios de integração. |
| Chegada ao objetivo sem intervenção (RF-SFT03 e RNF-SFT01) | A equipe confirmou que o robô chegou ao objetivo de forma autônoma nas três corridas concluídas. |
| Tempo de prova | O menor tempo foi de **19 s** (labirinto 1), com diferença de **2 s** entre os dois percursos 4 × 4 (19 s e 21 s) e **25 s** no percurso 8 × 4. Todos os percursos atenderam ao critério de tempo do RF-SFT03 (< 3 minutos no 4 × 4) e ao limite de 10 minutos por tentativa. |
| Corrida otimizada (RF-SFT09 e RF-SFT10) | O cenário de speed run e o cálculo de rota mais curta estão integrados na `main` (PR `#205` e PR `#204`), enquanto a implementação embarcada com curvas contínuas (`2887965`) permaneceu isolada na branch `feat/196-57-speed-run-firmware`, não tendo sido incorporada ao firmware oficial da `main` usado na pista (`src/firmware/geral/` e `src/firmware/robo/`). |
| Telemetria e bateria | A equipe informou a carga no início e no fim da sequência completa. A transmissão de dados e a leitura da bateria também foram verificadas nos testes de integração. |

Consulte os [requisitos](2%20-%20Requisitos.md), os [testes de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md) e o [cronograma realizado no relatório de encerramento](9%20-%20Relat%C3%B3rio%20de%20encerramento%20do%20projeto.md#cronograma-realizado).

### Registros em vídeo

Os clipes mostram trechos de navegação no labirinto. Os tempos da tabela vêm do relato da equipe.

- [Navegação em vista superior](evidencias/ap20/navegacao-vista-superior.mp4)
- [Navegação em pista, trecho 1](evidencias/ap20/navegacao-trecho-1.mp4)
- [Navegação em pista, trecho 2](evidencias/ap20/navegacao-trecho-2.mp4)

## Destaques individuais

- **Eduardo Lobo Moreira** demonstrou empenho na preparação do robô para a pista. O histórico registra sua atuação na calibração da odometria e no ajuste do controle lateral. [Ajustes de calibração](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/commit/8c3f292)
- **Leonardo Augusto**, subgerente de Eletrônica, destacou-se pelo empenho na integração entre eletrônica e software. Participou da validação dos sensores de distância e da tração e consta entre os responsáveis por testes de navegação e pela corrida integrada. [Testes de hardware](7.3%20-%20Testes%20de%20hardware.md) · [Testes de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md)
- **Humberto Alencar** destacou-se pelo empenho no núcleo de Estruturas. Atuou nas atividades de fabricação e aferição do chassi e na montagem final que reuniu placa, bateria e sensores no protótipo. [Fabricação e aferição #126](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/issues/126) · [Montagem final #148](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/issues/148)
- **Pedro Ian**, subgerente de Software, destacou-se pelo empenho na integração entre navegação autônoma e telemetria. Participou da validação do Flood Fill e da ligação do firmware embarcado com o sistema de monitoramento. [Integração #149](https://github.com/fcte-pi1/2026.2_PI1_Grupo1_Lui/issues/149) · [Testes de integração](7.5%20-%20Testes%20de%20integra%C3%A7%C3%A3o.md)

## Avaliação individual

Os 19 integrantes tiveram bom desempenho. A avaliação da equipe atribui a todos a classificação `+++++` (atende às expectativas) nos critérios do modelo da disciplina.

| Nome | Avaliação Geral | Motivação | Comprometimento | Conhecimento Técnico | Cumpriu Prazos | Comunicação | Gestão de Conflitos |
|---|---|---|---|---|---|---|---|
| Alexandre Henrique Almeida Valadares Sousa | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Antônio José Magalhães Leão Júnior | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Antônio Lucas de Araújo Lima | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Breno Teixeira | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Carlos Henrique de Paiva Muniz | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Daniel Almeida Frota | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Davi Sakai | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| **Eduardo Lobo Moreira** | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Gustavo Antônio | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| **Humberto Alencar** | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| João Pedro Jaime | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| João Vitor Sales Ibiapina | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| **Leonardo Augusto** | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Lucas Oliveira de Paula | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Lucas Peixoto Rodrigues | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Mariana Solano de Brito Elias | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Pedro Franco Cavalcanti Rêgo | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| **Pedro Ian** | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |
| Rafaela Trajano Ruas | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ | +++++ |

| Avaliação | Significado |
|---|---|
| **+++++** | Atende às expectativas |
| **+++** | Requer pequenas melhorias |
| **+** | Requer grandes melhorias |
