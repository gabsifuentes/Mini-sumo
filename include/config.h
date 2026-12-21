#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

//MOTOR A:
constexpr uint8_t PIN_IN1A = 18;
constexpr uint8_t PIN_IN2A = 19;
constexpr uint8_t PIN_PWMA = 21;

//MOTOR B:
constexpr uint8_t PIN_IN1B = 16;
constexpr uint8_t PIN_IN2B = 27;
constexpr uint8_t PIN_PWMB = 4;

//STANDBY:
constexpr uint8_t STBY = 17;

//BUZZER:
constexpr uint8_t BUZZER = 22;
constexpr int BUZZER_LIGA = HIGH;
constexpr int BUZZER_DESLIGA = LOW;

//VELOCIDADE:
constexpr uint8_t PIN_VELOCIDADE_MAX = 255;
constexpr uint8_t PIN_VELOCIDADE_MIN = 0;
constexpr uint8_t PIN_VELOCIDADE_PADRAO = 150;


#endif