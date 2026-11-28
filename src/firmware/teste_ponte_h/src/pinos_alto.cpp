/**
 * TESTE: TODOS OS GPIOS DE SAIDA DO ESP32 DEVKIT V1 (30 PINOS) EM NIVEL ALTO (HIGH)
 *
 * Coloca todos os 19 GPIOs de saida disponiveis no header do ESP32 DevKit V1 em
 * HIGH (~3.3 V DC) constantemente para medicao com multimetro.
 *
 * Observacoes de hardware do silicio ESP32:
 *  - GPIO 34, 35, 36 (VP) e 39 (VN) sao SOMENTE ENTRADA (nao possuem driver de saida).
 *  - GPIO 6..11 sao usados pela memoria flash interna (nao existem no header de 30 pinos).
 *  - GPIO 1 (TX0) e GPIO 3 (RX0) permanecem em HIGH no estado ocioso da UART0.
 */

#include <Arduino.h>

static constexpr uint8_t TODOS_GPIOS_SAIDA[] = {
    2, 4, 5,
    12, 13, 14, 15, 16, 17, 18, 19,
    21, 22, 23,
    25, 26, 27,
    32, 33,
};

static constexpr size_t QTD_SAIDAS = sizeof(TODOS_GPIOS_SAIDA) / sizeof(TODOS_GPIOS_SAIDA[0]);

void setup() {
    Serial.begin(115200);
    delay(300);

    for (size_t i = 0; i < QTD_SAIDAS; i++) {
        pinMode(TODOS_GPIOS_SAIDA[i], OUTPUT);
        digitalWrite(TODOS_GPIOS_SAIDA[i], HIGH);
    }

    Serial.println("\n=======================================================");
    Serial.println("  TODOS OS GPIOS DE SAIDA DA ESP32 EM HIGH (~3.3 V)");
    Serial.println("=======================================================");
    Serial.print("  GPIOs em HIGH:");
    for (size_t i = 0; i < QTD_SAIDAS; i++) {
        Serial.printf(" %u", (unsigned)TODOS_GPIOS_SAIDA[i]);
    }
    Serial.println();
    Serial.println("  (TX0=GPIO1 e RX0=GPIO3 ficam em HIGH no ocioso da UART)");
    Serial.println("  (GPIO 34, 35, 36/VP e 39/VN sao somente entrada no ESP32)");
    Serial.println("=======================================================");
}

void loop() {
    static uint32_t ultimoMs = 0;
    if (millis() - ultimoMs >= 2000) {
        ultimoMs = millis();
        int baixos = 0;
        for (size_t i = 0; i < QTD_SAIDAS; i++) {
            digitalWrite(TODOS_GPIOS_SAIDA[i], HIGH);
            if (digitalRead(TODOS_GPIOS_SAIDA[i]) == LOW) baixos++;
        }
        Serial.printf("[ALL-HIGH] %u GPIOs de saida em HIGH (lidos LOW: %d)\n",
                      (unsigned)QTD_SAIDAS, baixos);
    }
}
