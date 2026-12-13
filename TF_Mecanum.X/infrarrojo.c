#include "infrarrojo.h"

void IR_Init(void) {
    IR_F_TRIS = 1;      // Infrarrojo frontal en RB5
    IR_I_TRIS = 1;      // Infrarrojo izquierdo en RD6
    IR_D_TRIS = 1;      // Infrarrojo derecho en RD7
}

// Salida del FC 51 en 0 con superficie y en 1 con borde o vacio
bool Suelo_Seguro(void) {
    if (IR_F_PORT == 1) return false;
    if (IR_I_PORT == 1) return false;
    if (IR_D_PORT == 1) return false;
    return true;
}
