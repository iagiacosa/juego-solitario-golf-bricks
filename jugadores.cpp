#include "jugadores.h"
#include <string>
#include <SFML/Graphics.hpp>
using namespace std;

jugadores::jugadores():nombre(""),cantmonedas(0){}
jugadores::jugadores(const string &nombre, int cantmonedas):nombre(nombre), cantmonedas(cantmonedas) {}
jugadores::~jugadores(){}

int jugadores::obtenermonedas() const{
	//para obtener monedas del jugador 
	return cantmonedas;
}
string jugadores::obtenernombre() const{
	//para obtener el nombre del jugador
	return nombre;
}
void jugadores::establecermonedas(int cantmonedas){
	this->cantmonedas=cantmonedas;
}
void jugadores::establecernombre(const string &nombre){
	this->nombre=nombre;
}

