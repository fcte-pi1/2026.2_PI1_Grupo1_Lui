#ifndef CALIBRACAO_ROBO_H
#define CALIBRACAO_ROBO_H

#include <stdint.h>

// Fonte unica de parametros fisicos e de calibracao de bancada do Micromouse.
// Compartilhada entre o firmware oficial (src/firmware/robo) e o firmware de
// comissionamento/bancada (src/firmware/bancada). Altere os valores medidos aqui
// para atualizar os dois projetos de uma vez.
// Configuracao oficial de hardware: 3x sensores ToF VL53L0X (Esq, Frontal, Dir).

// --- Dimensoes mecanicas e odometria (Fase 0 e Fase 4.1) ---
constexpr float CAL_RODA_DIAMETRO_MM = 23.0f;         // Diametro efetivo no piso (ajustado no [4]: 177 mm -> 180 mm)
constexpr uint16_t CAL_ENCODER_PULSOS_POR_VOLTA = 141; // Medido em bancada: 5 voltas (Esq=-715, Dir=-690, media 140.5 pulsos/volta)
constexpr float CAL_BITOLA_MM = 109.0f;               // Distancia centro-a-centro dos pneus (mm; ajuste fino em pista)
#ifndef CAL_ODOM_ESCALA_RETO_OVERRIDE
#define CAL_ODOM_ESCALA_RETO_OVERRIDE 0.95f
#endif
constexpr float CAL_ODOM_ESCALA_RETO = CAL_ODOM_ESCALA_RETO_OVERRIDE; // Fator empirico real/medido em linha reta (ajuste fino em pista)
constexpr float CAL_COMPENSACAO_LARGADA_MM = 0.0f;    // Deslocamento extra na largada em A1 (mm)

// --- Sentidos de montagem (Fase 2.1 e Fase 3.1) ---
// Referencia: FRENTE = lado do sensor ToF frontal (avancar soma pulsos positivos nos dois encoders).
// Chicotes de motor+encoder fisicamente trocados entre os canais A (Dir) e B (Esq) na placa.
constexpr bool CAL_RODAS_LADOS_TROCADOS = true;
constexpr bool CAL_MOTOR_ESQ_INVERTIDO = true;
constexpr bool CAL_MOTOR_DIR_INVERTIDO = false;
constexpr bool CAL_ENCODER_ESQ_INVERTIDO = false;
constexpr bool CAL_ENCODER_DIR_INVERTIDO = false;

// --- Motores e curvas sem IMU (Fase 3.2 e Fase 4.3) ---
constexpr uint8_t CAL_PWM_MINIMO = 40;
constexpr uint8_t CAL_PWM_BASE_MOVIMENTO = 90;
constexpr uint8_t CAL_PWM_MAXIMO_MOVIMENTO = 130;
constexpr float CAL_CURVA_ANTECIPACAO_FREIO_GRAUS = 0.5f;
constexpr bool CAL_USAR_WALL_SQUARING = false;         // false: evita pico de corrente (stall/brownout) ao encostar de re na parede

// --- Labirinto e sensores ToF VL53L0X (Fase 0.4, 0.5, 2.2 e 4.2) ---
constexpr uint16_t CAL_CELULA_MM = 180;
constexpr uint16_t CAL_VAO_CORREDOR_MM = 168;
constexpr float CAL_DIST_IDEAL_PAREDE_LATERAL_MM = 43.0f;

// Calibracao linear individual: d_real = escala * d_bruta - offset_mm.
// Ajustada por regressao linear (ESQ: 6 pts 50..300 mm, FRONTAL: 7 pts 25..300 mm, DIR: 7 pts 20..300 mm).
constexpr float CAL_TOF_ESCALA_ESQ = 0.9734f;
constexpr float CAL_TOF_ESCALA_FRONTAL = 1.0083f;
constexpr float CAL_TOF_ESCALA_DIR = 0.9937f;

constexpr int16_t CAL_TOF_OFFSET_ESQ_MM = -12;
constexpr int16_t CAL_TOF_OFFSET_FRONTAL_MM = 17;
constexpr int16_t CAL_TOF_OFFSET_DIR_MM = 69;

constexpr uint16_t CAL_DIST_MINIMA_SEGURA_MM = 15;
constexpr uint16_t CAL_DIST_ENCOSTO_FRONTAL_MM = 24;
constexpr uint16_t CAL_LIMIAR_PAREDE_MM = 90;          // 90 mm evita falso positivo em quinas de aberturas (__ _)
constexpr uint16_t CAL_HISTERESE_PAREDE_MM = 5;

// --- Bateria LiPo 2S (Fase 1.1) ---
constexpr uint32_t CAL_BATERIA_R_SERIE_OHM = 30000;
constexpr uint32_t CAL_BATERIA_R_GND_OHM = 7500;
constexpr float CAL_BATERIA_FATOR_AJUSTE = 1.010f;    // Fator fino empirico (8.00 V multimetro / 7.92 V lida)
constexpr uint16_t CAL_BATERIA_MINIMA_LARGADA_MV = 6800;

constexpr char CAL_ROBO_CODINOME[] = "PWIE";

#endif
