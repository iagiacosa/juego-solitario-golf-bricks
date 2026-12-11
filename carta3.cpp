#include "carta3.h"
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;
using namespace sf;
carta3::carta3():valor(0),palo(' '), visible(false),texturafrente(nullptr), texturareverso(nullptr){
	//por defecto inicializamos 
}

carta3::carta3(Texture &textura, int val, char pal, bool vis):valor(val), palo(pal),visible(vis),texturafrente(&textura), texturareverso(nullptr) {
	s.setTexture(textura); 
	s.setScale(3.8f,3.8f);
}
//sobrecarga de operaciones para poder comparar dos cartas 
bool carta3::operator==(const carta3 &c) const {
	//accedemos al valor y al palo
	return this->valor == c.valor && this->palo == c.palo;
}

void carta3::posicion(float x, float y){
	//establecemos la posicion de las cartas
	s.setPosition(x,y);
}
void carta3::voltear(const  Texture &texturareverso){ //para dar vuelta una carta
	if(visible){
		s.setTexture(*texturafrente);
	} else {
		s.setTexture(texturareverso);
	}
	visible=!visible;
}

bool carta3::vercolor(){
	return palo=='c' || palo=='d'; //rojas else negras
}
