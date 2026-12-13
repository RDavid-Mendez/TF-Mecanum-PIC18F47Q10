#include "cabecera.h"

// Variables de la maquina de estados
static EstadoRobot_t estado_actual = ST_INICIO;
static CausaParada_t causa_parada  = CAUSA_NINGUNA;
static LadoPreferido_t lado_preferido = LADO_IZQUIERDA;    // Alterna el lado si ambos estan libres
static bool intento_izq_fallido = false;
static uint32_t t_inicio_estado = 0;

// Retardo largo que reinicia el perro guardian cada 100 ms
static void Espera_ms_WDT(uint16_t ms) {
    while (ms >= 100U) {
        CLRWDT();
        __delay_ms(100);
        ms -= 100U;
    }
    while (ms > 0U) {
        __delay_ms(1);
        ms--;
    }
    CLRWDT();
}

static void Hardware_Init(void) {
    ANSELA = 0x00;      // Puertos A a E como digitales
    ANSELB = 0x00;
    ANSELC = 0x00;
    ANSELD = 0x00;
    ANSELE = 0x00;

    Motores_Init();     // Salidas de los dos TB6612FNG
    HCSR04_Init();      // Ultrasonicos y Timer1
    IR_Init();          // Infrarrojos de piso

    LED0_TRIS = 0;
    LED0 = 1;           // LED0 apagado
    Motores_Parar();

    Temporizador_Init();    // Timer0 cada 100 us
    VL53L0X_Init();         // MSSP1 en I2C para el ToF
    LCD_Init();             // LCD por I2C de software
}

void main(void) {
    Hardware_Init();
    CLRWDT();
    LCD_Fila(0, "MECANUM PIC18");
    LCD_Fila(1, "CALIBRANDO...");
    Espera_ms_WDT(600);

    estado_actual = ST_AVANCE;
    uint32_t ultimo_lcd_ms = 0;

    while (1) {
        CLRWDT();       // Reinicia el perro guardian

        // Prioridad 1 vigilancia de suelo con los 3 infrarrojos
        if (!Suelo_Seguro()) {
            Motores_Parar();
            estado_actual = ST_PARADA;
            causa_parada  = CAUSA_SUELO;
            LED0 = 0;
            LCD_Actualizar(estado_actual, causa_parada, 999, 999, 999);
            __delay_ms(100);
            continue;
        }

        // Prioridad 2 lectura del ToF frontal y de los 3 ultrasonicos
        bool tof_ok = false;
        uint16_t d_tof    = ToF_LeerDistanciaCm(&tof_ok);
        uint16_t d_us_f   = HC_SR04_MedirCm(US_FRENTE);
        uint16_t d_us_izq = HC_SR04_MedirCm(US_IZQUIERDA);
        uint16_t d_us_der = HC_SR04_MedirCm(US_DERECHA);

        // Distancia frontal igual a la menor entre ToF y ultrasonico frontal
        uint16_t d_frente = (d_tof < d_us_f) ? d_tof : d_us_f;

        // Maquina de estados de avance y evasion lateral
        switch (estado_actual) {
            case ST_AVANCE:
                LED0 = 1;
                intento_izq_fallido = false;
                if (d_frente <= DIST_PARADA_FRENTE_CM) {
                    Motores_Parar();
                    estado_actual = ST_EVALUACION;
                } else if (d_frente < DIST_PRECAUCION_CM) {
                    estado_actual = ST_PRECAUCION;
                    Mecanum_Adelante(PWM_PRECAUCION);
                } else {
                    Mecanum_Adelante(PWM_AVANCE_NORMAL);
                }
                break;

            case ST_PRECAUCION:
                if (d_frente <= DIST_PARADA_FRENTE_CM) {
                    Motores_Parar();
                    estado_actual = ST_EVALUACION;
                } else if (d_frente >= DIST_PRECAUCION_CM) {
                    estado_actual = ST_AVANCE;
                    Mecanum_Adelante(PWM_AVANCE_NORMAL);
                } else {
                    Mecanum_Adelante(PWM_PRECAUCION);
                }
                break;

            case ST_EVALUACION:
                Motores_Parar();
                // Elige el lado libre y alterna si ambos estan libres
                if (d_us_izq > DIST_LATERAL_LIBRE_CM && d_us_der > DIST_LATERAL_LIBRE_CM) {
                    if (lado_preferido == LADO_IZQUIERDA) {
                        estado_actual = ST_DESVIO_IZQ;
                        lado_preferido = LADO_DERECHA;
                    } else {
                        estado_actual = ST_DESVIO_DER;
                        lado_preferido = LADO_IZQUIERDA;
                    }
                    t_inicio_estado = Temporizador_Millis();
                } else if (d_us_izq > DIST_LATERAL_LIBRE_CM) {
                    estado_actual = ST_DESVIO_IZQ;
                    t_inicio_estado = Temporizador_Millis();
                } else if (d_us_der > DIST_LATERAL_LIBRE_CM) {
                    estado_actual = ST_DESVIO_DER;
                    t_inicio_estado = Temporizador_Millis();
                } else {
                    estado_actual = ST_PARADA;
                    causa_parada  = CAUSA_BLOQUEO_TOTAL;
                }
                break;

            case ST_DESVIO_IZQ:
                // Si aparece un objeto a la izquierda intenta por la derecha
                if (d_us_izq <= DIST_LATERAL_CERCA_CM) {
                    Motores_Parar();
                    __delay_ms(120);
                    if (d_us_der > DIST_LATERAL_LIBRE_CM) {
                        intento_izq_fallido = true;
                        estado_actual = ST_DESVIO_DER;
                        t_inicio_estado = Temporizador_Millis();
                    } else {
                        estado_actual = ST_PARADA;
                        causa_parada  = CAUSA_CERCA_LATERAL;
                    }
                } else {
                    Mecanum_LateralIzquierda(PWM_DESVIO_LATERAL);
                    // Vuelve a avanzar cuando el frente esta libre y paso el tiempo de rebase
                    if (d_frente > DIST_PRECAUCION_CM &&
                        (Temporizador_Millis() - t_inicio_estado) >= TIEMPO_REBASE_MS) {
                        Motores_Parar();
                        __delay_ms(100);
                        estado_actual = ST_AVANCE;
                    }
                }
                break;

            case ST_DESVIO_DER:
                // Si aparece un objeto a la derecha intenta por la izquierda una sola vez
                if (d_us_der <= DIST_LATERAL_CERCA_CM) {
                    Motores_Parar();
                    __delay_ms(120);
                    if (!intento_izq_fallido && d_us_izq > DIST_LATERAL_LIBRE_CM) {
                        estado_actual = ST_DESVIO_IZQ;
                        t_inicio_estado = Temporizador_Millis();
                    } else {
                        estado_actual = ST_PARADA;
                        causa_parada  = CAUSA_CERCA_LATERAL;
                    }
                } else {
                    Mecanum_LateralDerecha(PWM_DESVIO_LATERAL);
                    // Vuelve a avanzar cuando el frente esta libre y paso el tiempo de rebase
                    if (d_frente > DIST_PRECAUCION_CM &&
                        (Temporizador_Millis() - t_inicio_estado) >= TIEMPO_REBASE_MS) {
                        Motores_Parar();
                        __delay_ms(100);
                        estado_actual = ST_AVANCE;
                    }
                }
                break;

            case ST_PARADA:
            default:
                Motores_Parar();
                LED0 = 0;
                // Rearme automatico cuando el suelo es seguro y el entorno se despeja
                if (Suelo_Seguro() && d_frente > DIST_PRECAUCION_CM &&
                    d_us_izq > DIST_LATERAL_CERCA_CM && d_us_der > DIST_LATERAL_CERCA_CM) {
                    Espera_ms_WDT(500);
                    causa_parada  = CAUSA_NINGUNA;
                    estado_actual = ST_AVANCE;
                }
                break;
        }

        // Refresca la LCD cada 200 ms
        uint32_t ahora = Temporizador_Millis();
        if ((ahora - ultimo_lcd_ms) >= 200U) {
            ultimo_lcd_ms = ahora;
            LCD_Actualizar(estado_actual, causa_parada, d_frente, d_us_izq, d_us_der);
        }
    }
}
