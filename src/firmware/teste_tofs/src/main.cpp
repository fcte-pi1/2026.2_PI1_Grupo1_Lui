/*
 * Firmware de Teste Individual e Conjunto - Sensores ToF VL53L0X (ESP32)
 * Com modos de alivio de corrente (1 por vez / 2 por vez),
 * filtro digital (Mediana de 3 + EMA) e recuperacao automatica via XSHUT.
 *
 * NOTA TEMPORARIA DE BANCADA:
 *   FRONTAL_HABILITADO = false -> mantem GPIO 16 (XSHUT frontal) desligado (INPUT / Hi-Z)
 *   e opera apenas com ESQ (GPIO 4, 0x30) e DIR (GPIO 17, 0x32) para calibracao.
 *   Quando ressoldar o sensor frontal, altere FRONTAL_HABILITADO para true.
 *
 * Comandos no Monitor Serial (115200 baud):
 *   a -> Modo 1 POR VEZ (Single-Shot sequencial - menor pico de corrente, padrao)
 *   b -> Modo 2 POR VEZ (ou ESQ+DIR simultaneo enquanto frontal estiver desligado)
 *   c -> Modo 3 POR VEZ (todos os habilitados em continuo simultaneo)
 *   p -> No modo 2 por vez: alterna par (AUTO / ESQ+FRO / ESQ+DIR / FRO+DIR)
 *   0 -> Volta para leitura conjunta no modo de disparo atual (a/b/c)
 *   1 -> Testar somente Sensor 1 (ESQ     - 0x30) com barra visual
 *   2 -> Testar somente Sensor 2 (FRONTAL - 0x31)
 *   3 -> Testar somente Sensor 3 (DIR     - 0x32) com barra visual
 *   f -> Ligar/desligar filtro digital (Mediana 3 + EMA)
 *   k -> Ligar/desligar calibracao linear (escala + offset de CalibracaoRobo.h)
 *   m -> Alternar alcance (Padrao menor pico ~1,2 m / Longo Alcance ~2 m)
 *   i -> Alternar clock I2C (100 kHz / 50 kHz)
 *   r -> Reinicializar sensores habilitados (XSHUT + enderecos)
 *   s -> Executar Scanner I2C no barramento
 *   h -> Exibir menu de ajuda
 */

#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>
#include "CalibracaoRobo.h"
#include "PinosRobo.h"

// ===================== CONFIGURACAO TEMPORARIA DOS SENSORES =====================
// Troque para true quando o sensor frontal (GND) for ressoldado.
constexpr bool FRONTAL_HABILITADO = false;

constexpr uint8_t TOF_ENDERECO_PADRAO = 0x29;
constexpr uint32_t I2C_FREQ_PADRAO_HZ = 100000;
constexpr uint32_t I2C_FREQ_LENTO_HZ = 50000;
constexpr uint16_t I2C_TIMEOUT_MS = 50;
constexpr uint16_t TOF_TIMEOUT_MS = 350;
constexpr uint16_t DISTANCIA_MAX_VALIDA_MM = 2200;

constexpr uint32_t INTERVALO_1_POR_VEZ_MS = 90;
constexpr uint32_t INTERVALO_2_POR_VEZ_MS = 140;
constexpr uint32_t INTERVALO_3_POR_VEZ_MS = 150;
constexpr uint32_t INTERVALO_INDIVIDUAL_MS = 100;
constexpr uint32_t PERIODO_CONTINUO_MS = 60;
constexpr uint8_t LIMITE_FALHAS_RECOVER = 3;
constexpr float EMA_ALPHA = 0.35f;

// ===================== FILTRO DIGITAL (MEDIANA 3 + EMA) =====================
struct FiltroDigitalToF {
  uint16_t janela[3] = {0, 0, 0};
  uint8_t idx = 0;
  uint8_t qtd = 0;
  uint8_t invalidasSeguidas = 0;
  float ema = 0.0f;
  bool emaIniciada = false;

  void resetar() {
    janela[0] = janela[1] = janela[2] = 0;
    idx = 0;
    qtd = 0;
    invalidasSeguidas = 0;
    ema = 0.0f;
    emaIniciada = false;
  }

  uint16_t atualizar(uint16_t amostraMm) {
    if (amostraMm == 0 || amostraMm >= 8190 || amostraMm > DISTANCIA_MAX_VALIDA_MM) {
      if (++invalidasSeguidas >= 3) {
        resetar();
      }
      return amostraMm;
    }

    invalidasSeguidas = 0;
    janela[idx] = amostraMm;
    idx = static_cast<uint8_t>((idx + 1) % 3);
    if (qtd < 3) qtd++;

    uint16_t mediana = amostraMm;
    if (qtd == 2) {
      mediana = static_cast<uint16_t>((uint32_t(janela[0]) + janela[1] + 1) / 2);
    } else if (qtd == 3) {
      const uint16_t a = janela[0];
      const uint16_t b = janela[1];
      const uint16_t c = janela[2];
      const uint16_t menor = (a < b) ? a : b;
      const uint16_t maior = (a < b) ? b : a;
      const uint16_t meio = (c < maior) ? c : maior;
      mediana = (menor > meio) ? menor : meio;
    }

    if (!emaIniciada) {
      ema = static_cast<float>(mediana);
      emaIniciada = true;
    } else {
      ema = (EMA_ALPHA * static_cast<float>(mediana)) + ((1.0f - EMA_ALPHA) * ema);
    }
    return static_cast<uint16_t>(ema + 0.5f);
  }
};

// ===================== ESTRUTURA E MODOS =====================
enum ModoDisparo : uint8_t {
  DISPARO_1_POR_VEZ = 1,
  DISPARO_2_POR_VEZ = 2,
  DISPARO_3_POR_VEZ = 3,
};

constexpr uint8_t PARES[3][2] = {
  {0, 1},  // ESQ + FRONTAL
  {0, 2},  // ESQ + DIR
  {1, 2},  // FRONTAL + DIR
};

struct SensorToF {
  const char* nome;
  uint8_t pinoXshut;
  uint8_t enderecoAlvo;
  bool habilitado;
  float escalaCal;
  int16_t offsetCalMm;
  VL53L0X dev;
  bool ok;
  bool emContinuo;
  uint16_t ultimoBrutoMm;
  uint16_t ultimoFiltradoMm;
  bool temLeitura;
  bool ultimoTimeout;
  uint8_t falhasSeguidas;
  FiltroDigitalToF filtro;
};

SensorToF sensores[3] = {
  { "ESQ    ", PINO_TOF_XSHUT_ESQ,     TOF_ENDERECO_ESQ,     true,               CAL_TOF_ESCALA_ESQ,     CAL_TOF_OFFSET_ESQ_MM,     VL53L0X(), false, false, 0, 0, false, false, 0, {} },
  { "FRONTAL", PINO_TOF_XSHUT_FRONTAL, TOF_ENDERECO_FRONTAL, FRONTAL_HABILITADO, CAL_TOF_ESCALA_FRONTAL, CAL_TOF_OFFSET_FRONTAL_MM, VL53L0X(), false, false, 0, 0, false, false, 0, {} },
  { "DIR    ", PINO_TOF_XSHUT_DIR,     TOF_ENDERECO_DIR,     true,               CAL_TOF_ESCALA_DIR,     CAL_TOF_OFFSET_DIR_MM,     VL53L0X(), false, false, 0, 0, false, false, 0, {} },
};

// 0 = conjunto (usa modoDisparo), 1 = ESQ, 2 = FRONTAL, 3 = DIR
uint8_t modoVisualizacao = 0;
ModoDisparo modoDisparo = DISPARO_1_POR_VEZ;
uint8_t selecaoPar = FRONTAL_HABILITADO ? 0 : 2;  // 0=AUTO, 1=ESQ+FRO, 2=ESQ+DIR, 3=FRO+DIR
uint8_t indiceParAuto = 0;
uint8_t proximoSensorSeq = 0;

bool filtroAtivo = true;
bool calibracaoAtiva = true;
bool modoLongoAlcance = false;
uint32_t i2cFreqHz = I2C_FREQ_PADRAO_HZ;
uint32_t ultimaLeituraMs = 0;

uint16_t aplicarCalibracaoSensor(const SensorToF& s, uint16_t brutoMm) {
  if (!calibracaoAtiva || brutoMm == 0 || brutoMm >= 8190 || brutoMm > DISTANCIA_MAX_VALIDA_MM) {
    return brutoMm;
  }
  const float corrigida = (s.escalaCal * static_cast<float>(brutoMm)) - static_cast<float>(s.offsetCalMm);
  if (corrigida < 1.0f) return 1;
  if (corrigida > 65535.0f) return 65535;
  return static_cast<uint16_t>(corrigida + 0.5f);
}

// ===================== FUNCOES AUXILIARES I2C =====================
void recuperarBarramentoI2C() {
  pinMode(PINO_I2C_SDA, INPUT_PULLUP);
  pinMode(PINO_I2C_SCL, OUTPUT);
  digitalWrite(PINO_I2C_SCL, HIGH);
  delayMicroseconds(10);
  for (uint8_t i = 0; i < 9 && digitalRead(PINO_I2C_SDA) == LOW; ++i) {
    digitalWrite(PINO_I2C_SCL, LOW);
    delayMicroseconds(10);
    digitalWrite(PINO_I2C_SCL, HIGH);
    delayMicroseconds(10);
  }
  pinMode(PINO_I2C_SCL, INPUT_PULLUP);
}

bool i2cDispositivoPresente(uint8_t endereco) {
  Wire.beginTransmission(endereco);
  return (Wire.endTransmission() == 0);
}

void escanearBarramentoI2C() {
  Serial.println(F("\n--- Scanner I2C ---"));
  uint8_t encontrados = 0;

  for (uint8_t addr = 0x08; addr <= 0x77; ++addr) {
    if (i2cDispositivoPresente(addr)) {
      Serial.printf("  Dispositivo encontrado em 0x%02X", addr);
      if (addr == TOF_ENDERECO_ESQ) {
        Serial.print(F("  (ToF ESQ)"));
      } else if (addr == TOF_ENDERECO_FRONTAL) {
        Serial.print(F("  (ToF FRONTAL)"));
      } else if (addr == TOF_ENDERECO_DIR) {
        Serial.print(F("  (ToF DIR)"));
      } else if (addr == TOF_ENDERECO_PADRAO) {
        Serial.print(F("  (VL53L0X endereco padrao - nao reenderecado!)"));
      }
      Serial.println();
      encontrados++;
    }
  }

  if (encontrados == 0) {
    Serial.println(F("  Nenhum dispositivo I2C encontrado! Verifique SDA, SCL, VCC e GND."));
  } else {
    Serial.printf("  Total: %u dispositivo(s).\n", encontrados);
  }
  Serial.println(F("-------------------\n"));
}

// ===================== CONFIGURACAO DE ALCANCE E DISPARO =====================
void aplicarModoAlcance(SensorToF& s, bool longoAlcance) {
  if (longoAlcance) {
    s.dev.setSignalRateLimit(0.1f);
    s.dev.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 18);
    s.dev.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 14);
    s.dev.setMeasurementTimingBudget(50000);
  } else {
    s.dev.setSignalRateLimit(0.25f);
    s.dev.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 14);
    s.dev.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 10);
    s.dev.setMeasurementTimingBudget(33000);
  }
}

void pararTodosContinuos() {
  for (uint8_t i = 0; i < 3; ++i) {
    if (sensores[i].ok && sensores[i].emContinuo) {
      sensores[i].dev.stopContinuous();
      sensores[i].emContinuo = false;
    }
  }
}

void configurarMascaraContinuo(uint8_t mascara) {
  for (uint8_t i = 0; i < 3; ++i) {
    if (!sensores[i].habilitado || !sensores[i].ok) {
      sensores[i].emContinuo = false;
      continue;
    }
    const bool ligar = (mascara & (1u << i)) != 0;
    if (ligar && !sensores[i].emContinuo) {
      sensores[i].dev.startContinuous(PERIODO_CONTINUO_MS);
      sensores[i].emContinuo = true;
    } else if (!ligar && sensores[i].emContinuo) {
      sensores[i].dev.stopContinuous();
      sensores[i].emContinuo = false;
    }
  }
}

uint8_t indiceParAtual() {
  if (!FRONTAL_HABILITADO) return 1;  // apenas ESQ + DIR enquanto frontal estiver desligado
  return (selecaoPar == 0) ? indiceParAuto : static_cast<uint8_t>(selecaoPar - 1);
}

const char* nomeSelecaoPar() {
  if (!FRONTAL_HABILITADO) return "ESQ + DIR (FRONTAL desabilitado)";
  switch (selecaoPar) {
    case 0: return "AUTO (alternando pares)";
    case 1: return "ESQ + FRONTAL";
    case 2: return "ESQ + DIR";
    case 3: return "FRONTAL + DIR";
    default: return "AUTO";
  }
}

const char* nomeModoDisparo() {
  switch (modoDisparo) {
    case DISPARO_1_POR_VEZ: return "1 POR VEZ (Single-Shot sequencial)";
    case DISPARO_2_POR_VEZ: return "2 POR VEZ (pares)";
    case DISPARO_3_POR_VEZ: return "3 POR VEZ (habilitados simultaneos)";
    default: return "?";
  }
}

void sincronizarModoContinuo() {
  if (modoVisualizacao != 0 || modoDisparo == DISPARO_1_POR_VEZ) {
    pararTodosContinuos();
    return;
  }
  if (modoDisparo == DISPARO_3_POR_VEZ) {
    configurarMascaraContinuo(0x07);
    return;
  }
  const uint8_t par = indiceParAtual();
  const uint8_t mask = static_cast<uint8_t>((1u << PARES[par][0]) | (1u << PARES[par][1]));
  configurarMascaraContinuo(mask);
}

void imprimirMenuAjuda() {
  Serial.println(F("\n================ COMANDOS SERIAL ================"));
  Serial.printf("  Ativos : ESQ(0x30)=ON | FRONTAL(GPIO16)=%s | DIR(0x32)=ON\n",
                FRONTAL_HABILITADO ? "ON" : "DESLIGADO (Hi-Z)");
  Serial.printf("  Disparo: %s\n", nomeModoDisparo());
  Serial.printf("  Filtro : %s | Calibracao: %s | Alcance: %s | I2C: %lu kHz\n",
                filtroAtivo ? "ON (Mediana3+EMA)" : "OFF (bruto)",
                calibracaoAtiva ? "ON (linear)" : "OFF (bruto)",
                modoLongoAlcance ? "Longo (~2 m)" : "Padrao (~1,2 m, menor pico)",
                static_cast<unsigned long>(i2cFreqHz / 1000));
  Serial.println(F("-------------------------------------------------"));
  Serial.println(F("  a -> 1 POR VEZ (Single-Shot alternado - alivio maximo)"));
  Serial.println(F("  b -> 2 POR VEZ (ESQ + DIR simultaneo)"));
  Serial.println(F("  c -> Todos os habilitados em continuo simultaneo"));
  Serial.println(F("  p -> Alternar par do modo 2 por vez"));
  Serial.println(F("  0 -> Voltar para leitura conjunta"));
  Serial.println(F("  1 -> Testar somente ESQ (0x30) com barra visual"));
  Serial.println(F("  2 -> Testar somente FRONTAL (0x31)"));
  Serial.println(F("  3 -> Testar somente DIR (0x32) com barra visual"));
  Serial.println(F("  f -> Ligar/desligar filtro digital (Mediana3 + EMA)"));
  Serial.println(F("  k -> Ligar/desligar calibracao linear"));
  Serial.println(F("  m -> Alternar alcance (Padrao / Longo Alcance)"));
  Serial.println(F("  i -> Alternar clock I2C (100 kHz / 50 kHz)"));
  Serial.println(F("  r -> Reinicializar sensores (XSHUT)"));
  Serial.println(F("  s -> Rodar Scanner I2C"));
  Serial.println(F("  h -> Mostrar este menu"));
  Serial.println(F("=================================================\n"));
}

// ===================== INICIALIZACAO E AUTO-RECUPERACAO =====================
void inicializarTodosSensores() {
  uint8_t totalHabilitados = 0;
  for (uint8_t i = 0; i < 3; ++i) {
    sensores[i].ok = false;
    sensores[i].emContinuo = false;
    sensores[i].temLeitura = false;
    sensores[i].ultimoTimeout = false;
    sensores[i].falhasSeguidas = 0;
    sensores[i].filtro.resetar();

    if (!sensores[i].habilitado) {
      // Desliga completamente o pino XSHUT do sensor removido (alta impedancia)
      pinMode(sensores[i].pinoXshut, INPUT);
      continue;
    }

    totalHabilitados++;
    pinMode(sensores[i].pinoXshut, OUTPUT);
    digitalWrite(sensores[i].pinoXshut, LOW);
  }
  delay(25);

  Serial.println(F("\n================================================="));
  Serial.println(F(" Iniciando diagnostico e enderecamento dos ToF"));
  Serial.printf(" Habilitados: %u/3 | FRONTAL(GPIO16): %s\n",
                totalHabilitados, FRONTAL_HABILITADO ? "ON" : "DESLIGADO (Hi-Z)");
  Serial.printf(" Disparo: %s | Alcance: %s | I2C: %lu kHz\n",
                nomeModoDisparo(),
                modoLongoAlcance ? "LONGO (~2 m)" : "PADRAO (~1,2 m)",
                static_cast<unsigned long>(i2cFreqHz / 1000));
  Serial.println(F("================================================="));

  Wire.end();
  recuperarBarramentoI2C();
  Wire.begin(PINO_I2C_SDA, PINO_I2C_SCL, i2cFreqHz);
  Wire.setTimeOut(I2C_TIMEOUT_MS);
  delay(10);

  Serial.printf("[DIAG] Niveis I2C apos begin: SDA(21)=%d SCL(22)=%d\n",
                digitalRead(PINO_I2C_SDA), digitalRead(PINO_I2C_SCL));

  if (i2cDispositivoPresente(TOF_ENDERECO_PADRAO)) {
    Serial.println(F("[AVISO] Um dispositivo JA responde em 0x29 com XSHUTs desligados!"));
  } else {
    Serial.println(F("[DIAG] Barramento limpo em 0x29 antes de ligar ESQ/DIR."));
  }

  uint8_t qtdOk = 0;
  for (uint8_t i = 0; i < 3; ++i) {
    SensorToF& s = sensores[i];
    if (!s.habilitado) {
      Serial.printf("\n[Sensor %u - %s] DESLIGADO (GPIO %u em INPUT/Hi-Z)\n",
                    i + 1, s.nome, s.pinoXshut);
      continue;
    }

    Serial.printf("\n[Sensor %u - %s] XSHUT=GPIO %u -> Alvo=0x%02X\n",
                  i + 1, s.nome, s.pinoXshut, s.enderecoAlvo);

    digitalWrite(s.pinoXshut, HIGH);
    delay(30);

    if (!i2cDispositivoPresente(TOF_ENDERECO_PADRAO)) {
      Serial.println(F("  [ERRO] Nao respondeu em 0x29 apos ligar XSHUT."));
      digitalWrite(s.pinoXshut, LOW);
      continue;
    }

    s.dev = VL53L0X();
    s.dev.setBus(&Wire);
    s.dev.setTimeout(1000);

    const uint8_t modelId = s.dev.readReg(VL53L0X::IDENTIFICATION_MODEL_ID);
    const uint8_t revId = s.dev.readReg(VL53L0X::IDENTIFICATION_REVISION_ID);
    Serial.printf("  Model=0x%02X Rev=0x%02X (i2c_status=%u)\n", modelId, revId, s.dev.last_status);

    // Testa mudar endereco ANTES de init() para isolar se o sensor esta colidindo com outro em 0x29
    s.dev.setAddress(s.enderecoAlvo);
    delay(10);
    const bool respAlvo = i2cDispositivoPresente(s.enderecoAlvo);
    const bool resp29 = i2cDispositivoPresente(TOF_ENDERECO_PADRAO);
    Serial.printf("  Pos setAddress(0x%02X): alvo=%s | 0x29=%s\n",
                  s.enderecoAlvo, respAlvo ? "SIM" : "nao", resp29 ? "SIM!" : "nao");

    const uint32_t tIni = millis();
    const bool okInit = s.dev.init(true);
    const uint32_t dtInit = millis() - tIni;
    if (!okInit) {
      Serial.printf("  [ERRO] Falha em init(true) em %lu ms (last_status=%u). Isolando XSHUT.\n",
                    (unsigned long)dtInit, s.dev.last_status);
      digitalWrite(s.pinoXshut, LOW);
      delay(30);
      continue;
    }

    aplicarModoAlcance(s, modoLongoAlcance);

    const uint16_t leituraTeste = s.dev.readRangeSingleMillimeters();
    if (s.dev.timeoutOccurred()) {
      Serial.println(F("  [ERRO] Enderecado, mas deu TIMEOUT na leitura inicial."));
      digitalWrite(s.pinoXshut, LOW);
      continue;
    }

    s.ok = true;
    s.ultimoBrutoMm = leituraTeste;
    const uint16_t calInicial = aplicarCalibracaoSensor(s, leituraTeste);
    s.ultimoFiltradoMm = s.filtro.atualizar(calInicial);
    s.temLeitura = true;
    qtdOk++;
    if (leituraTeste >= 8190 || leituraTeste > DISTANCIA_MAX_VALIDA_MM) {
      Serial.printf("  [OK] Inicializado em 0x%02X | Leitura inicial: FORA DE ALCANCE (%u mm)\n",
                    s.enderecoAlvo, leituraTeste);
    } else {
      Serial.printf("  [OK] Inicializado em 0x%02X | Cal=%u mm (bruto=%u mm)\n",
                    s.enderecoAlvo, calInicial, leituraTeste);
    }
  }

  Serial.printf("\nResumo: %u de %u sensores habilitados prontos.\n", qtdOk, totalHabilitados);
  escanearBarramentoI2C();
  sincronizarModoContinuo();
}

bool recuperarSensorPorXshut(uint8_t idx) {
  SensorToF& s = sensores[idx];
  if (!s.habilitado) return false;

  Serial.printf("\n[WATCHDOG] Tentando recuperar Sensor %u (%s) via XSHUT (GPIO %u)...\n",
                idx + 1, s.nome, s.pinoXshut);

  pararTodosContinuos();
  s.ok = false;
  s.emContinuo = false;
  s.falhasSeguidas = 0;
  s.filtro.resetar();

  digitalWrite(s.pinoXshut, LOW);
  delay(25);
  digitalWrite(s.pinoXshut, HIGH);
  delay(20);

  if (!i2cDispositivoPresente(TOF_ENDERECO_PADRAO)) {
    Serial.println(F("[WATCHDOG] Sensor nao respondeu em 0x29. Tentando reinicio geral..."));
    inicializarTodosSensores();
    return sensores[idx].ok;
  }

  s.dev = VL53L0X();
  s.dev.setBus(&Wire);
  s.dev.setTimeout(1000);
  s.dev.setAddress(s.enderecoAlvo);
  delay(10);
  if (!i2cDispositivoPresente(s.enderecoAlvo)) {
    digitalWrite(s.pinoXshut, LOW);
    Serial.println(F("[WATCHDOG] Falha ao reenderecar durante recuperacao."));
    sincronizarModoContinuo();
    return false;
  }
  if (!s.dev.init(true)) {
    digitalWrite(s.pinoXshut, LOW);
    Serial.println(F("[WATCHDOG] Falha em init() durante recuperacao."));
    sincronizarModoContinuo();
    return false;
  }

  aplicarModoAlcance(s, modoLongoAlcance);
  s.ok = true;
  Serial.printf("[WATCHDOG] Sensor %u (%s) recuperado em 0x%02X!\n", idx + 1, s.nome, s.enderecoAlvo);
  sincronizarModoContinuo();
  return true;
}

// ===================== LEITURA E EXIBICAO =====================
void lerUmSensor(uint8_t idx, bool usarContinuo) {
  SensorToF& s = sensores[idx];
  if (!s.habilitado || !s.ok) return;

  const uint16_t mm = usarContinuo ? s.dev.readRangeContinuousMillimeters()
                                   : s.dev.readRangeSingleMillimeters();
  if (s.dev.timeoutOccurred()) {
    s.ultimoTimeout = true;
    s.falhasSeguidas++;
    if (s.falhasSeguidas >= LIMITE_FALHAS_RECOVER) {
      recuperarSensorPorXshut(idx);
    }
    return;
  }

  s.ultimoTimeout = false;
  s.falhasSeguidas = 0;
  s.ultimoBrutoMm = mm;
  s.ultimoFiltradoMm = s.filtro.atualizar(aplicarCalibracaoSensor(s, mm));
  s.temLeitura = true;
}

void imprimirCelulaSensor(uint8_t idx, bool atualizadoAgora) {
  const SensorToF& s = sensores[idx];
  const char marcador = atualizadoAgora ? '*' : ' ';
  Serial.printf("[%c%s 0x%02X]: ", marcador, s.nome, s.enderecoAlvo);

  if (!s.habilitado) {
    Serial.print(F("  DESLIGADO  "));
    return;
  }
  if (!s.ok) {
    Serial.print(F("   OFFLINE   "));
    return;
  }
  if (!s.temLeitura) {
    Serial.print(F("  AGUARDANDO "));
    return;
  }
  if (s.ultimoTimeout) {
    Serial.print(F("   TIMEOUT   "));
    return;
  }

  const uint16_t calBruto = aplicarCalibracaoSensor(s, s.ultimoBrutoMm);
  const uint16_t valor = filtroAtivo ? s.ultimoFiltradoMm : calBruto;
  if (valor >= 8190 || valor > DISTANCIA_MAX_VALIDA_MM) {
    Serial.print(F("    FORA     "));
  } else {
    Serial.printf("%4u mm      ", valor);
  }
}

void imprimirLinhaConjunta(uint8_t mascaraAtualizados, const char* tag) {
  Serial.printf("{%s|%s|%s} ", tag, filtroAtivo ? "FILT" : "DIRT", calibracaoAtiva ? "CAL" : "RAW");
  bool primeiro = true;
  for (uint8_t i = 0; i < 3; ++i) {
    if (!sensores[i].habilitado) continue;
    if (!primeiro) Serial.print(F(" | "));
    imprimirCelulaSensor(i, (mascaraAtualizados & (1u << i)) != 0);
    primeiro = false;
  }
  Serial.println();
}

void imprimirBarraDistancia(uint16_t mm) {
  constexpr uint8_t LARGURA = 25;
  constexpr uint16_t ESCALA_MAX_MM = 2000;

  const uint16_t limitado = (mm > ESCALA_MAX_MM) ? ESCALA_MAX_MM : mm;
  const uint8_t preenchidos = static_cast<uint8_t>((uint32_t(limitado) * LARGURA) / ESCALA_MAX_MM);

  Serial.print('[');
  for (uint8_t i = 0; i < LARGURA; ++i) {
    Serial.print(i < preenchidos ? '#' : '.');
  }
  Serial.print(']');
}

uint8_t proximoIndiceHabilitado() {
  for (uint8_t tent = 0; tent < 3; ++tent) {
    const uint8_t idx = proximoSensorSeq;
    proximoSensorSeq = static_cast<uint8_t>((proximoSensorSeq + 1) % 3);
    if (sensores[idx].habilitado) return idx;
  }
  return 0;
}

void executarCicloConjunto() {
  if (modoDisparo == DISPARO_1_POR_VEZ) {
    const uint8_t idx = proximoIndiceHabilitado();
    if (sensores[idx].ok) {
      lerUmSensor(idx, false);
    }
    imprimirLinhaConjunta(static_cast<uint8_t>(1u << idx), "1x");
    return;
  }

  if (modoDisparo == DISPARO_2_POR_VEZ) {
    const uint8_t par = indiceParAtual();
    const uint8_t s0 = PARES[par][0];
    const uint8_t s1 = PARES[par][1];
    const uint8_t mask = static_cast<uint8_t>((1u << s0) | (1u << s1));

    configurarMascaraContinuo(mask);
    if (sensores[s0].ok) lerUmSensor(s0, true);
    if (sensores[s1].ok) lerUmSensor(s1, true);
    imprimirLinhaConjunta(mask, "2x");

    if (FRONTAL_HABILITADO && selecaoPar == 0) {
      indiceParAuto = static_cast<uint8_t>((indiceParAuto + 1) % 3);
    }
    return;
  }

  configurarMascaraContinuo(0x07);
  for (uint8_t i = 0; i < 3; ++i) {
    if (sensores[i].habilitado && sensores[i].ok) lerUmSensor(i, true);
  }
  imprimirLinhaConjunta(0x07, FRONTAL_HABILITADO ? "3x" : "2x");
}

void lerSensorIndividual(uint8_t indice) {
  SensorToF& s = sensores[indice];
  Serial.printf("[Sensor %u - %s | 0x%02X | XSHUT GPIO %2u] ",
                indice + 1, s.nome, s.enderecoAlvo, s.pinoXshut);

  if (!s.habilitado) {
    Serial.println(F("DESLIGADO (FRONTAL_HABILITADO=false; GPIO em INPUT/Hi-Z)"));
    return;
  }
  if (!s.ok) {
    Serial.println(F("OFFLINE (envie 'r' para tentar reinicializar)"));
    return;
  }

  lerUmSensor(indice, false);
  if (s.ultimoTimeout) {
    Serial.println(F("TIMEOUT na leitura I2C!"));
    return;
  }

  const uint16_t calBruto = aplicarCalibracaoSensor(s, s.ultimoBrutoMm);
  const uint16_t valor = filtroAtivo ? s.ultimoFiltradoMm : calBruto;
  if (valor >= 8190 || valor > DISTANCIA_MAX_VALIDA_MM) {
    Serial.printf("FORA DE ALCANCE (raw=%u)   ", s.ultimoBrutoMm);
    imprimirBarraDistancia(2000);
    Serial.println();
  } else {
    if (filtroAtivo || calibracaoAtiva) {
      Serial.printf("cal=%4u mm (bruto=%4u mm) ", valor, s.ultimoBrutoMm);
    } else {
      Serial.printf("%4u mm (%5.1f cm)  ", s.ultimoBrutoMm, s.ultimoBrutoMm / 10.0f);
    }
    imprimirBarraDistancia(valor);
    Serial.println();
  }
}

// ===================== COMANDOS SERIAL =====================
void processarComandosSerial() {
  while (Serial.available() > 0) {
    const char cmd = static_cast<char>(Serial.read());
    if (cmd == '\n' || cmd == '\r' || cmd == ' ') {
      continue;
    }

    switch (cmd) {
      case 'a':
      case 'A':
        modoVisualizacao = 0;
        modoDisparo = DISPARO_1_POR_VEZ;
        sincronizarModoContinuo();
        Serial.println(F("\n>> Modo: 1 POR VEZ (Single-Shot sequencial - menor pico de corrente)\n"));
        break;
      case 'b':
      case 'B':
        modoVisualizacao = 0;
        modoDisparo = DISPARO_2_POR_VEZ;
        sincronizarModoContinuo();
        Serial.printf("\n>> Modo: 2 POR VEZ | Par: %s\n\n", nomeSelecaoPar());
        break;
      case 'c':
      case 'C':
        modoVisualizacao = 0;
        modoDisparo = DISPARO_3_POR_VEZ;
        sincronizarModoContinuo();
        Serial.println(F("\n>> Modo: todos habilitados em continuo simultaneo\n"));
        break;
      case 'p':
      case 'P':
        if (!FRONTAL_HABILITADO) {
          Serial.println(F("\n>> Apenas ESQ + DIR habilitados (FRONTAL desligado).\n"));
          break;
        }
        selecaoPar = static_cast<uint8_t>((selecaoPar + 1) % 4);
        if (modoDisparo == DISPARO_2_POR_VEZ && modoVisualizacao == 0) {
          sincronizarModoContinuo();
        }
        Serial.printf("\n>> Par do modo 2 por vez: %s\n\n", nomeSelecaoPar());
        break;
      case '0':
        modoVisualizacao = 0;
        sincronizarModoContinuo();
        Serial.printf("\n>> Leitura conjunta (%s)\n\n", nomeModoDisparo());
        break;
      case '1':
      case '2':
      case '3':
        modoVisualizacao = static_cast<uint8_t>(cmd - '0');
        sincronizarModoContinuo();
        Serial.printf("\n>> Modo: TESTE INDIVIDUAL - Sensor %u (%s - 0x%02X)\n\n",
                      modoVisualizacao, sensores[modoVisualizacao - 1].nome,
                      sensores[modoVisualizacao - 1].enderecoAlvo);
        break;
      case 'f':
      case 'F':
        filtroAtivo = !filtroAtivo;
        for (uint8_t i = 0; i < 3; ++i) sensores[i].filtro.resetar();
        Serial.printf("\n>> Filtro digital (Mediana 3 + EMA): %s\n\n",
                      filtroAtivo ? "LIGADO" : "DESLIGADO (leitura bruta)");
        break;
      case 'k':
      case 'K':
        calibracaoAtiva = !calibracaoAtiva;
        for (uint8_t i = 0; i < 3; ++i) sensores[i].filtro.resetar();
        Serial.printf("\n>> Calibracao linear: %s\n\n",
                      calibracaoAtiva ? "LIGADA (d = escala*bruto - offset)" : "DESLIGADA (raw)");
        break;
      case 'm':
      case 'M':
        modoLongoAlcance = !modoLongoAlcance;
        pararTodosContinuos();
        Serial.printf("\n>> Alternando alcance para: %s\n",
                      modoLongoAlcance ? "LONGO ALCANCE (ate ~2 m)" : "PADRAO (ate ~1,2 m, menor pico)");
        for (uint8_t i = 0; i < 3; ++i) {
          if (sensores[i].habilitado && sensores[i].ok) {
            aplicarModoAlcance(sensores[i], modoLongoAlcance);
          }
        }
        sincronizarModoContinuo();
        break;
      case 'i':
      case 'I':
        i2cFreqHz = (i2cFreqHz == I2C_FREQ_PADRAO_HZ) ? I2C_FREQ_LENTO_HZ : I2C_FREQ_PADRAO_HZ;
        Wire.setClock(i2cFreqHz);
        Serial.printf("\n>> Clock I2C ajustado para: %lu kHz\n\n",
                      static_cast<unsigned long>(i2cFreqHz / 1000));
        break;
      case 'r':
      case 'R':
        inicializarTodosSensores();
        break;
      case 's':
      case 'S':
        escanearBarramentoI2C();
        break;
      case 'h':
      case 'H':
      case '?':
        imprimirMenuAjuda();
        break;
      default:
        Serial.printf("\nComando '%c' desconhecido. Envie 'h' para ajuda.\n", cmd);
        break;
    }
  }
}

// ===================== SETUP E LOOP =====================
void setup() {
  // Mantem ponte H em estado seguro (standby) durante o teste de ToF
  const uint8_t pinosPonte[] = {
    PINO_PONTE_STBY, PINO_PONTE_AIN1, PINO_PONTE_AIN2, PINO_PONTE_PWMA,
    PINO_PONTE_BIN1, PINO_PONTE_BIN2, PINO_PONTE_PWMB
  };
  for (size_t i = 0; i < sizeof(pinosPonte); ++i) {
    pinMode(pinosPonte[i], OUTPUT);
    digitalWrite(pinosPonte[i], LOW);
  }

  Serial.begin(115200);
  delay(500);

  Serial.println(F("\n\n=== TESTE DE SENSORES ToF VL53L0X (CALIBRACAO ESQ + DIR) ==="));
  Serial.printf("I2C -> SDA: GPIO %u | SCL: GPIO %u | Freq: %lu Hz\n",
                PINO_I2C_SDA, PINO_I2C_SCL, static_cast<unsigned long>(i2cFreqHz));

  inicializarTodosSensores();
  imprimirMenuAjuda();
}

void loop() {
  processarComandosSerial();

  const uint32_t agora = millis();
  uint32_t intervalo = INTERVALO_INDIVIDUAL_MS;
  if (modoVisualizacao == 0) {
    if (modoDisparo == DISPARO_1_POR_VEZ) intervalo = INTERVALO_1_POR_VEZ_MS;
    else if (modoDisparo == DISPARO_2_POR_VEZ) intervalo = INTERVALO_2_POR_VEZ_MS;
    else intervalo = INTERVALO_3_POR_VEZ_MS;
  }

  if (agora - ultimaLeituraMs >= intervalo) {
    ultimaLeituraMs = agora;
    if (modoVisualizacao == 0) {
      executarCicloConjunto();
    } else {
      lerSensorIndividual(static_cast<uint8_t>(modoVisualizacao - 1));
    }
  }
}
