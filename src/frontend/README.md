# _Frontend_

Painel web de telemetria, diagnóstico ao vivo e replay de corridas do Micromouse, desenvolvido com **React**, **Vite**, **Vitest** e **Playwright**:

- **`src/`:** páginas (`Painel.jsx`), componentes (`Labirinto`, `HistoricoCorridas`, `ReplayCorrida`, `PainelDiagnosticoLogs`, indicadores de status/bateria/RF) e serviços (WebSocket `/ws/telemetria`, acúmulo de paredes em `labirinto.js` e API REST `/api/corridas` e `/api/comandos`).
- **`e2e/`:** suíte Playwright ponta a ponta (funcional, layout desktop `1366x768` / `1920x1080` e layout móvel `360x640` / `412x915`).
- Controles integrados no cabeçalho para envio de comandos ao gateway quando conectado: seletor direto de geometria (`4x4`, `8x4`, `12x4`), botão **Pista (g)** e botão **Resolver (`k`)**.

## Como Executar

Para subir tudo integrado no Linux/macOS (backend + frontend + abertura do navegador + controle remoto), execute `./run.sh` na raiz do repositório. Para rodar o frontend isoladamente a partir de `src/frontend/`:

```bash
# Instalar dependências
npm install

# Iniciar o servidor de desenvolvimento
npm run dev

# Executar os testes unitários
npm test

# Executar os testes uma vez, com relatório de cobertura em coverage/
npm run test:coverage

# Verificar o código com o ESLint e gerar build de produção
npm run lint
npm run build
```

O workflow [`frontend-ci.yml`](../../.github/workflows/frontend-ci.yml) roda lint, testes com cobertura e build em todo PR que altere `src/frontend` ou `src/backend` e publica a tabela de cobertura no resumo da execução. Um segundo job roda os testes E2E e publica o relatório HTML do Playwright no artefato `relatorio-e2e`. O formato das mensagens recebidas pelo WebSocket está no [contrato de dados](../README.md#contrato-de-dados).

## Testes E2E (Playwright)

Os testes de `e2e/` abrem o painel no Chromium e conferem os casos do roteiro de testes (doc 4.4, seção 7) que rodam sem o robô: CT-09 nas três geometrias (com as partes de CT-04 e CT-07 que o painel mostra), CT-15, CT-08 parcial e o recomeço do mapa quando a corrida se repete. O teste de layout desktop (`e2e/layout-desktop.spec.js`, RNF-SFT05) roda à parte no Chromium e no Firefox, em 1366x768 e 1920x1080 (projetos `chromium-1366x768`, `firefox-1920x1080` etc.), e confere que a página não rola na horizontal e que nenhum componente passa dos limites do seu container. O teste de celular (`e2e/layout-movel.spec.js`, RNF-SFT06) roda no Chromium com emulação de celular em 360x640 e 412x915 (projetos `chromium-360x640` e `chromium-412x915`), nas três geometrias, e confere ainda que status, cronômetro e telemetria aparecem inteiros e com fonte de pelo menos 14 px. As verificações de layout compartilhadas ficam em `e2e/layout.js`. O Playwright sobe o Vite na porta 4173, e cada teste sobe o seu próprio backend com o simulador acelerado, numa porta livre. Não é preciso deixar nada rodando antes.

Pré-requisito: o ambiente virtual do backend criado em `src\backend\.venv` (veja o [README do backend](../backend/README.md#como-executar)).

No PowerShell, a partir de `src\frontend`:

```powershell
npm install                           # só na primeira vez
npx playwright install chromium firefox   # só na primeira vez: baixa os navegadores
npm run test:e2e                      # roda os testes (cerca de 1,5 min)
npx playwright show-report            # abre o relatório HTML da última execução
npm run test:e2e:evidencias           # roda e salva prints e vídeo em docs\evidencias\5.3.2.1
```

Para rodar só o layout desktop numa combinação: `npx playwright test --project=firefox-1366x768`. Com `$env:E2E_EVIDENCIAS = "1"`, `npx playwright test layout-desktop` salva o print de cada combinação em `docs\evidencias\5.1.1.3`. Do mesmo jeito, `npx playwright test layout-movel` salva os prints do celular em `docs\evidencias\5.1.1.4`.

Para rodar um teste só, filtre pelo nome: `npx playwright test -g "CT-15"`. Para ver o navegador durante o teste, acrescente `--headed`. Por padrão os testes usam o Python de `src\backend\.venv`; outro Python pode ser indicado com `$env:E2E_PYTHON = "C:\caminho\python.exe"`.

Os resultados ficam em `playwright-report/` e `test-results/`, que não são versionados.

Evite incluir:

- Dependências instaladas: a pasta `node_modules/` deve ser gerada localmente via `npm install` ou equivalente e nunca incluída no repositório.
- Artefatos de build: diretórios como `dist/`, `build/` ou `.next/` são gerados pelo processo de compilação e não devem ser versionados.
- Arquivos de configuração pessoal: arquivos como `.directory` (Linux/KDE) ou configurações locais de editor (ex.: `.vscode/settings.json`), salvo configurações compartilhadas como `.editorconfig`.
- Credenciais e segredos: arquivos `.env` com valores reais nunca devem ser versionados.

> [!WARNING]
> **Não acrescente arquivos referentes ao _backend_ nesta pasta.** Eles deverão ser armazenados na pasta [backend](https://github.com/fcte-pi1/template/tree/main/src/backend) deste repositório.
