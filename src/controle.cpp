#include <Bluepad32.h>

ControllerPtr controle = nullptr;

void onControllerConnected(ControllerPtr ctl) {
    if(controler == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado: %s/n", ctl->getName().c_str());
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(controle == ctl) {
        controle = nullptr;
        Serial.println("Controle disconectado")
    }
}

