//Diseñar una solucion programable la cual al presionar un pulsador sume 1 de 0 al 9.
//Debe ser mostrado en un display 7 segmentos, al llegar a 9 debe resetearse a 0.
#ifndef LIBRERIA_H
#define LIBRERIA_H
void display_Init(int pin1, int pin2, int pin3, int pin4, int pin5, int pin6, int pin7, int boton);
void display(int pin1, int pin2, int pin3, int pin4, int pin5, int pin6, int pin7, int num);
#endif