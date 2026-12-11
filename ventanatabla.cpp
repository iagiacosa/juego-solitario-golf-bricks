#include "ventanatabla.h"
#include "tabla.h"
#include <SFML/Graphics.hpp>
#include <sstream>
#include "jugadores.h"
#include <functional>
using namespace std;
using namespace sf;

ventanatabla::ventanatabla(tabla& t, int& cantmonedas): t(t), cantmonedas(cantmonedas),w(VideoMode(500,500), "INGRESE SU NOMBRE"){
	font2.loadFromFile("pixar.ttf");
	
	textoinicio.setFont(font2);
	textoinicio.setCharacterSize(24);
	textoinicio.setString("RANKING ");
	textoinicio.setFillColor(Color::White);
	textoinicio.setPosition(150,20);
	
	nombrejugador.setFont(font2);
	nombrejugador.setCharacterSize(20);
	nombrejugador.setFillColor(Color::White);
	nombrejugador.setString("");
	nombrejugador.setPosition(20,70);
}
void ventanatabla::procesareventos(function<void(const string&)> callback){
	vector<jugadores> j =t.obtenermayorjugador();
	stringstream ss;
	for(const auto& jugador:j){
		ss<<jugador.obtenernombre()<<" : "<<jugador.obtenermonedas()<<" monedas\n";
	}
	nombrejugador.setString(ss.str());
	
	string linea;
	while(w.isOpen()){
		Event e;
		while(w.pollEvent(e)){
			if(e.type==Event::Closed){
				actualizarmonedas(linea, cantmonedas);
				w.close();
			} else if(e.type==Event::TextEntered){//para poder ingresar los nombres de los usuarios 
				if(e.text.unicode<128){
					char c=static_cast<char>(e.text.unicode);
					if(c=='\b' and !linea.empty()){
						linea.pop_back();
					} else if(c!='\b'){
						linea=linea+c;
					}
					nombrejugador.setString(linea);
				}
			} else if(e.type==Event::KeyPressed and e.key.code==Keyboard::Return){
				jugadores nuevojugador(linea,cantmonedas);
				t.agregarjugador(nuevojugador);
				t.guardar();
				callback(linea); //para poder usar el nombre en patalla inicial
				w.close();
			}
		}
		dibujar(w);
	}
}

void ventanatabla::dibujar(RenderWindow &w){
	w.clear();
	w.draw(textoinicio);
	w.draw(nombrejugador);
	w.display();
}

void ventanatabla::actualizarmonedas(const string& nombre, int nuevasmonedas){
	cantmonedas=nuevasmonedas;
	t.actualizarmonedas(nombre, nuevasmonedas);
}
