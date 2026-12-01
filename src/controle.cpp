//implementação das funções
#include "controle.h"

static ControllerPtr controle = nullptr;

void onControllerConnected(ControllerPtr ctl) {
    if(controle == nullptr) {
        controle = ctl;
        Serial.println("Controle conectado");
    }
}