#ifndef MOTORES_H
#define MOTORES_H

#include "sistema.h"

void Motores_Init(void);                        // Pines de los drivers como salida
void Motores_Parar(void);                       // Detiene las 4 ruedas
void Motores_PWM_Tick(uint8_t tick);            // PWM por software llamado desde la interrupcion
void Mecanum_Adelante(uint8_t duty);            // Avance recto
void Mecanum_LateralIzquierda(uint8_t duty);    // Traslacion a la izquierda sin girar
void Mecanum_LateralDerecha(uint8_t duty);      // Traslacion a la derecha sin girar

#endif