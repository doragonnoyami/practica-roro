#include "libreria3.h"
#include "stm32f103xb.h"
#include "stdbool.h"
#include "string.h"
int boton = 4;
int num;
int main (){
    tecladobcd_Init ();
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO -> EXTICR[1] &=~ (0xF <<(boton*4)%4);
    AFIO -> EXTICR[1] |= (0x1 <<(boton*4)%4);
    EXTI -> IMR |= (1 << boton);
    EXTI -> RTSR |= (1 << boton);
    EXTI -> FTSR &=~ (1 << boton);
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI4_IRQn,1);
    GPIOB -> CRL &=~ (0xF << (boton*4));
    GPIOB -> CRL |= (0b0100 <<(boton*4));
    while (1){
        tecladobcd ();
    }
    return 0;
}

void EXTI4_IRQHandler (){
    if(EXTI -> PR & (1<< boton)){
        leds (num);
        EXTI -> PR |= (1 << boton);
    }
}