/*
Realizar una solucion programable la cual represente una secuencia normal de un motor paso a paso. 
Cuando el motor este en 0 grados, debera estar encendido un led rojo, si el motor esta a su capacidad 
maxima de grados de giro, se prendera un led verde y se prendera un led azul cuando el motor este 
recorriendo de 0 grados a su maxima capacidad o al revez. 
-1 paso son 1,8 grados
-Utilizar las funciones motor_init() y motor(int grados)
*/
#ifndef LIBRERIA_H
#define LIRERIA_H
void motor_Init();
void motor (int grados);
#endif