#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

//MOTOR A:
constexpr uint8_t PIN_IN1A = 18;
constexpr uint8_t PIN_IN2A = 19;
constexpr uint8_t PIN_PWMA = 25;

//MOTOR B:
constexpr uint8_t PIN_IN1B = 21;
constexpr uint8_t PIN_IN2B = 22;
constexpr uint8_t PIN_PWMB = 26;

//STANDBY:
constexpr uint8_t STBY = 27;

//BUZZER:
constexpr uint8_t BUZZER = 23;
constexpr int BUZZER_LIGA = HIGH;
constexpr int BUZZER_DESLIGA = LOW;

//VELOCIDADE:
constexpr uint8_t PIN_VELOCIDADE_MAX = 255;
constexpr uint8_t PIN_VELOCIDADE_MIN = 0;
constexpr uint8_t PIN_VELOCIDADE_PADRAO = 100;





#endif