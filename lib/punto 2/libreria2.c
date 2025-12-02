//vigueña ~
//Diseñar una solucion programable la cual sea un contador de 00 a 99 y se controle mediante 3 botones.
//Boton A: Contara en orden creciente
//Boton B: Contara en orden decreciente
//Boton C: Se reiniciara a 00
//Se deben utilizar dos 7 segmentos e interrupciones
#include "libreria2.h"
#include "stm32f103xb.h"
#include "stdbool.h"
#include "string.h"
int i=0, j=0;
int estados[10][7]={
    {1,1,1,1,1,1,0},
    {0,1,1,0,0,0,0},
    {1,1,0,1,1,0,1},
    {1,1,1,1,0,0,1},
    {0,1,1,0,0,1,1},
    {1,0,1,1,0,1,1},
    {1,0,1,1,1,1,1},
    {1,1,1,0,0,0,1},
    {1,1,1,1,1,1,1},
    {1,1,1,0,0,1,1}
};
int botones[3] = {1,2,3};
int seg7uno[7] = {1,2,3,4,5,6,7};
int seg7dos[7] = {8,9,10,11,12,13,14};
int contador1 = 0; //unidades
int contador2 = 0; //decenas

void funcion_Init (){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    for (i=0;i<3;i++){
        GPIOB -> CRH &=~ (0xF<<botones[i]*4);
        GPIOB -> CRH |= (0b0100<<botones[i]*4);
    }
    for(i=0;i<8;i++){
        GPIOA -> CRL &=~ (0xF<<seg7uno[i]*4);
        GPIOA -> CRL |= (0x1<<seg7uno[i]*4);
    }
    for(i=0;i<8;i++){
        GPIOA -> CRH &=~ (0xF<<(seg7dos[i]%8)*4);
        GPIOA -> CRH |= (0x1<<(seg7dos[i]%8)*4);
    }
}
void funcion (char estado){
    if(estado=='a'){
        for(i=0; i<7; i++){
            if(estados[contador1][i]){
                GPIOA -> BSRR |=(1<<seg7uno[i]);
            }
            else{
                GPIOA -> BSRR |=(1<<(seg7uno[i]+16));
            }
        }contador1+=1;
        if(contador1>9){
            contador1=0;
            contador2+=1;
            for(i=0; i<7; i++){
                if(estados[contador2][i]){
                    GPIOA -> BSRR |=(1<<seg7dos[i]);
                }
                else{
                    GPIOA -> BSRR |=(1<<seg7dos[i]+16);
                }
            }
        }
        if(contador2>9){
            contador1=0;
            contador2=0;
        }
    }
    if(estado=='b'){
        if(contador1<0){
            contador1=9;
            contador2-=1;
        }
        if(contador2<0){
            contador2=9;
            for(i=0; i<7; i++){
                if(estados[contador2][i]){
                    GPIOA -> BSRR |=(1<<seg7dos[i]);
                }
                else{
                    GPIOA -> BSRR |=(1<<seg7dos[i]+16);
                }
            }
        }
        for(i=0; i<7; i++){
            if(estados[contador1][i]){
                GPIOA -> BSRR |=(1<<seg7uno[i]);
            }
            else{
                GPIOA -> BSRR |=(1<<(seg7uno[i]+16));
            }
        }contador1-=1;
    }
    if(estado=='c'){
        contador1=0;
        contador2=0;
    }
}
//Diseñar una solucion programable la cual sea un contador de 00 a 99 y se controle mediante 3 botones.
//Boton A: Contara en orden creciente
//Boton B: Contara en orden decreciente
//Boton C: Se reiniciara a 00
//Se deben utilizar dos 7 segmentos e interrupciones
 