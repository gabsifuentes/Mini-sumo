//implementação das funções de movimento
#include "Movimento.h"
#include "controle.h"
#include "config.h"
#include "MotorCC.h"

static MotorCC motorEsq(PIN_IN1A, PIN_IN2A, PIN_PWMA); //motor a 
static MotorCC motorDir(PIN_IN1B, PIN_IN2B, PIN_PWMB); // motor b

// vel > 0 frente, vel < 0 ré, 0 parado
static void acionarMotor(MotorCC &motor, int vel) {
    vel = constrain(vel, -PIN_VELOCIDADE_MAX, PIN_VELOCIDADE_MAX);

    if (vel > 0) {
        motor.speed(vel);
        motor.frente();
    } else if (vel < 0) {
        motor.speed(-vel);
        motor.tras();
    } else {
        motor.parar();
    }
}

void iniciarMotores() {
    pinMode(STBY, OUTPUT);
    digitalWrite(STBY, HIGH); // liga a ponte H

    motorEsq.begin();
    motorDir.begin();
}

void moverRobo(int velEsq, int velDir) {
    acionarMotor(motorEsq, velEsq);
    acionarMotor(motorDir, velDir);
}

// frente: + frente / - ré | giro: + direita / - esquerda
void dirigir(int frente, int giro) {
    int velEsq = frente + giro;
    int velDir = frente - giro;
    moverRobo(velEsq, velDir); 
    // acionarMotor limita a -255..255
    if(velEsq > velDir){
        Serial.println("Esquerda");
    } else {
        Serial.println("Direita");
    }
}

void pararRobo() {
    motorEsq.parar();
    motorDir.parar();
}