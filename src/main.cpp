#include <Arduino.h>
#include "config.h"
#include "Controle.h"
#include "MotorCC.h"
#include "Movimento.h"

void setup(){
    pinMode(BUZZER, OUTPUT);
    pinMode(STBY, OUTPUT);
    pinMode();
    digitalWrite(BUZZER, BUZZER_DESLIGA);

    BP32.setup(&onControllerConnected, &onControllerDisconnected);
    Serial.println("Controle iniciado");

}

void setup() {
    Serial.begin(115200);
    iniciarMotores();
    iniciarControle();
}

void loop() {
    atualizarControle();

    if (controleConectado()) {
        dirigir(lerFrente(), lerGiro());
    } else {
        pararRobo(); // segurança: sem controle, robô parado
    }

    delay(10);
}