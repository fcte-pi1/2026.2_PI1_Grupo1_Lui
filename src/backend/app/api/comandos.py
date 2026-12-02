"""Endpoints de comando remoto do painel para o gateway/robô."""

import asyncio
from typing import Literal

from fastapi import APIRouter, Request
from fastapi.responses import JSONResponse
from pydantic import BaseModel, Field, field_validator
import serial

router = APIRouter(prefix="/api/comandos", tags=["comandos"])

COMANDOS_GEOMETRIA: dict[str, str] = {
    "g": "g",
    "alternar": "g",
    "4x4": "j",
    "8x4": "l",
    "12x4": "n",
}


class PedidoGeometria(BaseModel):
    geometria: Literal["g", "alternar", "4x4", "8x4", "12x4"] = "g"


class PedidoComando(BaseModel):
    comando: str = Field(..., min_length=1, max_length=16)

    @field_validator("comando")
    @classmethod
    def validar_ascii_imprimivel(cls, valor: str) -> str:
        if any(ord(c) < 32 or ord(c) > 126 for c in valor):
            raise ValueError("comando deve conter apenas caracteres ASCII imprimíveis")
        return valor


async def _despachar_comando_serial(
    request: Request,
    comando: str,
    detalhe_simulador: str,
) -> dict[str, object] | JSONResponse:
    fonte = getattr(request.app.state, "fonte", None)
    if fonte is None:
        return JSONResponse(
            status_code=503,
            content={"detail": "Nenhuma fonte de telemetria configurada."},
        )
    if hasattr(fonte, "enviar_comando"):
        try:
            for idx, ch in enumerate(comando):
                if idx > 0:
                    await asyncio.sleep(0.05)
                await fonte.enviar_comando(ch)
        except (RuntimeError, OSError, serial.SerialException) as erro:
            return JSONResponse(status_code=503, content={"detail": str(erro)})
        return {"enviado": True, "comando": comando}

    return {
        "enviado": False,
        "comando": comando,
        "detalhe": detalhe_simulador,
    }


@router.post("/largada")
async def enviar_largada(request: Request):
    """Envia o comando 'k' pela serial do gateway para iniciar a prova no robô."""
    return await _despachar_comando_serial(
        request,
        "k",
        "Simulador em execução não requer comando serial.",
    )


@router.post("/geometria")
async def enviar_geometria(
    request: Request,
    pedido: PedidoGeometria | None = None,
):
    """Envia 'g' (alternar) ou seleção direta ('j'/'l'/'n') para trocar o labirinto."""
    alvo = pedido.geometria if pedido is not None else "g"
    comando = COMANDOS_GEOMETRIA[alvo]
    resp = await _despachar_comando_serial(
        request,
        comando,
        "Simulador em execução não troca geometria via gateway serial.",
    )
    if isinstance(resp, dict):
        resp["geometria"] = alvo
    return resp


@router.post("/enviar")
async def enviar_comando_generico(request: Request, pedido: PedidoComando):
    """Encaminha comandos ASCII do controle remoto (k, s, g, r, d, 4..9, etc.) ao gateway."""
    return await _despachar_comando_serial(
        request,
        pedido.comando,
        "Simulador em execução não aceita comandos via gateway serial.",
    )
