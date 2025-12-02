/*
En la estación de trenes de Ituzaingó se quiere actualizar el sistemas de elevación de barreras y el sensado de las mismas. 
Se tendrán dos sensores a 100m antes y después de la estación. Cada uno de estos sensores estará en 5v cuando no sense y mandarán 
un estado bajo cuando sense. Cuando se sense un tren deberá bajar la barrera haciendo un barrido de 60º a 0º. Luego, cuando sense 
el segundo sensor deberán esperar 10 segundos para bajar la barrera (barriendo de 0 a 60). Para ello deberán hacer una librería para 
controlar el motor paso a paso que hace accionar a la barrera con las siguientes funciones

    -mPaP_Init()- Inicialización de los pines del motor paso a paso (los que quieran del PA, pero definanlos)
    -mPap_Steps(int grados)- Función en la que se ingresan los grados y el motor paso a paso se pondrán a dichos grados. 
    Convirtiendo así el motor paso a paso en una suerte de servomotor.
*/
#include "libreria6.h"
#include "stm32f103xb.h"
#include "string.h"
#include "stdbool.h"
int i=0, j=0;
int sensores [2] = {0,1};
int grados=60;
int pasos=0;
int aux=0;
int pasosactuales=0;
int motor [4] = {2,3,4,5};
int estados [4][4] = {
    {1,1,0,0},
    {0,1,1,0},
    {0,0,1,1},
    {1,0,0,1}
};

void mPaP_Init (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    for(i=0;i<4;i++){
        GPIOA -> CRL &=~ (0xF<<(motor[i])*4);
        GPIOA -> CRL |= (0b0010<<(motor[i])*4);
    }
    for(i=0;i<2;i++){
        GPIOA -> CRL &=~ (0xF<<(sensores[i])*4);
        GPIOA -> CRL |= (0b0100<<(sensores[i])*4);
    }
}
void mPaP_Steps(int grados){
    if (grados==0){ //baja barrera
        pasos=grados/1.8;
        for(pasosactuales=60;pasosactuales>pasos;pasosactuales--){
            for(i=0;i<4;i++){
                aux=3-(pasosactuales%4);
                if(estados[aux][i]){
                    GPIOA -> BSRR |= (1<<motor[i]);
                }
                else if(estados [aux][i]!=1){
                    GPIOA -> BSRR |= (1<<motor[i]+16);
                }
            }
        }
    }
    if(grados==60){ //sube barrera
        pasos=grados/1,8;
        delay_ms(10000);
        for(pasosactuales=0;pasosactuales<pasos;pasosactuales++){
            for(i=0;i<4;i++){
                aux=pasosactuales%4;
                if(estados[aux][i]){
                    GPIOA -> BSRR |= (1<<(motor[i]));
                }
                else if(estados[aux][i]){
                    GPIOA -> BSRR |= (1<<motor[i]+16);
                }
            }
        }
    }
}