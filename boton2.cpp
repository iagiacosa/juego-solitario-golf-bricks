#include "boton2.h"
#include <SFML/Graphics.hpp>
#include <fstream>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/Font.hpp>
using namespace sf;
using namespace std;

boton2::boton2(){
	mostrarinfo=false;
	contenidoarchivo=" ";
	font.loadFromFile("Silkscreen-Regular.ttf");
	font2.loadFromFile("pixar.ttf");
	nomarch="comojugarbrickbreaker.txt";
}

//para cargar el archivo de texto
void boton2::cargartextodesdearchivo(){
	ifstream arch(nomarch);
	if(not arch.is_open()){
		throw runtime_error("error");
	}
	string linea;
	contenidoarchivo="";
	while(getline(arch,linea)){
		contenidoarchivo=contenidoarchivo+linea+"\n";
	}
	arch.close();
}

//para el boton de informacion
void boton2::bot(RenderWindow &w, Event &e){
	w.draw(b);
	w.draw(botoninfo);
	if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
		Vector2i mousepos=Mouse::getPosition(w);
		if(b.getGlobalBounds().contains((float)mousepos.x,(float)mousepos.y)){
			mostrarinfo=!mostrarinfo; //mostrar y ocultar la informacion
		}
	}
	if(mostrarinfo){
		textinfo.setString(contenidoarchivo);
		w.draw(textinfo);
	}
}		
void boton2::inicializar(){
	textinfo.setFont(font);
	textinfo.setCharacterSize(25);
	textinfo.setFillColor(Color::White);
	textinfo.setPosition(10.f,200.f);
	
	//creo el boton
	b.setSize(Vector2f(100.f,30.f));
	b.setPosition(480.f,10.f);
	b.setFillColor(Color(255,255,255,0));
	
	//creo el texto del boton
	botoninfo.setString("+INFO");
	botoninfo.setFont(font2);
	botoninfo.setCharacterSize(23);
	botoninfo.setFillColor(Color::White);
	botoninfo.setPosition(b.getPosition().x+15.f,b.getPosition().y-1.f);
	
	textregresar.setCharacterSize(24);
	textregresar.setFont(font2);
	textregresar.setFillColor(Color::White);
	textregresar.setPosition(300.f,10.f);
	textregresar.setString("BACK");
}
void boton2::botgenerales(RenderWindow &w,int nivelactual, int vidas, int cantmonedas){
	niv.setFont(font2);
	tirosText.setFont(font2);
	monedas.setFont(font2);
	
	tirosText.setString("Tiros restantes: " + to_string(vidas));
	niv.setString("Nivel: " + to_string(nivelactual));
	monedas.setString("Monedas: " + to_string(cantmonedas));
	
	tirosText.setCharacterSize(24);
	niv.setCharacterSize(24);
	monedas.setCharacterSize(24);
	
	tirosText.setFillColor(Color::White);
	niv.setFillColor(Color::White);
	monedas.setFillColor(Color::White);
	
	tirosText.setPosition(10.f,850.f);
	niv.setPosition(400.f,850.f);
	monedas.setPosition(10.f,10.f);
	
	w.draw(tirosText);
	w.draw(niv);
	w.draw(monedas);
	w.draw(textregresar);
}

