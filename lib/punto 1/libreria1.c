//vigueña ~
//Diseñar una solucion programable la cual al presionar un pulsador sume 1 de 0 al 9.
//Debe ser mostrado en un display 7 segmentos, al llegar a 9 debe resetearse a 0.
#include "stm32f103xb.h"
#include "libreria1.h"
#include "stdbool.h"
#include "string.h"
int i=0, cont=0;
int estados[10][7]={
    {1,1,1,1,1,1,0}, //0
    {0,1,1,0,0,0,0}, //1
    {1,1,0,1,1,0,1}, //2 
    {1,1,1,1,0,0,1}, //3
    {0,1,1,0,0,1,1}, //4
    {1,0,1,1,0,1,1}, //5
    {1,0,1,1,1,1,1}, //6
    {1,1,1,0,0,0,1}, //7
    {1,1,1,1,1,1,1}, //8
    {1,1,1,0,0,1,1}  //9
};




void display_Init(int pin1, int pin2, int pin3, int pin4, int pin5, int pin6, int pin7, int boton){
    int seg7 [7] = {pin1, pin2, pin3, pin4, pin5, pin6, pin7};
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    if (boton<8){
        GPIOA -> CRL &=~(0xF<<(boton*4));
        GPIOA -> CRL |=(0b0100<<(boton*4));
    }
    else{
        GPIOA -> CRH &=~(0xF<<((boton%8)*4));
        GPIOA -> CRH |=(0b0100<<((boton%8)*4));
    }
    for(i=0; i<7; i++){
        if(seg7 [i]<8){
            GPIOA -> CRL &=~(0xF<<(seg7[i]*4));
            GPIOA -> CRL |=(0x1<<(seg7[i]*4));
        }
        else{
            GPIOA -> CRH &=~(0xF<<((seg7[i]%8)*4));
            GPIOA -> CRH |=(0x1<<((seg7[i]%8)*4));
        }
    }
}
void display(int pin1, int pin2, int pin3, int pin4, int pin5, int pin6, int pin7, int num){
    int seg7 [7] = {pin1, pin2, pin3, pin4, pin5, pin6, pin7};
    for(i=0; i<7; i++){
        if(estados[num][i]){
            GPIOA -> BSRR |=(1<<seg7[i]);
        }
        else{
            GPIOA -> BSRR |=(1<<(seg7[i]+16));
        }
    }
    
}
//Diseñar una solucion programable la cual al presionar un pulsador sume 1 de 0 al 9.
//Debe ser mostrado en un display 7 segmentos, al llegar a 9 debe resetearse a 0.