//implementação das funçõess
#include "controle.h"

static ControllerPtr controle = nullptr;
const int BUZZER = 23;
const int ZONA_MORTA = 50;

const int BUZZER_LIGA = HIGH;
const int BUZZER_DESLIGA = !BUZZER_LIGA;

void onControllerConnected(ControllerPtr ctl) {
    if(controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(controle == ctl){
        controle = nullptr;
        Serial.println("Controle desconectado");
    }
}

void iniciarControle() {
    pinMode(BUZZER, OUTPUT);
    digitalWrite(BUZZER, BUZZER_DESLIGA);

    BP32.setup(&onControllerConnected, &onControllerDisconnected);
    Serial.println("Controle iniciado");
}

void atualizarControle() {
    BP32.update();
}

void encerrarControle() {
    controle = nullptr;
    Serial.println("Controle encerrado");
}

bool controleConectado() {
    return controle != nullptr && controle->isonnected();
}

void bipar(int vezes, int duracao) {
    for (int i = 0; i < vezes; i++) {
        digitalWrite(BUZZER, BUZZER_LIGA);
        delay(duracao);
        digitalWrite(BUZZER, BUZZER_DESLIGA);
        delay(duracao);
    }
}

int lerFrente() {
    if (!controleConectado()) {
        return 0;
    }
    int valor = (controle->throttle() - controle->brake()) / 2;  // -511(esquerda) a 511(direita)
    if (abs(valor) < ZONA_MORTA) {
        return 0;
    }
    return valor;
}

int lerGiro() {
    if (!controleConectado()) {
        return 0;
    }
    int valor = controle->axisX();
    if (abs(valor) < ZONA_MORTA) {
        return 0;
    }
    return valor;
}

