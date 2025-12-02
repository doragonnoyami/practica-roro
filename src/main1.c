#include "stm32f103xb.h"
#include "libreria1.h"
#include "stdbool.h"
#include "string.h"

volatile int num=0;
int btn =8;
int main(){
    display_Init(1,2,3,4,5,6,7,btn); //btn como Floating Input
    //habilita las funciones externas de un pin ->
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;
    
    /*
        el numero dentro de los corchetes depende de el pin que se utilize 
        0 -> 0 1 2 3
        1 -> 4 5 6 7
        2 -> 8 9 10 11
        3 -> 12 13 14 15
        si el pin >= 4 se requiere poner el %4 para reducirlo a 0 1 2 3
    
        en la segunda linea -> "AFIO -> EXTICR [2] |=(0x'0'<<(btn%4)*4);"
        el numero entre comillas simples depende del puerto que se este utilizando para hacer la interrupcion 
        0 -> A 
        1 -> B 
        2 -> C 
        3 -> D 
        4 -> E 
        5 -> F 
        6 -> G  
    */
    AFIO -> EXTICR [2] &=~(0xF<<(btn%4)*4);
    AFIO -> EXTICR [2] |=(0x0<<(btn%4)*4);
    
    EXTI -> IMR |= (1<<btn); //permite que el pin funcione como interrupcion
    EXTI -> RTSR |= (1<<btn); //se activa en flanco de subida 
    EXTI -> FTSR &=~ (1<<btn); //se desactiva en flanco de bajada
    
    /*habilita la interrupcion*/
    NVIC_EnableIRQ(EXTI9_5_IRQn);
    
    /*marca la prioridad de las interrupciones 
    el orden de prioridad es el siguiente -> 
    0
    1
    2
    3*/
    NVIC_SetPriority(EXTI9_5_IRQn,0);

    while(1){
        display(1,2,3,4,5,6,7,num);
    }
    return 0;
}
/*funcion de la interrupcion */
/*
EXTI9_5_IRQHandler es la funcion que comprende pines del 5 al 9
EXTI0_IRQHandler -> pin 0
EXTI1_IRQHandler -> pin 1
EXTI2_IRQHandler -> pin 2
EXTI3_IRQHandler -> pin 3
EXTI4_IRQHandler -> pin 4
EXTI9_5_IRQHandler -> pines del 5 a 9
EXTI15_10_IRQHandler -> pines del 10 al 15
*/
void EXTI9_5_IRQHandler(){
    /*lee si se activo la interrupcion*/
    if(EXTI-> PR & (1<<btn)){
        /*resetea la interrupcion para que no quede en bucle*/
        EXTI -> PR |=(1<<btn);
        if(num==10) num=0;
        else num++;
    }
}