#ifndef SISTEMA_H
#define SISTEMA_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

#define _XTAL_FREQ 64000000UL           // Frecuencia del oscilador para los retardos

// Mapa de pines del PIC18F47Q10 Curiosity Nano

// Driver TB6612FNG derecho canal A rueda delantera derecha
#define DD_PWM_TRIS   TRISCbits.TRISC2
#define DD_PWM_LAT    LATCbits.LATC2
#define DD_IN1_TRIS   TRISBbits.TRISB1
#define DD_IN1_LAT    LATBbits.LATB1
#define DD_IN2_TRIS   TRISBbits.TRISB2
#define DD_IN2_LAT    LATBbits.LATB2

// Driver TB6612FNG derecho canal B rueda trasera derecha
#define TD_PWM_TRIS   TRISBbits.TRISB3
#define TD_PWM_LAT    LATBbits.LATB3
#define TD_IN1_TRIS   TRISDbits.TRISD4
#define TD_IN1_LAT    LATDbits.LATD4
#define TD_IN2_TRIS   TRISBbits.TRISB0
#define TD_IN2_LAT    LATBbits.LATB0

// Driver TB6612FNG izquierdo canal A rueda delantera izquierda
#define DI_PWM_TRIS   TRISCbits.TRISC7
#define DI_PWM_LAT    LATCbits.LATC7
#define DI_IN1_TRIS   TRISDbits.TRISD1
#define DI_IN1_LAT    LATDbits.LATD1
#define DI_IN2_TRIS   TRISDbits.TRISD0
#define DI_IN2_LAT    LATDbits.LATD0

// Driver TB6612FNG izquierdo canal B rueda trasera izquierda
#define TI_PWM_TRIS   TRISBbits.TRISB4
#define TI_PWM_LAT    LATBbits.LATB4
#define TI_IN1_TRIS   TRISDbits.TRISD2
#define TI_IN1_LAT    LATDbits.LATD2
#define TI_IN2_TRIS   TRISDbits.TRISD3
#define TI_IN2_LAT    LATDbits.LATD3

// Sensores ultrasonicos HC SR04 con ECHO por divisor de 1k y 2k
#define US_F_TRIG_TRIS TRISCbits.TRISC5
#define US_F_TRIG_LAT  LATCbits.LATC5
#define US_F_ECHO_TRIS TRISCbits.TRISC6
#define US_F_ECHO_PORT PORTCbits.RC6

#define US_I_TRIG_TRIS TRISAbits.TRISA7
#define US_I_TRIG_LAT  LATAbits.LATA7
#define US_I_ECHO_TRIS TRISAbits.TRISA6
#define US_I_ECHO_PORT PORTAbits.RA6

#define US_D_TRIG_TRIS TRISAbits.TRISA4
#define US_D_TRIG_LAT  LATAbits.LATA4
#define US_D_ECHO_TRIS TRISAbits.TRISA5
#define US_D_ECHO_PORT PORTAbits.RA5

// Sensores infrarrojos de piso con salida 0 cuando hay suelo
#define IR_F_TRIS      TRISBbits.TRISB5
#define IR_F_PORT      PORTBbits.RB5

#define IR_I_TRIS      TRISDbits.TRISD6
#define IR_I_PORT      PORTDbits.RD6

#define IR_D_TRIS      TRISDbits.TRISD7
#define IR_D_PORT      PORTDbits.RD7

// Sensor laser ToF VL53L0X por MSSP1 en RC3 SCL y RC4 SDA

// Pantalla LCD 16x2 por I2C de software en RA2 SCL y RA3 SDA
#define LCD_SCL_TRIS   TRISAbits.TRISA2
#define LCD_SCL_LAT    LATAbits.LATA2
#define LCD_SDA_TRIS   TRISAbits.TRISA3
#define LCD_SDA_LAT    LATAbits.LATA3
#define LCD_SDA_PORT   PORTAbits.RA3

// LED0 de la Curiosity Nano activo en bajo
#define LED0_TRIS      TRISEbits.TRISE0
#define LED0_LAT       LATEbits.LATE0
#define LED0           LATEbits.LATE0

// Tipos de la maquina de estados
typedef enum {
    ST_INICIO = 0,
    ST_AVANCE,
    ST_PRECAUCION,
    ST_EVALUACION,
    ST_DESVIO_IZQ,
    ST_DESVIO_DER,
    ST_PARADA
} EstadoRobot_t;

typedef enum {
    CAUSA_NINGUNA = 0,
    CAUSA_SUELO,
    CAUSA_BLOQUEO_TOTAL,
    CAUSA_CERCA_LATERAL,
    CAUSA_FALLO_SENSOR
} CausaParada_t;

typedef enum {
    LADO_NINGUNO = 0,
    LADO_IZQUIERDA,
    LADO_DERECHA
} LadoPreferido_t;

#endif