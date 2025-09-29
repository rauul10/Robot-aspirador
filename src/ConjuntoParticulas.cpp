/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#include "ConjuntoParticulas.hpp"
#include "Particula.hpp"
#include <iostream>
#include <cassert>
#include <string>
#include <sstream>

using namespace std;


ConjuntoParticulas::ConjuntoParticulas(const int &n) {
        
    if(n > 0){
    
        capacidad = n;
        num_particulas = n;
        conjunto = new Particula [capacidad];
        
    
    } else{
        capacidad = 0;
        num_particulas = 0;
        conjunto = nullptr;
    }
}


ConjuntoParticulas::ConjuntoParticulas(const ConjuntoParticulas& orig) {
    
    capacidad = orig.capacidad;
    num_particulas = orig.num_particulas;
            
    conjunto = new Particula[capacidad];
    for (int i = 0; i < num_particulas; i++){
        conjunto[i] = orig.conjunto[i];
    }
    
}

void ConjuntoParticulas::liberarMemoria(){
    if(conjunto != nullptr){
        delete[] conjunto;
        conjunto = nullptr;
    }
    
}
ConjuntoParticulas::~ConjuntoParticulas() {    
    liberarMemoria();
    
}

int ConjuntoParticulas::size() const{
    return num_particulas;

}

//Metodo auxiliar que copia un conjunto en otro
void ConjuntoParticulas::copiarConjuntos(const Particula* origen, const int &numParticulas, Particula* destino){
    
    for(int i = 0; i < numParticulas; i++){
        destino[i] = origen[i];
    }
}

void ConjuntoParticulas::reservarMemoria(const int &nuevaCapacidad){
    
        capacidad = nuevaCapacidad;    
        Particula *aux;
        aux = new Particula[capacidad];

        copiarConjuntos(conjunto, num_particulas, aux);

        liberarMemoria();
        conjunto = aux;
    
}

void ConjuntoParticulas::agregar(const Particula &p){
    bool sonIguales = false;
    
    
    for(int i = 0; i < num_particulas && !sonIguales; i++){        
        sonIguales = (conjunto[i] == p); //usamos la sobrecarga ==
    //comprobamos si la particula ya existe en el conjunto
    }
    
    if(!sonIguales){
        if(num_particulas == capacidad){        
            reservarMemoria(capacidad + TAM_BLOQUE);
        //reserva memoria si es necesario
        }
    
        conjunto[num_particulas] = p;
        num_particulas++;
    }
}

void ConjuntoParticulas::borrar(const int &i){
    //si el indice es incorrecto no hace nada
    if(i < num_particulas && i >= 0){
        conjunto[i] = conjunto[num_particulas - 1];
        num_particulas--;
        
        if(capacidad - num_particulas > TAM_BLOQUE){        
            reservarMemoria(num_particulas); 
            //se hace una nueva reserva de memoria ajustada al numero de particulas utiles
        }        
    }
}

Particula& ConjuntoParticulas::obtener(const int i){ 
    assert(i >= 0 && i < num_particulas);
    return conjunto[i];
}

const Particula& ConjuntoParticulas::obtener(const int i) const{
    assert(i >= 0 && i < num_particulas);
    return conjunto[i];
}

void ConjuntoParticulas::reemplazar(const int &i, const Particula &p){
    assert(i >= 0 && i < num_particulas);
    conjunto[i] = p;
}


void ConjuntoParticulas::mover(int tipo_mov){
    
    if(tipo_mov > 3 || tipo_mov < 0){
        tipo_mov = 0;
    }
    for(int i = 0; i <num_particulas; i++){
        
        switch(tipo_mov){
            case 0:

                conjunto[i].mover();
                break;

            case 1:

                conjunto[i].mover().rebotar();
                break;

            case 2:
                conjunto[i].mover().wrap();
                break;
        }
    }
    
}


void ConjuntoParticulas::gestionarColisiones(){
    //hace que las particulas reboten si se chocan entre ellas
    
    for(int i = 0; i < size() -  1; i++){
        for(int j = 1 + i; j < size(); j++){
            
            if(conjunto[i].colision(conjunto[j])){
                conjunto[i].choque(conjunto[j]);
                //choque se encarga de intercambiar ambos valores
            }
        
        }
    }
}


string ConjuntoParticulas::toString() const{
    
    string cadena;
    
    cadena = to_string(capacidad) + "," + to_string(size()) + "\n"; // usamos \n para el salto de linea
    for(int i = 0; i < size(); i++) {
        cadena += conjunto[i].toString() + "\n" ;
    }
    return cadena;
}


Particula& ConjuntoParticulas::operator[](const int i){
    assert(i >= 0);
    return obtener(i);
}

const Particula& ConjuntoParticulas::operator[](const int i) const{
    assert(i >= 0);
    
    return obtener(i);
}

ConjuntoParticulas ConjuntoParticulas::operator=(const ConjuntoParticulas &c){
    if(this != &c){//comprueba que no apunten a la misma direccion
        liberarMemoria();
        capacidad = c.capacidad;
        this->conjunto = new Particula[c.capacidad];

        copiarConjuntos(c.conjunto, c.num_particulas, this->conjunto);

        return *this;
    }
}



ConjuntoParticulas ConjuntoParticulas::operator+(const ConjuntoParticulas &c){
    
    ConjuntoParticulas resultado(*this); //usamos el constructor de copia para guardar el primer conjunto
    resultado.reservarMemoria(resultado.size()+ c.size()); //reservamos memoria para almacenar los dos conjuntos
    
    for(int i = 0; i < c.size(); i++){
        resultado.agregar(c.conjunto[i]);//usamos el metodo agregar para asegurarnos de que la particula no se encuentra repetida
    }
    
    return resultado;
}
void ConjuntoParticulas::operator+=(const Particula &p){
    agregar(p);
}
//No es necesario hacer comprobacion del indice en ninguna de las dos sobrecargas ya que se hace en la llamada al metodo
void ConjuntoParticulas::operator-=(const int &i){
    borrar(i);
}

ostream& operator<<(ostream &flujo, ConjuntoParticulas &c){
   
   flujo << "Particulas: " << c.size() << "\n";
    for(int i = 0; i < c.size(); i++){
        flujo << "P" << i << " => " << c.obtener(i).toString() << "\n";
    }
    
    return flujo;
}

istream& operator>>(istream &flujo, ConjuntoParticulas &c){
    string salto;
    int util;
    Particula p;
    
    flujo >> salto >> util;   
    
    for(int i = 0; i < util; i++){
        flujo >> p;
        c.agregar(p);//agregar se encarga de reservar mas memoria
    }

    
    return flujo;
}

void ConjuntoParticulas::operator+=(const ConjuntoParticulas &c){
    for(int i = 0; i < c.num_particulas; i++){
        agregar(c.conjunto[i]);
    }
}