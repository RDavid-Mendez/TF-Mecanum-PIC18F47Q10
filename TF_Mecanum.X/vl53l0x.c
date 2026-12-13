#include "vl53l0x.h"

void VL53L0X_Init(void) {
    TRISCbits.TRISC3 = 1;       // RC3 entrada para SCL
    TRISCbits.TRISC4 = 1;       // RC4 entrada para SDA
    ANSELC &= (uint8_t)~0x18;   // RC3 y RC4 digitales con bits 3 y 4 de ANSELC en cero

    SSP1CLKPPS = 0x13;          // Entrada SCL1 desde RC3
    RC3PPS     = 0x0F;          // Salida SCL1 en RC3
    SSP1DATPPS = 0x14;          // Entrada SDA1 desde RC4
    RC4PPS     = 0x10;          // Salida SDA1 en RC4

    SSP1STAT = 0x80;            // Control de pendiente apagado para 100 kHz
    SSP1CON1 = 0x28;            // MSSP1 encendido en I2C maestro
    SSP1CON2 = 0x00;
    SSP1ADD  = 159;             // 64 MHz entre 4 por 160 da 100 kHz
}

// Espera que termine la condicion o el byte en curso con limite de tiempo
static void I2C1_Wait(void) {
    uint16_t guard = 2000;
    while (((SSP1CON2 & 0x1F) || (SSP1STATbits.R_nW)) && (--guard > 0));
}

static bool ToF_WriteReg(uint8_t reg, uint8_t val) {
    I2C1_Wait(); SSP1CON2bits.SEN = 1;                      // Inicio
    I2C1_Wait(); SSP1BUF = (uint8_t)(TOF_I2C_ADDR << 1);    // Direccion en escritura
    I2C1_Wait(); if (SSP1CON2bits.ACKSTAT) { SSP1CON2bits.PEN = 1; return false; }
    SSP1BUF = reg;                                          // Registro
    I2C1_Wait(); SSP1BUF = val;                             // Dato
    I2C1_Wait(); SSP1CON2bits.PEN = 1;                      // Parada
    return true;
}

static bool ToF_ReadReg16(uint8_t reg, uint16_t *out) {
    uint8_t hi = 0, lo = 0;
    I2C1_Wait(); SSP1CON2bits.SEN = 1;                              // Inicio
    I2C1_Wait(); SSP1BUF = (uint8_t)(TOF_I2C_ADDR << 1);            // Direccion en escritura
    I2C1_Wait(); if (SSP1CON2bits.ACKSTAT) { SSP1CON2bits.PEN = 1; return false; }
    SSP1BUF = reg;                                                  // Registro a leer
    I2C1_Wait(); SSP1CON2bits.RSEN = 1;                             // Reinicio
    I2C1_Wait(); SSP1BUF = (uint8_t)((TOF_I2C_ADDR << 1) | 0x01);   // Direccion en lectura
    I2C1_Wait(); SSP1CON2bits.RCEN = 1;                             // Recibe byte alto
    I2C1_Wait(); hi = SSP1BUF;
    SSP1CON2bits.ACKDT = 0; SSP1CON2bits.ACKEN = 1;                 // ACK para seguir leyendo
    I2C1_Wait(); SSP1CON2bits.RCEN = 1;                             // Recibe byte bajo
    I2C1_Wait(); lo = SSP1BUF;
    SSP1CON2bits.ACKDT = 1; SSP1CON2bits.ACKEN = 1;                 // NACK al ultimo byte
    I2C1_Wait(); SSP1CON2bits.PEN = 1;                              // Parada

    *out = (uint16_t)(((uint16_t)hi << 8) | lo);
    return true;
}

uint16_t ToF_LeerDistanciaCm(bool *ok) {
    uint16_t mm = 0;
    // Medicion unica escribiendo 0x01 en SYSRANGE_START registro 0x00
    if (!ToF_WriteReg(0x00, 0x01)) {
        *ok = false;
        return 999;
    }
    __delay_ms(25);                 // Tiempo de medicion
    // Distancia en mm desde RESULT_RANGE_STATUS mas 10 registro 0x1E
    if (!ToF_ReadReg16(0x1E, &mm)) {
        *ok = false;
        return 999;
    }
    ToF_WriteReg(0x0B, 0x01);       // Limpia la interrupcion en SYSTEM_INTERRUPT_CLEAR
    *ok = true;
    uint16_t cm = mm / 10U;
    if (cm == 0 || cm > TOF_RANGO_MAX_CM) {
        return 999;                 // Sin obstaculo dentro de 1 m
    }
    return cm;
}