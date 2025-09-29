/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/

#include <cstdlib>

float aleatorio (float min , float max) {
    float r = rand ( ) / static_cast <float> (RAND_MAX) ;
    float rango = max - min ;
    return ( r* rango + min ) ;
}