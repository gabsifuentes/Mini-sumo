
#ifndef MOTOR_CC_H
#define MOTOR_CC_H

#include <Arduino.h>

class MotorCC {
private:
    uint8_t pino1;
    uint8_t pino2;
    uint8_t pinoPWM;

    int vel;

public:
    MotorCC(uint8_t in1, uint8_t in2, uint8_t pwm);

    void begin();
    void speed(int velocidade);

    void frente();
    void tras();
    void parar();
};

#endif
