/*
En la estación de trenes de Ituzaingó se quiere actualizar el sistemas de elevación de barreras y el sensado de las mismas. 
Se tendrán dos sensores a 100m antes y después de la estación. Cada uno de estos sensores estará en 5v cuando no sense y mandarán 
un estado bajo cuando sense. Cuando se sense un tren deberá bajar la barrera haciendo un barrido de 0º a 60º. Luego, cuando sense 
el segundo sensor deberán esperar 10 segundos para bajar la barrera (barriendo de 0 a 60). Para ello deberán hacer una librería para 
controlar el motor paso a paso que hace accionar a la barrera con las siguientes funciones
    -mPaP_Init()- Inicialización de los pines del motor paso a paso
    -mPap_Steps(int grados)- Función en la que se ingresan los grados y el motor paso a paso se pondrán a dichos grados. 
    Convirtiendo así el motor paso a paso en una suerte de servomotor.
    -los grados deberan de ser ingresados por medio de un teclado matricial.
    -utilizar la funcion teclado para lo relacionado con el mismo
ACLARACIÓN: Cada paso del motor paso a paso será de 1.8º.
*/
#include "libreria9.h"
#include "stm32f103xb.h"
#include "stdbool.h"
#include "string.h"
int i=0,j=0;
int motor [4] = {0,1,2,3};
int sensores[2] = {8,9};
int filas[4] = {0,1,2,3};
int columnas[4] = {4,5,6,7};
int posicion=0;
int grados=0;
int pasos=0;
int pasosactuales=0;
int aux=0,aux1=0;
int ingresado[3] = {0,0,0};
int tecladoestados [4][4] = {
    {0,1,2,0},
    {3,4,5,0},
    {6,7,8,0},
    {0,9,0,0}
};
int estado [4][4] = {
    {1,1,0,0},
    {0,1,1,0},
    {0,0,1,1},
    {1,0,0,1}
};

void mPaP_Init (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
    for(i=0;i<4;i++){
        GPIOA -> CRL &=~ (0xF<<(filas[i])*4);
        GPIOA -> CRL &=~ (0xF<<(columnas[i])*4);
        GPIOB -> CRL &=~ (0xF<<(motor[i])*4);

        GPIOA -> CRL |= (0b0001<<(filas[i])*4);
        GPIOA -> CRL |= (0b1000<<(columnas[i])*4);
        GPIOB -> CRL |= (0b0001<<(motor[i])*4);
    
        GPIOA -> BSRR |= (1<<(columnas[i]));
        GPIOA -> BSRR |= (1<<(filas[i]));
    }
    for(i=0;i<2;i++){
        GPIOA -> CRH &=~ (0xF<<((sensores[i])%8)*4);
        GPIOA -> CRH |= (0b0100<<((sensores[i])%8)*4); 
    }
}

int teclado (grados){
    for(i=0;i<4;i++){
        GPIOA -> BSRR |= (1<<(filas[i])+16);
        for(j=0;j<4;j++){
            aux= GPIOA -> IDR |= (1<<(columnas[i]));
            if (aux==0){
                ingresado[posicion]=tecladoestados[i][j];
                posicion+=1;
                if(posicion>=3){
                    posicion=0;
                }
            }
        }
    }
    grados=(ingresado[0]*100)+(ingresado[1]*10)+ingresado[2];
    return grados;
}

void mPaP_Steps(){
    pasosactuales=0;
    pasos=grados/1.8;
    if(grados!=0){
        for(pasosactuales=0;pasosactuales<pasos;pasosactuales++){
            aux1=pasosactuales%3;
            for(i=0;i<4;i++){
                if(estado[aux1][i]){
                    GPIOB -> BSRR |= (1<<(motor[i]));
                }
                else if(!estado[aux1][i]){
                    GPIOB -> BSRR |= (1<<(motor[i])+16);
                }
            }
        }
    }
    if(grados==0){
        for(pasosactuales;pasosactuales>pasos;pasosactuales--){
            aux1=3-(pasosactuales%3);
            for(i=0;i<4;i++){
                if(estado[aux1][i]){
                    GPIOB -> BSRR |= (1<<(motor[i]));
                }
                else if(!estado[aux1][i]){
                    GPIOB -> BSRR |= (1<<(motor[i])+16);
                }              
            }
        }
    }
}

