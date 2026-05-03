#include <xc.h>
#include <stdio.h>

// Configuración para PIC16F628A
#pragma config FOSC = INTOSCIO  // Oscilador interno
#pragma config WDTE = OFF       // Watchdog off
#pragma config PWRTE = ON       // Power-up Timer on
#pragma config MCLRE = ON       // Master Clear on
#pragma config BOREN = OFF      // Brown-out Reset off
#pragma config LVP = OFF        // Low Voltage Programming off

#define _XTAL_FREQ 4000000      // El 16F628A suele ir a 4MHz interno
#define RS RA2
#define EN RA3

unsigned char const tabla_mhz[18] = {
    0x2E, 0x5C, 0xB8, 0x71, 0xE3, 0xC7, 0x8E, 0x1D, 0x3B, 
    0x76, 0xEC, 0xD8, 0xB0, 0x61, 0xC2, 0x85, 0x0B, 0x17
};

int indice = 0;
unsigned char ultimo_A;

// --- FUNCIONES LCD (4 BITS) ---
void Lcd_Pulse() {
    EN = 1; __delay_us(40); EN = 0; __delay_us(40);
}

void Lcd_Cmd(unsigned char cmd) {
    RS = 0;
    PORTB = (PORTB & 0xF0) | (cmd >> 4);   // Parte alta
    Lcd_Pulse();
    PORTB = (PORTB & 0xF0) | (cmd & 0x0F); // Parte baja
    Lcd_Pulse();
    __delay_ms(2);
}

void Lcd_Chr(char dat) {
    RS = 1;
    PORTB = (PORTB & 0xF0) | (dat >> 4);
    Lcd_Pulse();
    PORTB = (PORTB & 0xF0) | (dat & 0x0F);
    Lcd_Pulse();
}

void Lcd_Init() {
    CMCON = 0x07;    // APAGA COMPARADORES (Línea crítica en el 16F628A)
    TRISB = 0x00;    // Todo salida
    TRISA = 0x03;    // RA0 y RA1 entradas
    __delay_ms(20);
    Lcd_Cmd(0x02);   // Modo 4 bits
    Lcd_Cmd(0x28);   // 2 líneas, 5x7
    Lcd_Cmd(0x0C);   // Display ON
    Lcd_Cmd(0x01);   // Clear
}

void Actualizar() {
    char buf[10];
    Lcd_Cmd(0x80);
    sprintf(buf, "F:%dMHz", 118 + indice);
    for(int i=0; buf[i]!='\0'; i++) Lcd_Chr(buf[i]);
    
    // Aquí el PORTB queda con el valor de la frecuencia para los 93H00
    PORTB = tabla_mhz[indice];
}

void main() {
    Lcd_Init();
    ultimo_A = RA0;
    Actualizar();
    
    while(1) {
        if (RA0 != ultimo_A) {
            if (RA1 != RA0) {
                if (indice < 17) indice++;
            } else {
                if (indice > 0) indice--;
            }
            Actualizar();
            __delay_ms(5); // Debounce simple para encoder
        }
        ultimo_A = RA0;
    }
}
