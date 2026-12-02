from fastapi.testclient import TestClient

from app.main import criar_app
from app.simulador.pistas import pista_de_referencia
from app.ingestao.fonte_simulador import FonteSimulador


class FonteComandoFalsa:
    def __init__(self, erro: Exception | None = None):
        self.comandos = []
        self.erro = erro

    async def mensagens(self):
        if False:
            yield None

    async def enviar_comando(self, comando: str) -> None:
        if self.erro is not None:
            raise self.erro
        self.comandos.append(comando)


def test_largada_envia_k_quando_fonte_suporta_comando(tmp_path):
    fonte = FonteComandoFalsa()
    app = criar_app(fonte=fonte, database_url=f"sqlite:///{tmp_path / 'cmd.db'}")
    with TestClient(app) as cliente:
        resp = cliente.post("/api/comandos/largada")

    assert resp.status_code == 200
    assert resp.json() == {"enviado": True, "comando": "k"}
    assert fonte.comandos == ["k"]


def test_geometria_envia_g_ou_selecao_direta(tmp_path):
    fonte = FonteComandoFalsa()
    app = criar_app(fonte=fonte, database_url=f"sqlite:///{tmp_path / 'geo.db'}")
    with TestClient(app) as cliente:
        r_default = cliente.post("/api/comandos/geometria")
        r_8x4 = cliente.post("/api/comandos/geometria", json={"geometria": "8x4"})
        r_12x4 = cliente.post("/api/comandos/geometria", json={"geometria": "12x4"})
        r_4x4 = cliente.post("/api/comandos/geometria", json={"geometria": "4x4"})
        r_inv = cliente.post("/api/comandos/geometria", json={"geometria": "16x16"})

    assert r_default.status_code == 200
    assert r_default.json() == {"enviado": True, "comando": "g", "geometria": "g"}
    assert r_8x4.json() == {"enviado": True, "comando": "l", "geometria": "8x4"}
    assert r_12x4.json() == {"enviado": True, "comando": "n", "geometria": "12x4"}
    assert r_4x4.json() == {"enviado": True, "comando": "j", "geometria": "4x4"}
    assert r_inv.status_code == 422
    assert fonte.comandos == ["g", "l", "n", "j"]


def test_largada_retorna_503_sem_fonte_ou_com_gateway_desconectado(tmp_path):
    app_sem = criar_app(fonte=None, database_url=f"sqlite:///{tmp_path / 'sem.db'}")
    with TestClient(app_sem) as cliente:
        assert cliente.post("/api/comandos/largada").status_code == 503
        assert cliente.post("/api/comandos/geometria").status_code == 503

    app_err = criar_app(
        fonte=FonteComandoFalsa(erro=RuntimeError("Gateway serial não conectado.")),
        database_url=f"sqlite:///{tmp_path / 'err.db'}",
    )
    with TestClient(app_err) as cliente:
        resp = cliente.post("/api/comandos/largada")
        resp_geo = cliente.post("/api/comandos/geometria", json={"geometria": "g"})
    assert resp.status_code == 503
    assert resp_geo.status_code == 503
    assert "não conectado" in resp.json()["detail"]


def test_largada_e_geometria_em_simulador_retornam_200_sem_falha(tmp_path):
    sim = FonteSimulador(pista_de_referencia("4x4"))
    app = criar_app(fonte=sim, database_url=f"sqlite:///{tmp_path / 'sim.db'}")
    with TestClient(app) as cliente:
        resp = cliente.post("/api/comandos/largada")
        resp_geo = cliente.post("/api/comandos/geometria", json={"geometria": "8x4"})

    assert resp.status_code == 200
    assert resp.json()["enviado"] is False
    assert resp_geo.status_code == 200
    assert resp_geo.json()["enviado"] is False
    assert resp_geo.json()["comando"] == "l"


def test_enviar_comando_generico_repassa_caracteres_e_valida_entrada(tmp_path):
    fonte = FonteComandoFalsa()
    app = criar_app(fonte=fonte, database_url=f"sqlite:///{tmp_path / 'gen.db'}")
    with TestClient(app) as cliente:
        r_ok = cliente.post("/api/comandos/enviar", json={"comando": "r"})
        r_espaco = cliente.post("/api/comandos/enviar", json={"comando": " "})
        r_seq = cliente.post("/api/comandos/enviar", json={"comando": "45"})
        r_vazio = cliente.post("/api/comandos/enviar", json={"comando": ""})
        r_ctrl = cliente.post("/api/comandos/enviar", json={"comando": "\n"})

    assert r_ok.status_code == 200
    assert r_ok.json() == {"enviado": True, "comando": "r"}
    assert r_espaco.status_code == 200
    assert r_espaco.json() == {"enviado": True, "comando": " "}
    assert r_seq.status_code == 200
    assert r_vazio.status_code == 422
    assert r_ctrl.status_code == 422
    assert fonte.comandos == ["r", " ", "4", "5"]
