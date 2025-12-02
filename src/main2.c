//vigueña ~
//Diseñar una solucion programable la cual sea un contador de 00 a 99 y se controle mediante 3 botones.
//Boton A: Contara en orden creciente
//Boton B: Contara en orden decreciente
//Boton C: Se reiniciara a 00
//Se deben utilizar dos 7 segmentos e interrupciones
#include "stm32f103xb.h"
#include "libreria2.h"
#include "stdbool.h"
#include "string.h"

int botones[3] = {1,2,3};
volatile char estado;
int main  (){
    funcion_Init ();
    //habilita la configuracion externa de un pin 
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;
    //selecciono el pin que utilizare como interrupcion
    //en todas es 0x0 debido a que en las tres utilizo el puerto a, 
    // si fuera puerto b seria 0x1 y asi sucesivamente 
    AFIO -> EXTICR[0] &=~ (0xF<<(botones[1]));
    AFIO -> EXTICR[0] |=  (0x0<<(botones[1]));
    AFIO -> EXTICR[0] &=~ (0xF<<(botones[2]));
    AFIO -> EXTICR[0] |=  (0x0<<(botones[2]));
    AFIO -> EXTICR[0] &=~ (0xF<<(botones[3]));
    AFIO -> EXTICR[0] |=  (0x0<<(botones[3]));
    //habilito los pines como interrupciones
    EXTI -> IMR |= (1<<(botones[1]));
    EXTI -> IMR |= (1<<(botones[2]));
    EXTI -> IMR |= (1<<(botones[3]));
    //activa la interrupcion con flanco de subida
    EXTI -> RTSR |= (1<<(botones[1]));
    EXTI -> RTSR |= (1<<(botones[2]));
    EXTI -> RTSR |= (1<<(botones[3]));
    //desactiva la interrupcion con flanco de bajada
    EXTI -> FTSR &=~ (1<<(botones[1]));
    EXTI -> FTSR &=~ (1<<(botones[2]));
    EXTI -> FTSR &=~ (1<<(botones[3]));
    //habilito la interrupcion en el pin 
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI2_IRQn);
    NVIC_EnableIRQ(EXTI3_IRQn);
    //defino las prioridades
    NVIC_SetPriority(EXTI1_IRQn,1);
    NVIC_SetPriority(EXTI2_IRQn,1);
    NVIC_SetPriority(EXTI3_IRQn,0);
        while(1){
        funcion (estado);
    }
    return 0;
}

void EXTI1_IRQHandler (){
    if(EXTI -> PR & (1<<botones[1])){
        estado = 'a';
        EXTI -> PR |= (1<<botones[1]);
    }
}
void EXTI2_IRQHandler (){
    if(EXTI -> PR & (1<<botones[2])){
        estado = 'b';
        EXTI -> PR |= (1<<botones[2]);
    }
}
void EXTI3_IRQHandler (){
    if(EXTI -> PR & (1<<botones[3])){
        estado = 'c';
        EXTI -> PR |= (1<<botones[3]);
    }
}