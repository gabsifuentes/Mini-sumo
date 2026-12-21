#include "MotorCC.h"

MotorCC::MotorCC(uint8_t in1, uint8_t in2, uint8_t pwm) {
    pino1 = in1;
    pino2 = in2;
    pinoPWM = pwm;
    vel = 255;
}

void MotorCC::begin() {
    pinMode(pino1, OUTPUT);
    pinMode(pino2, OUTPUT);
    pinMode(pinoPWM, OUTPUT);

    analogWrite(pinoPWM, 0);
}

void MotorCC::speed(int velocidade) {
    vel = constrain(velocidade, 0, 255);
}

void MotorCC::frente() {
    digitalWrite(pino1, HIGH);
    digitalWrite(pino2, LOW);

    analogWrite(pinoPWM, vel);
}

void MotorCC::tras() {
    digitalWrite(pino1, LOW);
    digitalWrite(pino2, HIGH);

    analogWrite(pinoPWM, vel);
}

void MotorCC::parar() {
    analogWrite(pinoPWM, 0);

    digitalWrite(pino1, HIGH);
    digitalWrite(pino2, HIGH);
}
