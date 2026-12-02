//implementação das funçõess
#include "controle.h"

static ControllerPtr controle = nullptr;

void onControllerConnected(ControllerPtr ctl) {
    if(controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
    }
}

void onControllerDisconnected(ControllerPtr ctl) {
    if(contolle == ctl){
        controlle = nullptr;
        Serial.println("Controle desconectado");
    }
}