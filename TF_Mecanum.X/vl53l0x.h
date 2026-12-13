#ifndef VL53L0X_H
#define VL53L0X_H

#include "sistema.h"

#define TOF_I2C_ADDR      0x29U     // Direccion I2C del VL53L0X
#define TOF_RANGO_MAX_CM  100U      // Rango de vigilancia frontal de 1 m

void VL53L0X_Init(void);                    // Inicia MSSP1 en modo I2C maestro
uint16_t ToF_LeerDistanciaCm(bool *ok);     // Distancia en cm o 999 sin obstaculo

#endif