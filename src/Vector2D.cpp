/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#include "Vector2D.hpp"
#include <cmath>
#include <cassert>
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
Vector2D::Vector2D(const double &_x, const double &_y) { //constructor por parametros
    x = _x;
    y= _y;
}

/*Vector2D::Vector2D(const Vector2D& orig) { //constructor de copia
    x = orig.x;
    y = orig.y;
}*/

double Vector2D::getX() const{
    return x;
}//contraste entre los dos get, estan los dos bien?
double Vector2D::getY() const{
    return y;
}
void Vector2D::setX(double _x){
    x = _x;
}
void Vector2D::setY(double _y){ //podria poner y = _y? 
    y = _y;
}
void Vector2D::setXY(const double &_x, const double &_y){
    x = _x;
    y = _y;
}

Vector2D Vector2D::sumar(const Vector2D &v) const{
    
    Vector2D res(getX() + v.getX(), getY() + v.getY());
    
    return res;
}

Vector2D Vector2D::escalar(const double &valor) const{
    Vector2D v(getX()*valor, getY() * valor);
    
    return v;
    
}

double Vector2D::modulo() const{
    
    return (sqrt(getX()*getX() + getY()*getY()));
}

void Vector2D::normalizar(){
    double mod = modulo();
    assert (mod != 0 ); //aseguramos que no dividimos entre 0;
    
    setX(getX()/mod);
    setY(getY()/mod);

}

double Vector2D::distancia(const Vector2D &v) const{  
    
    double xTotal, yTotal, distancia;
    
    xTotal = (getX() - v.getX());
    yTotal = (getY() - v.getY());
    
    distancia = sqrt((xTotal * xTotal) + (yTotal * yTotal)); 
    //No se usa pow para mayor eficiencia
    return distancia;
}

string Vector2D::toString() const{
    
    return "(" + to_string(getX()) + "," + to_string(getY()) + ")";

}

Vector2D Vector2D::operator+(const Vector2D &v) const{

    return sumar(v);
}

Vector2D Vector2D::operator*(const double &valor) const{
    return escalar(valor);
}

bool Vector2D::operator==(const Vector2D &v) const{
    
    return (abs(getX() - v.getX()) <= EPSILON &&  abs(getY() - v.getY()) <= EPSILON);
    //Toleramos una pequeña desviacion (EPSILON) en caso de que sea necesaria por el distinto tipo (float y double)
}
bool Vector2D::operator!=(const Vector2D &v) const{
    
    return (abs(getX() - v.getX()) >= EPSILON || abs(getY() - v.getY()) >= EPSILON);
    
}
ostream& operator<<(ostream & flujo, const Vector2D &v){
    flujo << v.toString();
    return flujo;
}
istream& operator>>(istream & flujo, Vector2D &v){
    double x,y;
    
    flujo >> x >> y;    
    v.setXY(x,y);
    
    return flujo;
    
}