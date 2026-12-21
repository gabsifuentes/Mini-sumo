//implementação das funçõess
#include "controle.h"
#include "config.h"

const uint8_t HondaControl[6] = {0xEC, 0x83, 0x50, 0x74, 0x5E, 0xDD};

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
    if(l2 != 0){
        Serial.println("Trás");
    } else{
        Serial.println("Frente");
    }
    return map(r2 - l2, -1023, 1023, -255, 255);
}

int lerGiro() {
    if (!controleConectado()) return 0;
    int x = aplicarZonaMorta(controle->axisX());
    return constrain(map(x, -512, 512, -255, 255), -255, 255);
}
