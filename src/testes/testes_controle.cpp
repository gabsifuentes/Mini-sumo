#include <Arduino.h>
#include <Bluepad32.h>

const int BUZZER = 23;

const int BUZZER_LIGA = HIGH;
const int BUZZER_DESLIGA = LOW;

ControllerPtr controle = nullptr;  

void bipar(int vezes, int duracao) {
    for (int i = 0; i < vezes; i++) {
        digitalWrite(BUZZER, BUZZER_LIGA);
        delay(duracao);
        digitalWrite(BUZZER, BUZZER_DESLIGA);
        delay(duracao);
    }
}

void onControllerConnected(ControllerPtr ctl) {
    ControllerProperties properties = ctl->getProperties();

    Serial.printf("Endereco: %02X:%02X:%02X:%02X:%02X:%02X\n",
                  properties.btaddr[0], properties.btaddr[1], properties.btaddr[2],
                  properties.btaddr[3], properties.btaddr[4], properties.btaddr[5]);

    if (controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(controle == ctl){
        controle = nullptr;
        Serial.println("Controle desconectado");
        bipar(3, 100);
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(BUZZER, OUTPUT);
    digitalWrite(BUZZER, BUZZER_LIGA); 

    BP32.setup(&onControllerConnected, &onControllerDisconnected);

    Serial.println("Teste controle");
    bipar(2, 100); 
}

void loop() {
    BP32.update();

    delay(100);
}
