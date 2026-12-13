#ifndef HCSR04_H
#define HCSR04_H

#include "sistema.h"

#define US_FRENTE     0U        // Canal del sensor frontal
#define US_IZQUIERDA  1U        // Canal del sensor izquierdo
#define US_DERECHA    2U        // Canal del sensor derecho

void HCSR04_Init(void);                     // Pines y Timer1 para medir el eco
uint16_t HC_SR04_MedirCm(uint8_t canal);    // Distancia en cm o 999 si no hay eco

#endif
