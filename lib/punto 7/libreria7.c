/*
En Castelar se está implementando una nueva funcionalidad dentro de los estacionamientos haciéndolos más inteligente. 
Se colocarán sensores infrarrojos en las entradas y salidas para detectar el ingreso y egreso de vehículos. 
Un teclado matricial permite configurar la capacidad máxima y tres pulsadores el modo de operación: normal, restringido y libre. 
    En modo normal se permite la entrada hasta llegar a la capacidad configurada.
    En restringido se bloquea el ingreso aunque haya lugar.
    En libre no se cuentan los vehículos. 
Se debe hacer una librería con las siguientes funciones:
    est_Init(); estModo(char modo);
Se deberá realizar una solución programable para implementar esta nueva funcionalidad. 
Además se deberá poner dos leds (PB7->verde y PB8->rojo) a modo de semáforo. 
*/
#include "libreria7.h"
#include "stm32f103xb.h"
#include "string.h"
#include "stdbool.h"
int i=0,j=0;
int sensores [2] = {0,1};
int leds [2] = {7,8}; //7 verde y 8 rojo
int filas [4] = {4,5,6,7};
int columnas [4] = {0,1,2,3};
int botones [3] = {2,3,4};
int autos=0;
int aux [3];
int capacidad=0;
int estados [4][4] = {
    {0,1,2,0},
    {3,4,5,0},
    {6,7,8,0},
    {0,9,0,0}
};

void est_Init (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
    for(i=0;i<4;i++){
        GPIOA -> CRL &=~ (0xF<<(filas[i])*4);
        GPIOA -> CRL &=~ (0xF<<(columnas[i])*4);
        GPIOA -> CRL |= (0b0001<<(filas[i])*4);
        GPIOA -> CRL |= (0b1000<<(columnas[i])*4);
        GPIOA -> BSRR |= (1<<(filas[i]));
        GPIOA -> BSRR |= (1<<(columnas[i]));
    }
    for (i=0;i<3;i++){
        GPIOB -> CRL &=~ (0xF<<(botones[i])*4);
        GPIOB -> CRL |= (0b0100<<(botones[i])*4);
    }
    GPIOB -> CRL &=~ (0xF<<(leds[0])*4);
    GPIOB -> CRH &=~ (0xF<<((leds[1])%8)*4);
    GPIOB -> CRL |= (0b0001<<(leds[0])*4);
    GPIOB -> CRH |= (0b0001<<((leds[1])%8)*4);
    for(i=0;i<2;i++){
        GPIOB -> CRL &=~ (0xF<<(sensores[i])*4);
        GPIOB -> CRL |= (0b0100<<(sensores[i])*4);
    }
}
void estModo (char modo){
    if (modo == 'n'){
        for(i=0;i<4;i++){
            GPIOA -> BSRR |= (1<<(filas[i])+16);
            for(j=0;j<4;j++){
                int aux1 = GPIOA -> IDR |= (1<<(columnas[j]));
                if(aux){
                    GPIOA -> BSRR |= (1<<(aux[j]));
                }
                else if(!aux1){
                    GPIOA -> BSRR |= (1<<(aux[j]));
                }
            }
        }
        capacidad = aux[0]*100+aux[1]*10+aux[2];
        if(sensores[0]){
            autos+=1;
        }
        if(sensores[1]){
            autos-=1;
        }
        if(autos>=capacidad){
            GPIOB -> BSRR |= GPIO_BSRR_BS8;
            GPIOB -> BSRR |= GPIO_BSRR_BR7;
        }
        if (autos<capacidad){
            GPIOB -> BSRR |= GPIO_BSRR_BR8;
            GPIOB -> BSRR |= GPIO_BSRR_BS7;
        }
    }
    if (modo == 'l'){
        GPIOB -> BSRR |= GPIO_BSRR_BS8;
        GPIOB -> BSRR |= GPIO_BSRR_BR7;
    }
    if (modo == 'r'){
        GPIOB -> BSRR |= GPIO_BSRR_BR8;
        GPIOB -> BSRR |= GPIO_BSRR_BS7;
    }
}