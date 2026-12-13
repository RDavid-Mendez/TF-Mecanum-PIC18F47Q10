#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "sistema.h"

#define LCD_I2C_ADDR  0x27U     // Direccion del adaptador PCF8574

void LCD_Init(void);                                // Inicia la LCD en modo 4 bits
void LCD_Cmd(uint8_t cmd);                          // Envia un comando
void LCD_Char(char c);                              // Escribe un caracter
void LCD_Fila(uint8_t row, const char *txt);        // Escribe una fila completa
void LCD_Actualizar(EstadoRobot_t estado, CausaParada_t causa,
                    uint16_t d_frente, uint16_t d_izq, uint16_t d_der);   // Estado y distancias

#endif