#include <Arduino.h>
//velocidade motores
const int PWMA = 25;
const int PWMB = 26;
//direção motor A
const int AIN1 = 18;
const int AIN2 = 19;
//direção motor B
const int BIN1 = 21;
const int BIN2 = 22;
// LOW = ponte H desligada, HIGH = ligada
const int STBY = 27;  

const int VEL = 150;

void ir_frente(int vel) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);

    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void ir_tras(int vel) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);

    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void freiar(int vel) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, HIGH);
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void girar_direita(int vel) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);

    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void girar_esquerda(int vel) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);

    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void setup(){
    Serial.begin(115200);
    
    pinMode(PWMA, OUTPUT);
    pinMode(PWMA, OUTPUT);
    pinMode(PWMB, OUTPUT);
    pinMode(AIN1, OUTPUT);
    pinMode(AIN2, OUTPUT);
    pinMode(BIN1, OUTPUT);
    pinMode(BIN2, OUTPUT);

    pinMode(STBY, OUTPUT); //liga ponte H
    digitalWrite(STBY, HIGH);

    Serial.println("Teste motores");
    delay(3000);
}