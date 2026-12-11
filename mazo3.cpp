#include "mazo3.h"
#include "carta3.h"
#include <SFML/Graphics.hpp>
#include <ctime>
#include <random>
#include <iostream>
using namespace std;
using namespace sf;

carta3 mazo3::tomarcarta(){
	//para tomar una carta del mazo
	if(cartas.empty()){
		throw runtime_error("No hay cartas en el mazo");
	}
	carta3 c= cartas.back();
	cartas.pop_back(); //elimino la carta del mazo si la tomamos 
	cout << "Carta tomada del mazo: " << c.valor << " de " << c.palo << endl;
	return c;
}
void mazo3::barajar(){
	//para mezclar las cartas
	auto r=default_random_engine(time(nullptr));
	shuffle(cartas.begin(),cartas.end(),r);
}
void mazo3::agregarcarta(const carta3 &c){ //para cuando se reinicia el mazo 
	cartas.push_back(c);
	cout << "Cantidad de cartas en el mazo ahora: " << cartas.size() << endl; 
}
