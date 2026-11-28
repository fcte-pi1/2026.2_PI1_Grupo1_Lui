const baseApi = (env = import.meta.env, local = globalThis.location) => {
    if (env?.VITE_API_URL) return env.VITE_API_URL.replace(/\/$/, '') + '/api/corridas';
    if (env?.VITE_TELEMETRIA_WS_URL) {
        const ws = new URL(env.VITE_TELEMETRIA_WS_URL);
        ws.protocol = ws.protocol === 'wss:' ? 'https:' : 'http:';
        return `${ws.origin}/api/corridas`;
    }
    const protocolo = local?.protocol === 'https:' ? 'https:' : 'http:';
    return `${protocolo}//${local?.hostname || 'localhost'}:8000/api/corridas`;
};

async function requisitar(url) {
    const resposta = await fetch(url);
    if (!resposta.ok) throw new Error(`Falha ao consultar corridas (${resposta.status})`);
    return resposta.json();
}

export function construirUrlCorridas(urlBase = baseApi(), filtros = {}) {
    const [baseUrl, queryExistente] = urlBase.split('?');
    const params = new URLSearchParams(queryExistente || '');

    if (filtros.geometria && filtros.geometria !== 'todas' && filtros.geometria !== 'todos') {
        params.set('geometria', filtros.geometria);
    }
    if (filtros.data) {
        params.set('data', filtros.data);
    }
    if (filtros.dataInicio || filtros.data_inicio) {
        params.set('data_inicio', filtros.dataInicio || filtros.data_inicio);
    }
    if (filtros.dataFim || filtros.data_fim) {
        params.set('data_fim', filtros.dataFim || filtros.data_fim);
    }

    const query = params.toString();
    return query ? `${baseUrl}?${query}` : baseUrl;
}

export async function listarCorridas(urlOuFiltros = baseApi(), talvezFiltros) {
    let urlBase;
    let filtros = {};

    if (typeof urlOuFiltros === 'string') {
        urlBase = urlOuFiltros;
        filtros = talvezFiltros || {};
    } else if (urlOuFiltros && typeof urlOuFiltros === 'object') {
        urlBase = baseApi();
        filtros = urlOuFiltros;
    } else {
        urlBase = baseApi();
    }

    const urlComFiltros = construirUrlCorridas(urlBase, filtros);
    const corridas = await requisitar(urlComFiltros);

    return corridas.map((corrida) => ({
        ...corrida,
        data: corrida.iniciada_em,
    }));
}

export async function obterCorrida(corridaId, urlBase = baseApi()) {
    const urlDetalhe = urlBase.split('?')[0];
    const dados = await requisitar(`${urlDetalhe}/${corridaId}`);
    return {
        ...dados,
        data: dados.iniciada_em,
    };
}

async function postarComando(rota, opcoes = {}, urlBase = baseApi()) {
    const url = urlBase.split('?')[0].replace(/\/corridas$/, rota);
    const resposta = await fetch(url, { method: 'POST', ...opcoes });
    const dados = await resposta.json().catch(() => ({}));
    if (!resposta.ok) {
        throw new Error(dados.detail || `Falha ao enviar comando (${resposta.status})`);
    }
    return dados;
}

export function enviarLargadaRobo(urlBase = baseApi()) {
    return postarComando('/comandos/largada', {}, urlBase);
}

export function enviarGeometriaRobo(geometria = 'g', urlBase = baseApi()) {
    return postarComando(
        '/comandos/geometria',
        {
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ geometria }),
        },
        urlBase,
    );
}

export { baseApi as urlApiCorridas };
