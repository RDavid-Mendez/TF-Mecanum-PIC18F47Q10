#ifndef TEMPORIZADOR_H
#define TEMPORIZADOR_H

#include "sistema.h"

void Temporizador_Init(void);           // Configura Timer0 e interrupciones
uint32_t Temporizador_Millis(void);     // Devuelve los ms desde el encendido

#endif