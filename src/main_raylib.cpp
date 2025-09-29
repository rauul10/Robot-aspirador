/*
NOMBRE Y APELLIDOS: Raul Gutierrez Jimenez
DNI: 41658319Y
GRUPO DE PR´ACTICAS: (Lunes)
*/


#include "raylib.h"
#include "ConjuntoParticulas.hpp"
#include <iostream>

using namespace std;



//si pulso derecha "x" positivo abajo "y" positivo
//si pulso izquierda "X" negativo arriba "y" negativo
void leerTeclado(Particula &robot) { 
    //Configuramos el movimiento con las flechas del teclado
    Vector2D vel = robot.getVelocidad(); 
    if(IsKeyPressed(KEY_RIGHT) && vel.getX() < 0){
        vel.setX(-vel.getX());
    }
    if(IsKeyPressed(KEY_DOWN) && vel.getY() < 0){
        vel.setY(-vel.getY());
    }    
    if(IsKeyPressed(KEY_LEFT) && vel.getX() > 0){
        vel.setX(-vel.getX());
    }
    if(IsKeyPressed(KEY_UP) && vel.getY() > 0){
        vel.setY(-vel.getY());
    }
        
    robot.setVelocidad(vel); 
} 


int main(int argc, char* argv[]){
    const int SCREEN_WIDTH = 600; const int SCREEN_HEIGHT = 600;
   
    int RadioAspirador = stoi(argv[1]);
    int num_P = stoi(argv[2]);
    Vector2D ultimaVel;
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Robot Aspirador");
    SetTargetFPS(60);
    
    Particula robot;
    robot.setPosicion(Vector2D(0.0+RadioAspirador,0.0+RadioAspirador)); //Hacemos que aparezca en la esquina superior izquierda
    robot.setRadio(RadioAspirador);
    robot.setAceleracion(Vector2D(0.0,0.0));
    
    
    ConjuntoParticulas c(num_P);
    
    bool limpio = false;
    
    while(!WindowShouldClose()){
        leerTeclado(robot);
        if(IsKeyPressed(KEY_ENTER)){
            for(int i = 0; i < num_P; i++){
            //Hacemos que se añadan particulas cuando pulsamos enter
            //Como el programa se ejecuta al pulsar enter tambien nos sirve para crear la primera tanda
            //Si se ejecutara de otro modo habria que hacer un bucle inicial fuera del while para añadirlas
                Particula p;
                p.setAceleracion(Vector2D(0.0,0.0));
                c += p; 
                
            }
            
            if(limpio){//Hacemos que el robot se vuelva a mover
                robot.setVelocidad(ultimaVel);                
                limpio = false;
            }
        }
        robot.mover().rebotar();
        
        c.mover(1);
        c.gestionarColisiones();        
        //asignamos el movimiento al robot y al conjunto de particulas
        
        
        for(int i = 0; i < c.size();){
        //Eliminamos las particulas que colisionan con el robot (las aspira)
            if(robot.colision(c[i])){
                c -= i;
            } else{
                i++;
            }
        }

        if(c.size() == 0 && !limpio){//Detiene el robot cuando el numero de particulas es 0
            
            ultimaVel = robot.getVelocidad();
            //guardo la velocidad antes de asignarle 0 para poder reasignarla si añado mas particulas
            robot.setAceleracion(Vector2D(0.0,0.0));
            robot.setVelocidad(Vector2D(0.0, 0.0));
            
            limpio = true;
        }
        
        ClearBackground(RAYWHITE);
        DrawCircle((int)robot.getPosicion().getX(), (int)robot.getPosicion().getY(), robot.getRadio(), BLUE);
        //Dibujamos el robot aspirador de color azul a partir de su posicion y el radio que le asignamos al ejecutar el programa.
        for (int i = 0; i < c.size(); i++) { 
            Vector2D pos = c[i].getPosicion(); 
            double r = c[i].getRadio(); 
            DrawCircle((int)pos.getX(), (int)pos.getY(), r, RED); 
            //Dibujamos las particulas a partir de su posicion, radio y les asignamos el color rojo
        } 
        
        if(limpio){
            DrawText("La habitación está limpia!", 50, 280, 40, DARKGREEN); 
            //enviamos el mensaje por pantalla y lo ajustamos a la anchura, altura y le ponemos un tamaño y color de letra
        }
        
        
        EndDrawing();
       

        
    }
    
    CloseWindow();
}