/*
En Castelar se está implementando una nueva funcionalidad dentro de los estacionamientos haciéndolos más inteligente. 
Se colocarán sensores infrarrojos en las entradas y salidas para detectar el ingreso y egreso de vehículos. 
Un teclado matricial permite configurar la capacidad máxima y tres pulsadores el modo de operación: normal, restringido y libre. 
    En modo normal se permite la entrada hasta llegar a la capacidad configurada.
    En restringido se bloquea el ingreso aunque haya lugar.
    En libre no se cuentan los vehículos. 
Se debe hacer una librería con las siguientes funciones:
estInit(); estModo(char modo);

*/
#include "libreria4.h"
#include "stm32f103xb.h"
#include "string.h"
#include "stdbool.h"
volatile char modo;
int botones [3] = {2,3,4};
int i=0;
int main (){
    est_Init ();
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO -> EXTICR[0] &=~ (0xF<<(botones[0])*4);
    AFIO -> EXTICR[0] |= (0x1<<(botones[0])*4);

    AFIO -> EXTICR[0] &=~ (0xF<<(botones[1])*4);
    AFIO -> EXTICR[0] |= (0x1<<(botones[1])*4);

    AFIO -> EXTICR[1] &=~ (0xF<<(botones[2]%4)*4);
    AFIO -> EXTICR[1] |= (0x1<<(botones[2]%4)*4);
    for(i=0;i<3;i++){
        EXTI -> IMR |= (1<<(botones[i]));
        EXTI -> FTSR &=~ (1<<(botones[i]));
        EXTI -> RTSR  |= (1<<(botones[i]));
    }
    NVIC_EnableIRQ(EXTI2_IRQn);
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI2_IRQn,1);
    NVIC_SetPriority(EXTI3_IRQn,0);
    NVIC_SetPriority(EXTI4_IRQn,0);
    while (1){
        estModo (modo);
    }
}

void EXTI2_IRQHandler (){ //normal
    if(EXTI -> PR & (1<<botones[0])){
        EXTI -> PR |= (1<<botones[0]);
        modo = 'n';
    }
}
void EXTI3_IRQHandler (){ //restringido
    if(EXTI -> PR & (1<<botones[1])){
        EXTI -> PR |= (1<<botones[1]);
        modo = 'r';
    }
}
void EXTI4_IRQHandler (){ //libre
    if(EXTI -> PR & (1<<botones[2])){
        EXTI -> PR |= (1<<botones[2]);
        modo = 'l';
    }
}