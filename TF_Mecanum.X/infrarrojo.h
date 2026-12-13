#ifndef INFRARROJO_H
#define INFRARROJO_H

#include "sistema.h"

void IR_Init(void);         // Pines de los 3 infrarrojos como entrada
bool Suelo_Seguro(void);    // Verdadero si los 3 sensores ven suelo

#endif