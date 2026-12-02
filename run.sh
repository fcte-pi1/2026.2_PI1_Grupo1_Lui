#!/usr/bin/env bash
# ==============================================================================
# SCRIPT DE INICIALIZAÇÃO UNIFICADA - MICROMOUSE (SITE + SERVIDOR + CONTROLE)
# Grupo 1 - PI1 2026.2 (Prof. Lui - FCTE/UnB)
# ==============================================================================
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "======================================================================"
echo "     INICIANDO PLATAFORMA MICROMOUSE (SITE + SERVIDOR + CONTROLE)     "
echo "======================================================================"

# ------------------------------------------------------------------------------
# 1. VERIFICAÇÃO / PREPARAÇÃO DO AMBIENTE PYTHON (.venv)
# ------------------------------------------------------------------------------
VENV_DIR="$SCRIPT_DIR/src/backend/.venv"

if [ ! -d "$VENV_DIR" ] || [ ! -f "$VENV_DIR/bin/activate" ]; then
    echo "[*] Criando ambiente virtual Python (.venv)..."
    python3 -m venv "$VENV_DIR"
    ln -sfn "$VENV_DIR" "$SCRIPT_DIR/.venv"
    echo "[*] Instalando dependências do backend..."
    "$VENV_DIR/bin/pip" install --quiet -r "$SCRIPT_DIR/src/backend/requirements.txt"
fi

# ------------------------------------------------------------------------------
# 2. IDENTIFICAÇÃO DE ARGUMENTOS, LABIRINTO E PORTA SERIAL DO GATEWAY (ESP8266)
# ------------------------------------------------------------------------------
PORTA_ARG=""
MODO_SIMULADOR=false
ABRIR_CONTROLE=true
ABRIR_BROWSER=true

for arg in "$@"; do
    case "$arg" in
        --simulador|-s)
            MODO_SIMULADOR=true
            ;;
        --sem-controle|--no-remote)
            ABRIR_CONTROLE=false
            ;;
        --sem-browser|--no-browser)
            ABRIR_BROWSER=false
            ;;
        4x4|8x4|12x4)
            export SIMULADOR_LABIRINTO="$arg"
            ;;
        /dev/tty*)
            PORTA_ARG="$arg"
            ;;
    esac
done

# Se não houver terminal interativo (ex.: pipe/CI), não abre o controle interativo.
if [ ! -t 0 ]; then
    ABRIR_CONTROLE=false
fi

PORTA_BY_ID="$(find /dev/serial/by-id -maxdepth 1 \( -iname '*1a86*' -o -iname '*ch340*' -o -iname '*qinheng*' \) 2>/dev/null | head -n 1 || true)"

if [ -n "$PORTA_ARG" ] && [ -e "$PORTA_ARG" ]; then
    PORTA_DETECTADA="$PORTA_ARG"
elif [ -n "$SERIAL_PORTA" ] && [ -e "$SERIAL_PORTA" ]; then
    PORTA_DETECTADA="$SERIAL_PORTA"
elif [ -n "$PORTA_BY_ID" ] && [ -e "$PORTA_BY_ID" ]; then
    PORTA_DETECTADA="$(readlink -f "$PORTA_BY_ID")"
elif [ -e "/dev/ttyUSB0" ]; then
    PORTA_DETECTADA="/dev/ttyUSB0"
elif [ -e "/dev/ttyUSB1" ]; then
    PORTA_DETECTADA="/dev/ttyUSB1"
elif [ -e "/dev/ttyACM0" ]; then
    PORTA_DETECTADA="/dev/ttyACM0"
else
    PORTA_DETECTADA=""
fi

if [ "$MODO_SIMULADOR" = true ]; then
    echo "[*] Modo forçado: SIMULADOR DE LABIRINTO VIRTUAL"
    export TELEMETRIA_FONTE="simulador"
    export SIMULADOR_CENARIO="${SIMULADOR_CENARIO:-completa}"
    export SIMULADOR_LABIRINTO="${SIMULADOR_LABIRINTO:-8x4}"
elif [ -n "$PORTA_DETECTADA" ]; then
    echo "[+] Gateway ESP8266 detectado na porta: $PORTA_DETECTADA"
    export TELEMETRIA_FONTE="serial"
    export SERIAL_PORTA="$PORTA_DETECTADA"
    export SERIAL_BAUD=115200

    # Em Linux, garante permissão de leitura/escrita na porta serial automaticamente
    if [ "$(uname -s)" = "Linux" ]; then
        if [ ! -r "$SERIAL_PORTA" ] || [ ! -w "$SERIAL_PORTA" ]; then
            echo "[*] Liberando permissão da porta serial $SERIAL_PORTA (sudo chmod 666)..."
            sudo chmod 666 "$SERIAL_PORTA"
        else
            echo "[+] Permissão de leitura/escrita já liberada em $SERIAL_PORTA."
        fi
    fi
else
    echo "[!] AVISO: Nenhuma placa serial USB encontrada em /dev/ttyUSB*."
    echo "[*] Ativando modo SIMULADOR automático para exibição no site."
    export TELEMETRIA_FONTE="simulador"
    export SIMULADOR_CENARIO="${SIMULADOR_CENARIO:-completa}"
    export SIMULADOR_LABIRINTO="${SIMULADOR_LABIRINTO:-8x4}"
fi

# ------------------------------------------------------------------------------
# 3. VERIFICAÇÃO DO FRONTEND (NODE / NPX / NODE_MODULES)
# ------------------------------------------------------------------------------
if ! command -v node >/dev/null 2>&1 || ! command -v npx >/dev/null 2>&1; then
    echo "[ERRO] Node.js/npx não encontrados no sistema." >&2
    echo "       Instale Node.js e npm antes de subir o painel web (ex. no Arch Linux):" >&2
    echo "       sudo pacman -S nodejs npm" >&2
    exit 1
fi

if [ ! -d "$SCRIPT_DIR/src/frontend/node_modules" ]; then
    echo "[*] Instalando dependências do frontend (npm install)..."
    (cd "$SCRIPT_DIR/src/frontend" && npm install --silent)
fi

# ------------------------------------------------------------------------------
# 4. FUNÇÃO DE LIMPEZA E ENCERRAMENTO SEGURO (Ctrl+C ou sair do controle 'q')
# ------------------------------------------------------------------------------
BACKEND_PID=""
FRONTEND_PID=""
BACKEND_LOG="/tmp/micromouse-backend.log"
FRONTEND_LOG="/tmp/micromouse-frontend.log"

cleanup() {
    trap - SIGINT SIGTERM EXIT
    echo ""
    echo "======================================================================"
    echo "  Encerrando servidor backend e frontend..."
    echo "======================================================================"
    if [ -n "$BACKEND_PID" ]; then
        pkill -P "$BACKEND_PID" 2>/dev/null || true
        kill "$BACKEND_PID" 2>/dev/null || true
    fi
    if [ -n "$FRONTEND_PID" ]; then
        pkill -P "$FRONTEND_PID" 2>/dev/null || true
        kill "$FRONTEND_PID" 2>/dev/null || true
    fi
    wait 2>/dev/null || true
    echo "  Todos os processos foram encerrados com sucesso."
    exit 0
}

trap cleanup SIGINT SIGTERM EXIT

esperar_http() {
    local url="$1"
    local tentativas="${2:-30}"
    "$VENV_DIR/bin/python" - "$url" "$tentativas" <<'PY'
import sys, time, urllib.request
url = sys.argv[1]
tentativas = int(sys.argv[2])
for _ in range(tentativas):
    try:
        with urllib.request.urlopen(url, timeout=0.5) as resp:
            if resp.status < 500:
                sys.exit(0)
    except Exception:
        time.sleep(0.3)
sys.exit(1)
PY
}

abrir_navegador() {
    local url="$1"
    if [ "$ABRIR_BROWSER" != true ]; then
        return 0
    fi
    if [ "$(uname -s)" = "Linux" ]; then
        if { [ -n "${DISPLAY:-}" ] || [ -n "${WAYLAND_DISPLAY:-}" ]; } && command -v xdg-open >/dev/null 2>&1; then
            xdg-open "$url" >/dev/null 2>&1 &
        fi
    elif [ "$(uname -s)" = "Darwin" ] && command -v open >/dev/null 2>&1; then
        open "$url" >/dev/null 2>&1 &
    fi
}

# ------------------------------------------------------------------------------
# 5. INICIALIZAÇÃO DO BACKEND (FASTAPI / UVICORN NA PORTA 8000)
# ------------------------------------------------------------------------------
echo -e "\n[1/3] Iniciando Backend FastAPI (Porta 8000)..."
if [ "$ABRIR_CONTROLE" = true ]; then
    "$VENV_DIR/bin/uvicorn" app.main:app \
        --app-dir "$SCRIPT_DIR/src/backend" \
        --host 0.0.0.0 \
        --port 8000 \
        --log-level info >"$BACKEND_LOG" 2>&1 &
else
    "$VENV_DIR/bin/uvicorn" app.main:app \
        --app-dir "$SCRIPT_DIR/src/backend" \
        --host 0.0.0.0 \
        --port 8000 \
        --log-level info &
fi
BACKEND_PID=$!

if ! esperar_http "http://127.0.0.1:8000/health" 35; then
    echo "[ERRO] Backend não respondeu na porta 8000." >&2
    if [ "$ABRIR_CONTROLE" = true ] && [ -f "$BACKEND_LOG" ]; then
        echo "--- Últimas linhas de $BACKEND_LOG ---" >&2
        tail -n 20 "$BACKEND_LOG" >&2
    fi
    exit 1
fi

# ------------------------------------------------------------------------------
# 6. INICIALIZAÇÃO DO FRONTEND (VITE REACT NA PORTA 5173)
# ------------------------------------------------------------------------------
echo "[2/3] Iniciando Frontend React (Vite - Porta 5173)..."
if [ "$ABRIR_CONTROLE" = true ]; then
    (cd "$SCRIPT_DIR/src/frontend" && exec npx vite --host 0.0.0.0 --port 5173) >"$FRONTEND_LOG" 2>&1 &
else
    (cd "$SCRIPT_DIR/src/frontend" && exec npx vite --host 0.0.0.0 --port 5173) &
fi
FRONTEND_PID=$!

esperar_http "http://127.0.0.1:5173" 35 || true
abrir_navegador "http://localhost:5173"

echo ""
echo "======================================================================"
echo "  SISTEMA OPERACIONAL EM EXECUÇÃO:"
echo "  - Painel Web (Frontend) : http://localhost:5173"
echo "  - Servidor API (Backend): http://localhost:8000"
if [ "$TELEMETRIA_FONTE" = "serial" ]; then
echo "  - Telemetria Gateway   : $SERIAL_PORTA (115200 bps)"
echo "  - Geometria do Robô    : Determinada dinamicamente pelo Robô ESP32"
else
echo "  - Telemetria Gateway   : Simulador Virtual ($SIMULADOR_LABIRINTO)"
fi
if [ "$ABRIR_CONTROLE" = true ]; then
echo "  - Logs em segundo plano: $BACKEND_LOG | $FRONTEND_LOG"
fi
echo "======================================================================"

# ------------------------------------------------------------------------------
# 7. CONTROLE REMOTO INTEGRADO AO BACKEND (COMPARTILHA A MESMA SERIAL DO SITE)
# ------------------------------------------------------------------------------
if [ "$ABRIR_CONTROLE" = true ]; then
    echo "[3/3] Abrindo Controle Remoto sincronizado com o Site (digite 'q' ou Ctrl+C para encerrar tudo)..."
    "$VENV_DIR/bin/python" "$SCRIPT_DIR/scripts/controle_remoto.py" \
        --backend "http://127.0.0.1:8000" \
        --painel "http://localhost:5173" || true
else
    echo "  Pressione [Ctrl + C] para encerrar a aplicação a qualquer momento."
    echo "======================================================================"
    wait "$BACKEND_PID" "$FRONTEND_PID"
fi
