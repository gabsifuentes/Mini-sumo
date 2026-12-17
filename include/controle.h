//declaração das funções
#pragma once 
#include <Arduino.h>
#include <Bluepad32.h>

void onControllerConnected(ControllerPtr ctl);
void onControllerDisconnected(ControllerPtr ctl);

void iniciarControle();
void atualizarControle();
void encerrarControle();
bool controleConectado();

void bipar(int vezes, int duracao);

int lerFrente();
int lerGiro(); //+ direita -esquerda
