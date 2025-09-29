/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#ifndef PARTICULA_HPP
#define PARTICULA_HPP

#include <string>
#include "Vector2D.hpp"

using namespace std;

class Particula {
    
private:
    
    Vector2D posicion ;
    Vector2D velocidad ;
    Vector2D aceleracion ;
    double radio ;
    int tipo;
    
    //metodos auxiliares 
    double limite(const double &valorXY, const double &limiteInf, const double &limiteSup, const double &rad = 0) const;
    double comprobar(const double &pos, const double &rad, const double &min, const double &max) const;  

    
    
public:
    Particula(const int &_tipo = 0);
    Particula(const Vector2D &pos, const Vector2D &vel, const Vector2D &acel, const double &r, const int &t);
    
    /*
    no necesitamos constructor de copia porque no hay problemas de memoria dinamica y punteros
    ocurre lo mismo con el destructor
    */
    
    //Getters
    Vector2D getPosicion() const;
    Vector2D getVelocidad() const;
    Vector2D getAceleracion() const;
    //deberia crear otros getter por ref?
    double getRadio() const;
    int getTipo() const;
    
    //Setters
    void setPosicion(const Vector2D &v);
    void setVelocidad(const Vector2D &v);
    void setAceleracion(const Vector2D &v);
    void setRadio(const double &r);
    
    Particula& mover();
    Particula& rebotar();
    bool colision(const Particula &p) const;
    void choque(Particula &p);
    string toString() const;
    
    Particula& wrap();
    
    friend istream& operator>>(istream &flujo, Particula &p);

    
    bool operator==(const Particula &c) const;
    bool operator!=(const Particula &c) const;
};

ostream& operator<<(ostream &flujo, const Particula &p);
#endif /* PARTICULA_HPP */

