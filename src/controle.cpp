//implementação das funçõess
#include "controle.h"

//const uint8_t HondaControl[6] = {0xAA, 0xBB, 0xCC, 0x11, 0x22, 0x33};

static ControllerPtr controle = nullptr;
const int BUZZER = 23;

const int BUZZER_LIGA = HIGH;
const int BUZZER_DESLIGA = !BUZZER_LIGA;
const int ZONA_MORTA = 50; //analogicas

void onControllerConnected(ControllerPtr ctl) {
    if(controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
        ControllerProperties properties = ctl->getProperties();
        Serial.printf("VID=0x%04x, PID=0x%04x, BTAddr=%02x:%02x:%02x:%02x:%02x:%02x\n",
            properties.vendor_id, properties.product_id,
            properties.btaddr[0], properties.btaddr[1], properties.btaddr[2],
            properties.btaddr[3], properties.btaddr[4], properties.btaddr[5]);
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
    if (controle != nullptr) {
        controle->disconnect();
        controle = nullptr;
    }
    Serial.println("Controle encerrado");
}

bool controleConectado() {
    return controle != nullptr && controle->isConnected();
}

void bipar(int vezes, int duracao) {
    for (int i = 0; i < vezes; i++) {
        digitalWrite(BUZZER, BUZZER_LIGA);
        delay(duracao);
        digitalWrite(BUZZER, BUZZER_DESLIGA);
        delay(duracao);
    }
}

