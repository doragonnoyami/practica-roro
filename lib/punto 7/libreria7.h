/*
En Castelar se está implementando una nueva funcionalidad dentro de los estacionamientos haciéndolos más inteligente. 
Se colocarán sensores infrarrojos en las entradas y salidas para detectar el ingreso y egreso de vehículos. 
Un teclado matricial permite configurar la capacidad máxima y tres pulsadores el modo de operación: normal, restringido y libre. 
    En modo normal se permite la entrada hasta llegar a la capacidad configurada.
    En restringido se bloquea el ingreso aunque haya lugar.
    En libre no se cuentan los vehículos. 
Se debe hacer una librería con las siguientes funciones:
    estInit(); estModo(char modo);
Se deberá realizar una solución programable para implementar esta nueva funcionalidad. 
Además se deberá poner dos leds (PB7->verde y PB8->rojo) a modo de semáforo. 
*/
#ifndef LIBRERIA_H
#define LIBRERIA_H
void est_Init();
void estModo(char modo);
#endif