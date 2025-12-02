/*
En la estación de trenes de Ituzaingó se quiere actualizar el sistemas de elevación de barreras y el sensado de las mismas. 
Se tendrán dos sensores a 100m antes y después de la estación. Cada uno de estos sensores estará en 5v cuando no sense y mandarán 
un estado bajo cuando sense. Cuando se sense un tren deberá bajar la barrera haciendo un barrido de 0º a 60º. Luego, cuando sense 
el segundo sensor deberán esperar 10 segundos para bajar la barrera (barriendo de 0 a 60). Para ello deberán hacer una librería para 
controlar el motor paso a paso que hace accionar a la barrera con las siguientes funciones
    -mPaP_Init()- Inicialización de los pines del motor paso a paso (los que quieran del PA, pero definanlos)
    -mPap_Steps(int grados)- Función en la que se ingresan los grados y el motor paso a paso se pondrán a dichos grados. 
    Convirtiendo así el motor paso a paso en una suerte de servomotor.
    -los grados deberan de ser ingresados por medio de un teclado matricial.
    -utilizar la funcion teclado para lo relacionado con el mismo
ACLARACIÓN: Cada paso del motor paso a paso será de 1.8º.
*/
#ifndef LIBRERIA_H
#define LIBRERIA_H
void mPaP_Init();
void mPaP_Steps();
int teclado(int grados);
#endif