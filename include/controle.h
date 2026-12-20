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

void moverRobo(int velEsq, int velDir); // -255 a 255: sinal = sentido
void dirigir(int frente, int giro);     // mistura frente + giro (arcade)

void pararRobo();

void bipar(int vezes, int duracao);

int lerFrente();
int lerGiro(); //+ direita -esquerda
