#ifndef CABECERA_H
#define CABECERA_H

// Bits de configuracion del PIC18F47Q10
#pragma config FEXTOSC = OFF            // Sin oscilador externo
#pragma config RSTOSC = HFINTOSC_64MHZ  // Arranca con el oscilador interno a 64 MHz
#pragma config CLKOUTEN = OFF           // Sin salida de reloj en RA6
#pragma config CSWEN = ON               // Permite cambiar el reloj por software
#pragma config FCMEN = OFF              // Monitor de falla de reloj apagado
#pragma config MCLRE = EXTMCLR          // Pin MCLR como reinicio externo
#pragma config PWRTE = OFF              // Temporizador de encendido apagado
#pragma config LPBOREN = OFF            // Brown out de bajo consumo apagado
#pragma config BOREN = SBORDIS          // Brown out siempre activo
#pragma config WDTE = ON                // Perro guardian activo
#pragma config WDTCPS = WDTCPS_9        // Periodo del perro guardian de 512 ms aprox
#pragma config LVP = ON                 // Programacion en bajo voltaje activa

// Librerias del proyecto
#include "sistema.h"
#include "temporizador.h"
#include "motores.h"
#include "hcsr04.h"
#include "vl53l0x.h"
#include "infrarrojo.h"
#include "lcd_i2c.h"

// Umbrales de distancia en cm segun la geometria del chasis
#define DIST_PRECAUCION_CM       40U    // Reduce la velocidad bajo 40 cm
#define DIST_PARADA_FRENTE_CM    20U    // Se detiene a 20 cm antes de evadir
#define DIST_LATERAL_LIBRE_CM    25U    // Espacio lateral minimo para desviarse
#define DIST_LATERAL_CERCA_CM    20U    // Alerta lateral durante la traslacion
#define DIST_LATERAL_CRITICA_CM  10U    // Freno inmediato por cercania lateral
#define TIEMPO_REBASE_MS        850U    // Tiempo de traslacion para rebasar el obstaculo

// Ciclos de trabajo PWM en porcentaje
#define PWM_AVANCE_NORMAL        70U    // Avance normal
#define PWM_PRECAUCION           42U    // Avance lento en precaucion
#define PWM_DESVIO_LATERAL       55U    // Traslacion lateral

#endif