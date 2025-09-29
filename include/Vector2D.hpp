
/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/

#ifndef VECTOR2D_HPP
#define VECTOR2D_HPP
#include <string>
#include "params.hpp"
using namespace std;

class Vector2D {
    
private:    
    double x, y;
        
public:
    
    Vector2D(const double &_x = 0.0, const double &_y = 0.0); 
    // no es necesario el constructor de copia ya q no hay memoria dinamica
    // no es necesario un destructor ya que no hay memoria dinamica
    //ocurre lo mismo con el operador =
    double getX() const;
    double getY() const;
    
    void setX(double _x);
    void setY(double _y);
    void setXY(const double &_x,const double &_y);
    
    Vector2D sumar(const Vector2D &v) const;
    Vector2D escalar(const double &valor) const;
    double modulo() const;
    void normalizar();
    double distancia(const Vector2D &v) const;
    string toString() const;
    
    //Sobrecarga
    Vector2D operator+(const Vector2D &v) const;
    Vector2D operator*(const double &valor) const;
    bool operator==(const Vector2D &v) const;
    bool operator!=(const Vector2D &v) const;
    
};
ostream& operator<<(ostream & flujo, const Vector2D &v);
istream& operator>>(istream & flujo, Vector2D &v);
#endif  /* VECTOR2D_HPP */ 