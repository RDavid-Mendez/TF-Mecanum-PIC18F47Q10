# TF Mecanum PIC18F47Q10

Librerías en C de la unidad móvil con ruedas mecanum que evade obstáculos, desarrollada para el curso Microcontroladores (1AEL0256), sección 8521, Universidad Peruana de Ciencias Aplicadas, 2026-2.

Autores: Francisco Vicente Peña Teran, Reick David Méndez Plasido, Dayana Roxana Nuñez Capristano y Marco Antonio Zelada Angulo.
Docente: Kalun José Lau Gan.

## Herramientas

- Microcontrolador: PIC18F47Q10 en placa Curiosity Nano (DM182029)
- IDE: MPLAB X IDE v6.35
- Compilador: MPLAB XC8 v3.10
- Oscilador: HFINTOSC a 64 MHz

## Librerías

| Archivo | Función |
| --- | --- |
| `cabecera.h` | Bits de configuración, umbrales de distancia y ciclos de trabajo PWM |
| `sistema.h` | Frecuencia del oscilador, mapa de pines y tipos de la máquina de estados |
| `temporizador.h` / `temporizador.c` | Timer0 cada 100 µs, base de tiempo de 1 ms e interrupción |
| `motores.h` / `motores.c` | PWM por software de 1 kHz y cinemática mecanum con dos TB6612FNG |
| `hcsr04.h` / `hcsr04.c` | Medición de distancia con tres HC-SR04 usando Timer1 |
| `vl53l0x.h` / `vl53l0x.c` | Distancia láser con VL53L0X por MSSP1 en modo I2C |
| `infrarrojo.h` / `infrarrojo.c` | Detección de suelo con tres sensores infrarrojos FC-51 |
| `lcd_i2c.h` / `lcd_i2c.c` | Pantalla LCD 16x2 con PCF8574 por I2C de software |
| `main.c` | Inicialización y máquina de estados de avance y evasión lateral |

## Conexiones

| Bloque | Señal | Pin |
| --- | --- | --- |
| Driver derecho canal A (DD) | PWMA / AIN1 / AIN2 | RC2 / RB1 / RB2 |
| Driver derecho canal B (TD) | PWMB / BIN1 / BIN2 | RB3 / RD4 / RB0 |
| Driver izquierdo canal A (DI) | PWMA / AIN1 / AIN2 | RC7 / RD1 / RD0 |
| Driver izquierdo canal B (TI) | PWMB / BIN1 / BIN2 | RB4 / RD2 / RD3 |
| HC-SR04 frontal | TRIG / ECHO | RC5 / RC6 |
| HC-SR04 izquierdo | TRIG / ECHO | RA7 / RA6 |
| HC-SR04 derecho | TRIG / ECHO | RA4 / RA5 |
| Infrarrojos de piso | Frontal / izquierdo / derecho | RB5 / RD6 / RD7 |
| VL53L0X | SCL / SDA | RC3 / RC4 |
| LCD 16x2 I2C | SCL / SDA | RA2 / RA3 |

Las salidas ECHO de los HC-SR04 usan un divisor de 1 kΩ y 2 kΩ. La Curiosity Nano se alimenta por VTG con VOFF unido a GND.

## Uso

1. Abrir la carpeta `TF_Mecanum.X` en MPLAB X IDE.
2. Seleccionar el compilador XC8 y el dispositivo PIC18F47Q10.
3. Ejecutar Clean and Build y cargar el archivo `.hex` en la Curiosity Nano.
