# Mecânica e Estruturas — Micromouse (Grupo 1)

Esta pasta reúne os arquivos do projeto estrutural do Micromouse (modelagem CAD em CATIA).

O detalhamento das decisões de projeto (chassi, tração e rodagem, materiais, verificação de requisitos e rastreabilidade) está no documento **4.1 — Projeto Conceitual de Estruturas** (AP5): [Projeto Conceitual de Estruturas](/docs/4.1%20-%20Projeto%20conceitual%20de%20estruturas.md).

---

## Estrutura da pasta

```text
mec/
├── README.md
└── cad/            # peças nativas do CATIA (.CATPart)
```

---

## Arquivos CAD (CATIA) em `cad/`

| Arquivo | Descrição |
| --- | --- |
| `base inferior2.CATPart` | Base inferior do chassi (acomoda motores N20 e suportes) |
| `base superior2.CATPart` | Base superior do chassi (acomoda eletrônica e bateria) |
| `suporte bateria.CATPart` | Suporte estrutural da bateria LiPo 2S |
| `pino bateria.CATPart` | Pino de travamento do conjunto de bateria |
| `trava motor.CATPart` | Presilha/trava mecânica dos motores N20 |

> Os arquivos nativos `.CATPart` exigem licença do CATIA para abrir. As vistas e imagens do chassi utilizadas nos relatórios ficam centralizadas em [`docs/`](../docs/).
