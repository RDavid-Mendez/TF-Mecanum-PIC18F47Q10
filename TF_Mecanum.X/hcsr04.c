#include "hcsr04.h"

void HCSR04_Init(void) {
    US_F_TRIG_TRIS = 0; US_F_ECHO_TRIS = 1;     // Frontal TRIG salida ECHO entrada
    US_I_TRIG_TRIS = 0; US_I_ECHO_TRIS = 1;     // Izquierdo TRIG salida ECHO entrada
    US_D_TRIG_TRIS = 0; US_D_ECHO_TRIS = 1;     // Derecho TRIG salida ECHO entrada
    US_F_TRIG_LAT = 0; US_I_TRIG_LAT = 0; US_D_TRIG_LAT = 0;

    INLVLCbits.INLVLC6 = 0;     // ECHO frontal con umbral TTL para leer 3.3 V
    INLVLAbits.INLVLA6 = 0;     // ECHO izquierdo con umbral TTL
    INLVLAbits.INLVLA5 = 0;     // ECHO derecho con umbral TTL

    T1CLK  = 0x01;      // Timer1 con reloj Fosc sobre 4 de 16 MHz
    T1GCON = 0x00;      // Sin compuerta
    T1CON  = 0x32;      // Prescaler 1 a 8 da 0.5 us por cuenta con lectura de 16 bits y apagado
}

static uint8_t Leer_Echo(uint8_t canal) {
    if (canal == US_FRENTE)    return US_F_ECHO_PORT;
    if (canal == US_IZQUIERDA) return US_I_ECHO_PORT;
    return US_D_ECHO_PORT;
}

uint16_t HC_SR04_MedirCm(uint8_t canal) {
    uint16_t timeout = 25000;   // Espera maxima del flanco de subida

    // Pulso de disparo de 10 us en TRIG
    if (canal == US_FRENTE)         { US_F_TRIG_LAT = 1; __delay_us(10); US_F_TRIG_LAT = 0; }
    else if (canal == US_IZQUIERDA) { US_I_TRIG_LAT = 1; __delay_us(10); US_I_TRIG_LAT = 0; }
    else                            { US_D_TRIG_LAT = 1; __delay_us(10); US_D_TRIG_LAT = 0; }

    // Espera que ECHO suba
    while (timeout > 0) {
        if (Leer_Echo(canal)) break;
        __delay_us(1);
        timeout--;
    }
    if (timeout == 0) return 999;

    // Mide el ancho del pulso ECHO con Timer1
    TMR1H = 0;
    TMR1L = 0;
    T1CONbits.ON = 1;
    while (TMR1 < 50000U) {     // 50000 cuentas son 25 ms o 4 m
        if (!Leer_Echo(canal)) break;
    }
    T1CONbits.ON = 0;

    uint16_t cuentas = TMR1;
    if (cuentas < 232U || cuentas >= 50000U) return 999;   // Fuera de 2 cm a 4 m
    return (uint16_t)(cuentas / 116U);  // 58 us por cm equivalen a 116 cuentas de 0.5 us
}
