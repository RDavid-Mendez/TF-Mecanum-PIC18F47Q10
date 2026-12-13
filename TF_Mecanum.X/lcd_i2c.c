#include "lcd_i2c.h"
#include <stdio.h>
#include <string.h>

// I2C por software con salidas de drenaje abierto simuladas con TRIS
static void SW_I2C_Delay(void) { __delay_us(5); }
static void SCL_High(void) { LCD_SCL_TRIS = 1; SW_I2C_Delay(); }                    // Suelta SCL
static void SCL_Low(void)  { LCD_SCL_LAT = 0; LCD_SCL_TRIS = 0; SW_I2C_Delay(); }   // Fuerza SCL en 0
static void SDA_High(void) { LCD_SDA_TRIS = 1; SW_I2C_Delay(); }                    // Suelta SDA
static void SDA_Low(void)  { LCD_SDA_LAT = 0; LCD_SDA_TRIS = 0; SW_I2C_Delay(); }   // Fuerza SDA en 0

// Envia un byte al PCF8574 con inicio direccion dato y parada
static void LCD_WriteRaw(uint8_t data) {
    SDA_High(); SCL_High(); SDA_Low(); SCL_Low();       // Inicio
    uint8_t addr = (uint8_t)(LCD_I2C_ADDR << 1);
    for (uint8_t i = 0; i < 8; i++) {
        if (addr & 0x80) SDA_High(); else SDA_Low();
        SCL_High(); SCL_Low(); addr <<= 1;
    }
    SDA_High(); SCL_High(); SCL_Low();                  // Pulso de ACK

    uint8_t payload = (uint8_t)(data | 0x08);           // Bit 3 enciende la luz de fondo
    for (uint8_t i = 0; i < 8; i++) {
        if (payload & 0x80) SDA_High(); else SDA_Low();
        SCL_High(); SCL_Low(); payload <<= 1;
    }
    SDA_High(); SCL_High(); SCL_Low();                  // Pulso de ACK
    SDA_Low(); SCL_High(); SDA_High();                  // Parada
}

// Envia medio byte con RS y un pulso en E que es el bit 2
static void LCD_Nibble(uint8_t nib, uint8_t rs) {
    uint8_t d = (uint8_t)((nib & 0xF0) | rs);
    LCD_WriteRaw(d);
    LCD_WriteRaw((uint8_t)(d | 0x04));
    __delay_us(2);
    LCD_WriteRaw((uint8_t)(d & (uint8_t)~0x04));
    __delay_us(50);
}

void LCD_Cmd(uint8_t cmd) {
    LCD_Nibble((uint8_t)(cmd & 0xF0), 0x00);
    LCD_Nibble((uint8_t)((cmd << 4) & 0xF0), 0x00);
    if (cmd <= 0x02) __delay_ms(2);     // Borrar y volver al inicio tardan mas
}

void LCD_Char(char c) {
    LCD_Nibble((uint8_t)((uint8_t)c & 0xF0), 0x01);
    LCD_Nibble((uint8_t)(((uint8_t)c << 4) & 0xF0), 0x01);
}

void LCD_Init(void) {
    ANSELA &= (uint8_t)~0x0C;   // RA2 y RA3 digitales con bits 2 y 3 de ANSELA en cero
    LCD_SCL_LAT = 0; LCD_SDA_LAT = 0;
    SDA_High(); SCL_High();
    __delay_ms(50);                         // Espera el encendido de la LCD
    LCD_Nibble(0x30, 0); __delay_ms(5);     // Secuencia de arranque del HD44780
    LCD_Nibble(0x30, 0); __delay_us(150);
    LCD_Nibble(0x30, 0); __delay_us(100);
    LCD_Nibble(0x20, 0); __delay_us(100);   // Pasa a modo 4 bits
    LCD_Cmd(0x28);      // 4 bits 2 lineas 5x8
    LCD_Cmd(0x0C);      // Pantalla encendida sin cursor
    LCD_Cmd(0x06);      // Cursor avanza a la derecha
    LCD_Cmd(0x01);      // Borra la pantalla
}

void LCD_Fila(uint8_t row, const char *txt) {
    char buf[17];
    size_t n = strlen(txt);
    for (uint8_t i = 0; i < 16; i++) buf[i] = (i < n) ? txt[i] : ' ';   // Rellena con espacios
    buf[16] = '\0';
    LCD_Cmd((uint8_t)(0x80 | (row ? 0x40 : 0x00)));    // Fila 0 en 0x00 y fila 1 en 0x40
    for (uint8_t i = 0; i < 16; i++) LCD_Char(buf[i]);
}

void LCD_Actualizar(EstadoRobot_t estado, CausaParada_t causa,
                    uint16_t d_frente, uint16_t d_izq, uint16_t d_der) {
    char l0[17], l1[17];
    const char *nombre = "INICIO";

    switch (estado) {
        case ST_AVANCE:     nombre = "AVANCE";     break;
        case ST_PRECAUCION: nombre = "PRECAUCION"; break;
        case ST_EVALUACION: nombre = "EVALUANDO";  break;
        case ST_DESVIO_IZQ: nombre = "DESVIO IZQ"; break;
        case ST_DESVIO_DER: nombre = "DESVIO DER"; break;
        case ST_PARADA:     nombre = "PARADA";     break;
        default:            nombre = "INICIO";     break;
    }

    // Fila 0 con el estado y la distancia frontal
    uint16_t df = (d_frente > 999) ? 999 : d_frente;
    snprintf(l0, sizeof(l0), "%-10s %03ucm", nombre, (unsigned int)df);
    LCD_Fila(0, l0);

    // Fila 1 con la causa de parada o las tres distancias
    if (estado == ST_PARADA) {
        switch (causa) {
            case CAUSA_SUELO:         LCD_Fila(1, "MOT:SIN SUELO IR"); break;
            case CAUSA_BLOQUEO_TOTAL: LCD_Fila(1, "MOT:3 LADOS BLOQ"); break;
            case CAUSA_CERCA_LATERAL: LCD_Fila(1, "MOT:OBST LAT <10"); break;
            default:                  LCD_Fila(1, "MOT:FALLO SENSOR"); break;
        }
    } else {
        uint8_t f = (d_frente > 99) ? 99 : (uint8_t)d_frente;
        uint8_t i = (d_izq > 99)    ? 99 : (uint8_t)d_izq;
        uint8_t d = (d_der > 99)    ? 99 : (uint8_t)d_der;
        snprintf(l1, sizeof(l1), "F:%02u I:%02u D:%02u", f, i, d);
        LCD_Fila(1, l1);
    }
}
