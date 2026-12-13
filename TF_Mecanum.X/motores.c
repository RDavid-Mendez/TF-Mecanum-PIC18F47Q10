#include "motores.h"

// Ciclo de trabajo de cada rueda de 0 a 100
static volatile uint8_t duty_di = 0;    // Delantera izquierda
static volatile uint8_t duty_dd = 0;    // Delantera derecha
static volatile uint8_t duty_ti = 0;    // Trasera izquierda
static volatile uint8_t duty_td = 0;    // Trasera derecha

void Motores_Init(void) {
    DD_PWM_TRIS = 0; DD_IN1_TRIS = 0; DD_IN2_TRIS = 0;  // Driver derecho canal A
    TD_PWM_TRIS = 0; TD_IN1_TRIS = 0; TD_IN2_TRIS = 0;  // Driver derecho canal B
    DI_PWM_TRIS = 0; DI_IN1_TRIS = 0; DI_IN2_TRIS = 0;  // Driver izquierdo canal A
    TI_PWM_TRIS = 0; TI_IN1_TRIS = 0; TI_IN2_TRIS = 0;  // Driver izquierdo canal B
}

// Compara cada ciclo con el paso actual y forma un PWM de 1 kHz con 10 niveles
void Motores_PWM_Tick(uint8_t tick) {
    uint8_t umbral = (uint8_t)(tick * 10U);
    DI_PWM_LAT = (duty_di > umbral) ? 1 : 0;
    DD_PWM_LAT = (duty_dd > umbral) ? 1 : 0;
    TI_PWM_LAT = (duty_ti > umbral) ? 1 : 0;
    TD_PWM_LAT = (duty_td > umbral) ? 1 : 0;
}

void Motores_Parar(void) {
    duty_di = 0; duty_dd = 0; duty_ti = 0; duty_td = 0;
    DI_IN1_LAT = 0; DI_IN2_LAT = 0;     // IN1 e IN2 en cero dejan el motor libre
    DD_IN1_LAT = 0; DD_IN2_LAT = 0;
    TI_IN1_LAT = 0; TI_IN2_LAT = 0;
    TD_IN1_LAT = 0; TD_IN2_LAT = 0;
}

// Sentido de cada rueda con dir positivo adelante y negativo atras
static void Rueda_DI(int8_t dir, uint8_t duty) {
    if (dir > 0)      { DI_IN1_LAT = 1; DI_IN2_LAT = 0; duty_di = duty; }
    else if (dir < 0) { DI_IN1_LAT = 0; DI_IN2_LAT = 1; duty_di = duty; }
    else              { DI_IN1_LAT = 0; DI_IN2_LAT = 0; duty_di = 0;    }
}

static void Rueda_DD(int8_t dir, uint8_t duty) {
    if (dir > 0)      { DD_IN1_LAT = 1; DD_IN2_LAT = 0; duty_dd = duty; }
    else if (dir < 0) { DD_IN1_LAT = 0; DD_IN2_LAT = 1; duty_dd = duty; }
    else              { DD_IN1_LAT = 0; DD_IN2_LAT = 0; duty_dd = 0;    }
}

static void Rueda_TI(int8_t dir, uint8_t duty) {
    if (dir > 0)      { TI_IN1_LAT = 1; TI_IN2_LAT = 0; duty_ti = duty; }
    else if (dir < 0) { TI_IN1_LAT = 0; TI_IN2_LAT = 1; duty_ti = duty; }
    else              { TI_IN1_LAT = 0; TI_IN2_LAT = 0; duty_ti = 0;    }
}

static void Rueda_TD(int8_t dir, uint8_t duty) {
    if (dir > 0)      { TD_IN1_LAT = 1; TD_IN2_LAT = 0; duty_td = duty; }
    else if (dir < 0) { TD_IN1_LAT = 0; TD_IN2_LAT = 1; duty_td = duty; }
    else              { TD_IN1_LAT = 0; TD_IN2_LAT = 0; duty_td = 0;    }
}

// Avance con las 4 ruedas hacia adelante
void Mecanum_Adelante(uint8_t duty) {
    Rueda_DI(+1, duty);
    Rueda_DD(+1, duty);
    Rueda_TI(+1, duty);
    Rueda_TD(+1, duty);
}

// Izquierda con DI atras DD adelante TI adelante TD atras
void Mecanum_LateralIzquierda(uint8_t duty) {
    Rueda_DI(-1, duty);
    Rueda_DD(+1, duty);
    Rueda_TI(+1, duty);
    Rueda_TD(-1, duty);
}

// Derecha con DI adelante DD atras TI atras TD adelante
void Mecanum_LateralDerecha(uint8_t duty) {
    Rueda_DI(+1, duty);
    Rueda_DD(-1, duty);
    Rueda_TI(-1, duty);
    Rueda_TD(+1, duty);
}
