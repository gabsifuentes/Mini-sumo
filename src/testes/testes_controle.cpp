#include <Arduino.h>
#include <Bluepad32.h>

const int BUZZER = 23;

const int BUZZER_LIGA = HIGH;
const int BUZZER_DESLIGA = !BUZZER_LIGA;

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
    if(controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
        Serial.println(ctl->getModelName());
        bipar(1, 300); 
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(contole == ctl){
        controle = nullptr;
        Serial.println("Controle desconectado");
        bipar(3, 100);
    }
}


void setup() {
    Serial.begin(115200);
    pinMode(BUZZER, OUTPUT);
    digitalWrite(BUZZER, BUZZER_DESLIGA); 

    BP32.setup(&onControllerConnected, &onControllerDisconnected);

    Serial.println("Teste controle - coloque o controle em modo de pareamento");
    bipar(2, 100); 
}

void loop() {
    BP32.update();

    if (controle != nullptr && controle->isConnected()) {
        //analógicos: -511 a 512 | gatilhos: 0 a 1023
        Serial.printf("Esq X:%4d Y:%4d | Dir X:%4d Y:%4d | L2:%4d R2:%4d | botoes:0x%04x\n",
                      controle->axisX(), controle->axisY(),
                      controle->axisRX(), controle->axisRY(),
                      controle->brake(), controle->throttle(),
                      controle->buttons());

        if (controle->a()) {  //A no Xbox, X no PS, B no Switch
            bipar(1, 50);
        }
    }

    delay(100);
}