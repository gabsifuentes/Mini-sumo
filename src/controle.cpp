//implementação das funçõess
#include "Controle.h"
#include "config.h"
#include <uni.h> 

const uint8_t HondaControl[6] = {0x4B, 0xAF, 0xF3, 0x69, 0x8E, 0x9A};

static ControllerPtr controle = nullptr;

const int ZONA_MORTA = 25; //analogicas
const int ZONA_MORTA_GATILHO = 10;

static int lerGatilho(int valor) {
    return (valor < ZONA_MORTA_GATILHO) ? 0 : valor;
}

void onControllerConnected(ControllerPtr ctl) {
    ControllerProperties properties = ctl->getProperties();

    Serial.printf("Tentando conectar: %02X:%02X:%02X:%02X:%02X:%02X\n",
        properties.btaddr[0], properties.btaddr[1], properties.btaddr[2],
        properties.btaddr[3], properties.btaddr[4], properties.btaddr[5]);

    if (memcmp(properties.btaddr, HondaControl, 6) != 0) {
        Serial.println("Controle desconhecido, recusado");
        ctl->disconnect();
        return;
    }

    if (controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
        bipar(1, 300);
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(controle == ctl){
        controle = nullptr;
        Serial.println("Controle desconectado");
    }
}

void iniciarControle() {
    BP32.setup(&onControllerConnected, &onControllerDisconnected);
    uni_bt_allowlist_set_enabled(false);
    bipar(2, 100);
    Serial.println("Controle iniciado");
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
    pinMode(BUZZER, OUTPUT);
    digitalWrite(BUZZER, BUZZER_DESLIGA);

    for (int i = 0; i < vezes; i++) {
        digitalWrite(BUZZER, BUZZER_LIGA);
        delay(duracao);
        digitalWrite(BUZZER, BUZZER_DESLIGA);
        delay(duracao);
    }
}

static int aplicarZonaMorta(int valor) {
    return (abs(valor) < ZONA_MORTA) ? 0 : valor;
}

int lerFrente() {
    if (!controleConectado()) return 0;
    int r2 = lerGatilho(controle->throttle());  //0 a 1023
    int l2 = lerGatilho(controle->brake());
    return map(r2 - l2, -1023, 1023, -255, 255);
}

int lerGiro() {
    if (!controleConectado()) return 0;
    int x = aplicarZonaMorta(controle->axisX());
    return constrain(map(x, -512, 512, -255, 255), -255, 255);
}
