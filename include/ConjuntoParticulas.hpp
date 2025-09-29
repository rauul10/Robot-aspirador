
/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#ifndef CONJUNTOPARTICULAS_HPP
#define CONJUNTOPARTICULAS_HPP
#include"Particula.hpp" 
#include <string>

using namespace std;

class ConjuntoParticulas {
    
private:
    
    Particula* conjunto;
    int capacidad;
    int num_particulas;
    
    const int TAM_BLOQUE = 3;
 
    //Metodos auxiliares
    void reservarMemoria(const int &nuevaCapacidad);
    void copiarConjuntos(const Particula* origen, const int &numParticulas, Particula* destino);       
    void liberarMemoria();
    
public:
    
    
    ConjuntoParticulas(const int &n = 0);
    ConjuntoParticulas(const ConjuntoParticulas& orig);
    virtual ~ConjuntoParticulas();
    //En esta clase si que necesitamos Constructor de copia, destructor y la sobrecarga del operador "=" 
    //Esto se debe a que sin ellos tendriamos problemas a la hora de asignar conjuntos y a la de destruirlos (por la memoria dinamica)
    //El destructor se encarga de liberar la memoria de los conjuntos en el momento en que se van a destruir
    //Y sin el constructor de copia y la sobrecarga de "=" tendriamos problemas en las asignaciones ya que 
    
    
    int size() const;
    void agregar(const Particula &p);
    void borrar(const int &i);
    Particula& obtener(const int i);
    const Particula& obtener(const int i) const;
    void reemplazar(const int &i, const Particula &p);
    void mover(int tipo_mov = 0);
    void gestionarColisiones();
    string toString() const;
    
    //Sobrecarga
    Particula& operator[](const int i);
    const Particula& operator[](const int i) const;
    ConjuntoParticulas operator=(const ConjuntoParticulas &c);
    ConjuntoParticulas operator+(const ConjuntoParticulas &c);
    void operator+=(const Particula &p);
    void operator-=(const int &i);
    
    void operator+=(const ConjuntoParticulas &c);
};

ostream& operator<<(ostream &flujo, ConjuntoParticulas &c);
istream& operator>>(istream &flujo, ConjuntoParticulas &c);
#endif /* CONJUNTOPARTICULAS_HPP */

