/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#include "Particula.hpp"
#include "params.hpp"
#include "util.hpp"
#include "Vector2D.hpp"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;



Particula::Particula(const int &_tipo) {
    tipo = _tipo;
    
    if( tipo != 0){
        //Si se le pasa un valor por defecto inicializamos la particula en 0 y el radio en 3
        radio = RADIO;
        
        posicion.setX(0);
        posicion.setY(0);
        
        velocidad.setX(0);
        velocidad.setY(0);

        aceleracion.setX(0);
        aceleracion.setY(0);

    } else{
        
        radio = aleatorio(MIN_R, MAX_R); 
        
        posicion.setX(aleatorio(MIN_X, MAX_X));
        posicion.setY(aleatorio(MIN_Y, MAX_Y));
        
        velocidad.setX(aleatorio(-MAX_VEL, MAX_VEL));
        velocidad.setY(aleatorio(-MAX_VEL, MAX_VEL));
        
        aceleracion.setX(aleatorio(-MAX_ACC, MAX_ACC));
        aceleracion.setY(aleatorio(-MAX_ACC, MAX_ACC));
        
        
    }
}

Particula::Particula(const Vector2D &pos, const Vector2D &vel, const Vector2D &acel, const double &r, const int &t) {
    posicion.setX(pos.getX());
    posicion.setY(pos.getY());

    velocidad.setX(vel.getX());
    velocidad.setY(vel.getY());
    
    aceleracion.setX(acel.getX());
    aceleracion.setY(acel.getY());
    
    radio = r;
    tipo = t;
}


//Getters
Vector2D Particula::getPosicion() const{
    return posicion;
}

Vector2D Particula::getVelocidad() const{
    return velocidad;    
}

Vector2D Particula::getAceleracion() const{
    return aceleracion;
}


double Particula::getRadio() const{
    return radio;
}

int Particula::getTipo() const{
    return tipo;
}

//Setters
void Particula::setPosicion(const Vector2D &v) {
    posicion.setX(v.getX());
    
    posicion.setY(v.getY());
}

void Particula::setVelocidad(const Vector2D &v) {
    velocidad.setX(v.getX());
    velocidad.setY(v.getY());
}
void Particula::setAceleracion(const Vector2D &v) {
    aceleracion.setX(v.getX());
    aceleracion.setY(v.getY());
}
void Particula::setRadio(const double &r) {
    radio = r;
}

double Particula::limite(const double &valorXY, const double &limiteInf, const double &limiteSup, const double &rad) const{
//este metodo se utiliza en "mover()" y se asegura de que el parametro que se le envie no sea mayor ni menor que el limite propuesto, en caso de que lo sea lo limita igualandolos
//en el hpp se le da como valor por defecto al radio "0" para que no influya a la hora de calcular la velocidad pero si lo haga en la posicion al pasarle el valor por parametro
    
    double XY = valorXY;
    if(valorXY + rad > limiteSup){
        XY = limiteSup - rad;
    }else if (valorXY - rad < limiteInf){
        XY = limiteInf + rad;
    }
    return XY;
}


Particula& Particula::mover(){ 
    
    
    setVelocidad(getVelocidad().sumar(getAceleracion()));

    velocidad.setX(limite(getVelocidad().getX(), -MAX_VEL, MAX_VEL));
    velocidad.setY(limite(getVelocidad().getY(), -MAX_VEL, MAX_VEL));

    setPosicion(getPosicion().sumar(getVelocidad()));
    
    posicion.setX(limite(getPosicion().getX(), MIN_X, MAX_X, getRadio()));
    posicion.setY(limite(getPosicion().getY(), MIN_Y, MAX_Y, getRadio()));
    
    return *this;
}

Particula& Particula::rebotar(){ 
    //hace que rebote la particula contra el borde
    
    //tiene que rebotar si la distancia entre la posicion de mi particula y el maximo en el eje
    //es menor que el radio de la particula

    if(getPosicion().getX() - MIN_X <= getRadio() || MAX_X - getPosicion().getX() <= getRadio()){
        aceleracion.setX(-getAceleracion().getX());
        velocidad.setX(-getVelocidad().getX());
    }
    
    if(getPosicion().getY() - MIN_Y <= getRadio() || MAX_Y - getPosicion().getY() <= getRadio()){
        //primero hay que cambiar la aceleracion por -aceleracion
        aceleracion.setY(-getAceleracion().getY());
        velocidad.setY(-getVelocidad().getY());
        
    }
   
    return *this;
}    

bool Particula::colision(const Particula &p) const{
    bool colisionan;
     
    colisionan = (getPosicion().distancia(p.getPosicion()) <= getRadio()+p.getRadio()); 
    //Si la distancia entre las dos particulas es menor que la suma de sus radios estas colisionan
    return colisionan;

}

void Particula::choque(Particula &p){//intercambia velocidad y aceleracion
    Particula aux; 
        
    aux.setVelocidad(getVelocidad());
    aux.setAceleracion(getAceleracion());
    
    setVelocidad(p.getVelocidad());
    setAceleracion(p.getAceleracion());
    
    p.setVelocidad(aux.getVelocidad());
    p.setAceleracion(aux.getAceleracion());
}

string Particula::toString() const{
    
    return "{(" + to_string(getPosicion().getX()) + "," + to_string(getPosicion().getY()) + "),(" + 
            to_string(getVelocidad().getX()) + "," + to_string(getVelocidad().getY()) + "),(" +
            to_string(getAceleracion().getX()) + "," + to_string(getAceleracion().getY()) + ")," + 
            to_string(getRadio()) + "," + to_string(getTipo()) + "}";

}


double Particula::comprobar(const double &pos, const double &rad, const double &min, const double &max) const{
    double posFinal = pos;
    
        if(pos + rad >= max){                    
            posFinal = (min + rad);
            
    } else if(pos - rad <= min){        
        posFinal = max - rad;
    }
        
    return posFinal;
}
//Utilizamos el metodo comprobar para asegurarnos de que la particula ha salido de los limites


Particula& Particula::wrap(){//wrap hace que las particulas puedan moverse sin rebotar por las paredes (saliendo por la opuesta)
    
    posicion.setX(comprobar(getPosicion().getX(), getRadio(), MIN_X, MAX_X));
    
    posicion.setY(comprobar(getPosicion().getY(), getRadio(), MIN_Y, MAX_Y));
   
    return *this;
}

ostream& operator<<(ostream &flujo, const Particula &p){
    
    flujo << p.toString();
    return flujo;
}
istream& operator>>(istream &flujo, Particula &p){
    Vector2D pos, vel, acel;
    double rad;
    int tipo;
    string salto;
    
    flujo >> salto >> pos >> vel >> acel >> rad >> tipo;
    
    p.setPosicion(pos);
    p.setVelocidad(vel);
    p.setAceleracion(acel);
    p.setRadio(rad);
    p.tipo = tipo;
    
    return flujo;
}

bool Particula::operator==(const Particula &c) const{
    return colision(c);
}
bool Particula::operator!=(const Particula &c) const{
    return !colision(c);
}