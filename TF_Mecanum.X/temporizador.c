#include "temporizador.h"
#include "motores.h"

static volatile uint32_t sys_ms = 0;    // Contador de milisegundos
static volatile uint8_t pwm_tick = 0;   // Paso del PWM de 0 a 9

// Interrupcion del Timer0 cada 100 us
// Fosc 64 MHz sobre 4 da 16 MHz y con prescaler 1 a 8 da 2 MHz
// 200 cuentas de 0.5 us forman 100 us y 10 pasos forman 1 ms
void __interrupt() ISR_Principal(void) {
    if (PIR0bits.TMR0IF) {
        PIR0bits.TMR0IF = 0;            // Limpia la bandera del Timer0

        pwm_tick++;
        if (pwm_tick >= 10U) {          // Cada 10 pasos suma 1 ms
            pwm_tick = 0;
            sys_ms++;
        }
        Motores_PWM_Tick(pwm_tick);     // Actualiza las 4 salidas PWM
    }
}

void Temporizador_Init(void) {
    T0CON1 = 0x43;      // Timer0 con Fosc sobre 4 sincrono y prescaler 1 a 8
    TMR0H  = 199;       // Periodo de 200 cuentas en modo 8 bits
    TMR0L  = 0;         // Contador en cero
    T0CON0 = 0x80;      // Timer0 encendido en modo 8 bits sin postscaler
    PIR0bits.TMR0IF = 0;
    PIE0bits.TMR0IE = 1;    // Habilita la interrupcion del Timer0
    INTCONbits.PEIE = 1;    // Habilita interrupciones de perifericos
    INTCONbits.GIE  = 1;    // Habilita interrupciones globales
}

uint32_t Temporizador_Millis(void) {
    uint32_t t;
    INTCONbits.GIE = 0;     // Pausa interrupciones para leer los 32 bits completos
    t = sys_ms;
    INTCONbits.GIE = 1;
    return t;
}
