#include <Arduino.h>
#include "config.h"
#include "Controle.h"
#include "MotorCC.h"
#include "Movimento.h"

void setup() {
    Serial.begin(115200);
    iniciarMotores();
    iniciarControle();

}

void loop() {
    BP32.update();

    if (controleConectado()) {
        dirigir(lerFrente(), lerGiro());
    } else {
        pararRobo(); // segurança: sem controle, robô parado
    }

    delay(10);
}