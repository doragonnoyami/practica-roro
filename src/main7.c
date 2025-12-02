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
#include "libreria7.h"
#include "stm32f103xb.h"
#include "string.h"
#include "stdbool.h"

int botones[3] = {2,3,4};
int i=0;
char modo;

int main () {
    est_Init ();
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;
    for(i=0;i<2;i++){
        AFIO -> EXTICR[0] &=~ (0xF<<(botones[i])*4);
        AFIO -> EXTICR[0] |= (0x0<<(botones[i])*4);
    }
    AFIO -> EXTICR[1] &=~ (0x0<<(botones[2])*4);
    AFIO -> EXTICR[1] |= (0x0<<(botones[2])*4);
    for(i=0;i<3;i++){
        EXTI -> IMR |= (1<<(botones[i]));
        EXTI -> FTSR &=~ (1<<(botones[i]));
        EXTI -> RTSR |= (1<<(botones[i]));
    }
    NVIC_EnableIRQ(EXTI2_IRQn);
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI4_IRQn,0); //restringido
    NVIC_SetPriority(EXTI3_IRQn,1); //libre
    NVIC_SetPriority(EXTI2_IRQn,2); //normal
    while(1){
        estModo(modo);
    }
}
void EXTI2_IRQHandler(){
    if(EXTI -> PR & botones[0]){
        EXTI -> PR |= (1<<botones[0]);
        modo ='n';
    }    
}
void EXTI3_IRQHandler (){
    if(EXTI -> PR & botones[1]){
        EXTI -> PR |= (1<<botones[1]);
        modo = 'l';
    }
}
void EXTI4_IRQHandler(){
    if(EXTI -> PR & botones[2]){
        EXTI -> PR |= (1<<botones[2]);
        modo = 'r';
    }
}
