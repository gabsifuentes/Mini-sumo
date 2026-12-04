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

void ir_frente(int vel) { //motor A e B girando em sentido horário
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);

    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void ir_tras(int vel) { //motor A e B girando em sentindo anti-horário
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);

    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void freiar() { //motor A e B travados
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, HIGH);
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, 0);
    analogWrite(PWMB, 0);
}

void girar_direita(int vel) { //motor A horário e motor B anti-horario
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);

    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);

    analogWrite(PWMA, vel);
    analogWrite(PWMB, vel);
}

void girar_esquerda(int vel) { //motor A anti-horário e motor B horário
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

void loop(){

    Serial.printf("Direção: frente, velocidade: %d\n", VEL);
    ir_frente(VEL);
    delay(2000);
    freiar();
    delay(2000);

    Serial.printf("Direção: tras, velocidade: %d\n", VEL);
    ir_tras(VEL);
    delay(2000);
    freiar();
    delay(2000);

    Serial.printf("Direção: direita, velocidade: %d\n", VEL);
    girar_direita(VEL);
    delay(2000);
    freiar();
    delay(2000);

    Serial.printf("Direção: esquerda, velocidade: %d\n", VEL);
    girar_esquerda(VEL);
    delay(2000);
    freiar();
    delay(2000);
}