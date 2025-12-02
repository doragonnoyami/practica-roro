//dar una solución programable la cual se ingresara por teclado matricial un número (de 1 dígito) y se 
//reflejará en binario por 4 salidas del puerto b dicho número únicamente se mostrará luego de presionar el botón
#include "libreria3.h"
#include "stm32f103xb.h"
#include "stdbool.h"
#include "string.h"
int filas [4] = {0,1,2,3};
int columnas [4] = {4,5,6,7};
int i=0, j=0;
int led [4] = {0,1,2,3};
int teclado [4][4] = {
    {0,1,2,0},
    {3,4,5,0},
    {6,7,8,0},
    {0,9,0,0}
};
void tecladobcd_Init (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;

    for(i=0;i<4;i++){
        /*limpio pines de las filas, columnas y los leds, para este ultimo uso el puerto b*/
        GPIOA -> CRL &=~(0xF<<(filas[i]*4));
        GPIOA -> CRL &=~(0xF<<(columnas[i]*4));
        GPIOB -> CRL &=~(0xF<<(led[i]*4));
        /*seteo la funcion del pin*/
        GPIOA -> CRL |= (0b0001<<(filas[i]*4));
        GPIOA -> CRL |= (0b1000<<(columnas[i]*4));
        GPIOB -> CRL |= (0b0001<<(led[i]*4));
        /*fuerzo el 1 en las columnas y en las filas del teclado matricial, no de los leds*/
        GPIOA -> BSRR |= (1<<filas[i]);
        GPIOA -> BSRR |= (1<<columnas[i]);
    }
}
void leds (num){
    switch (num){
        case 0:
            /*pongo todo en 0*/
            GPIOB -> BSRR |= GPIO_BSRR_BR0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 1:
            /*pongo un 1 en binario 0001*/
            GPIOB -> BSRR |= GPIO_BSRR_BS0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 2:
            /*pongo un 2 en binario 0010*/
            GPIOB -> BSRR |= GPIO_BSRR_BR0;
            GPIOB -> BSRR |= GPIO_BSRR_BS1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 3:
            /*pongo un 3 en binario 0011*/
            GPIOB -> BSRR |= GPIO_BSRR_BS0;
            GPIOB -> BSRR |= GPIO_BSRR_BS1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 4:
            /*pongo un 4 en binario 0100*/
            GPIOB -> BSRR |= GPIO_BSRR_BR0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BS2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 5:
            /*pongo un 5 en binario 0101*/
            GPIOB -> BSRR |= GPIO_BSRR_BS0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BS2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 6:
            /*pongo un 6 en binario 0110*/
            GPIOB -> BSRR |= GPIO_BSRR_BR0;
            GPIOB -> BSRR |= GPIO_BSRR_BS1;
            GPIOB -> BSRR |= GPIO_BSRR_BS2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 7:
            /*pongo un 7 en binario 0111*/
            GPIOB -> BSRR |= GPIO_BSRR_BS0;
            GPIOB -> BSRR |= GPIO_BSRR_BS1;
            GPIOB -> BSRR |= GPIO_BSRR_BS2;
            GPIOB -> BSRR |= GPIO_BSRR_BR3;
        break;
        case 8:
            /*pongo un 8 en binario 1000*/
            GPIOB -> BSRR |= GPIO_BSRR_BR0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BS3;
        break;
        case 9:
            /*pongo un 9 en binario 1001*/
            GPIOB -> BSRR |= GPIO_BSRR_BS0;
            GPIOB -> BSRR |= GPIO_BSRR_BR1;
            GPIOB -> BSRR |= GPIO_BSRR_BR2;
            GPIOB -> BSRR |= GPIO_BSRR_BS3;
        break;
    }
}
void tecladobcd (int num){
    for (i=0; i<4; i++){
        GPIOA -> BSRR |= (1<<filas[i]+16);
        for (j=0; j<4; j++){
            int est = GPIOA -> IDR &(1<<columnas[j]);
            if (!est){
                num = teclado [i][j];
            }
        }
    }
}