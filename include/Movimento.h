#pragma once
#include <Arduino.h>

void iniciarMotores();
void moverRobo(int velEsq, int velDir); // -255 a 255: sinal = sentido
void dirigir(int frente, int giro);     // mistura frente + giro (arcade)
void pararRobo();
