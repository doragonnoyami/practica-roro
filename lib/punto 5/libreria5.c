/*
Realizar una solucion programable la cual represente una secuencia normal de un motor paso a paso. 
Cuando el motor este en 0 grados, debera estar encendido un led rojo, si el motor esta a su capacidad 
maxima de grados de giro, se prendera un led verde y se prendera un led azul cuando el motor este 
recorriendo de 0 grados a su maxima capacidad o al revez. 
-1 paso son 1,8 grados
-Utilizar las funciones motor_init() y motor(int grados)
*/
#include "libreria5.h"
#include "stm32f103xb.h"
#include "stdbool.h"
#include "string.h"
int i=0, j=0;
int pasos=0;
int pasoactual=0;
int aux=0;
int motorpines[4] = {0,1,2,3};
int leds[3] = {4,5,6}; //4 rojo, 5 azul, 6 verde
int estados [4][4] = {
    {1,1,0,0},
    {0,1,1,0},
    {0,0,1,1},
    {1,0,0,1}
};

void motor_Init (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    for(i=0;i<3;i++){
        GPIOA -> CRL &=~ (0xF<<(leds[i])*4);
        GPIOA -> CRL |= (0b0010<<(leds[i])*4);
    }
    for(i=0;i<4;i++){
        GPIOA -> CRL &=~ (0xF<<(motorpines[i])*4);
        GPIOA -> CRL |= (0b0010<<(motorpines[i])*4);
    }
}
void motor(int grados){
    pasos = grados/1,8;
    if (pasoactual==0){
        GPIOA -> BSRR |= GPIO_BSRR_BR4;
        GPIOA -> BSRR |= GPIO_BSRR_BS5;
        GPIOA -> BSRR |= GPIO_BSRR_BS6;
    }
    if (pasoactual==pasos){
        GPIOA -> BSRR |= GPIO_BSRR_BR6;
        GPIOA -> BSRR |= GPIO_BSRR_BS5;
        GPIOA -> BSRR |= GPIO_BSRR_BS4;
    }
    if (pasoactual!=pasos && pasoactual!=0){
        GPIOA -> BSRR |= GPIO_BSRR_BS4;
        GPIOA -> BSRR |= GPIO_BSRR_BR5;
        GPIOA -> BSRR |= GPIO_BSRR_BS6;
    }
    if(pasoactual<pasos){
        for(pasoactual=0;pasoactual<pasos;pasoactual++){
            aux=pasoactual%4;
            for(i=0;i<4;i++){
                if (estados[pasoactual][i]){
                    GPIOA -> BSRR |= (1<<(motorpines[i]));
                }
                else if(estados[pasoactual][i]!=1){
                    GPIOA -> BSRR |= (1<<(motorpines[i]+16));
                }
            }
        }
    }
    else if(pasoactual>pasos){
        for(pasoactual=pasos;pasoactual>0;pasoactual--){
            aux=pasoactual%4;
            for(i=0;i<4;i++){
                if(estados[pasoactual][i]){
                    GPIOA -> BSRR |= (1<<(motorpines[i]));
                }
                else if(estados[pasoactual][i]!=1){
                    GPIOA -> BSRR |= (1<<(motorpines[i]+16));
                }
            }
        }
    }
}