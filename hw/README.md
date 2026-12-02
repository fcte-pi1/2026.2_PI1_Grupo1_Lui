# _Hardware_

Esta pasta armazena os artefatos de engenharia de hardware, esquemáticos, placa de circuito impresso (PCB Shield), roteiro de bancada e referências do projeto **Micromouse (Grupo 1 - PI1 2026.2 FCTE/UnB)**.

> [!NOTE]
> Todos os firmwares ativos do robô, gateway, bancada e diagnóstico ToF estão centralizados em [`src/firmware/`](../src/firmware/).

---

## Conteúdo do Diretório

* [`CHECKLIST_POSICIONAMENTO_LABIRINTO.md`](CHECKLIST_POSICIONAMENTO_LABIRINTO.md): Guia de posicionamento nos 4 cantos do labirinto, diagnóstico de largada espelhada e checklist pré-prova.
* [`CHECKLIST_SEGURANCA_PONTE_H.md`](CHECKLIST_SEGURANCA_PONTE_H.md): Checklist elétrico para Ponte H TB6612FNG, capacitores de proteção, regulador Buck e bateria LiPo 2S.
* [`micromouse_shield/`](micromouse_shield/): Projeto de CAD da placa Shield Rev 2.0 (KiCad 8), contemplando esquemático elétrico, layout de roteamento, PDF do circuito e diagrama de blocos.
* [`testes/`](testes/): Tabela oficial de pinagem ([`TABELA_PINAGEM_PORTAS_HARDWARE.md`](testes/TABELA_PINAGEM_PORTAS_HARDWARE.md)) e simulador de labirinto MMS ([`mms/`](testes/mms/)).
