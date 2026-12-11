#include "boton1.h"
#include <fstream>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics/CircleShape.hpp>
using namespace std;

//cargo los botones necesarios que posee el juego (monedas, tiros, +info)

boton1::boton1(Font &font1, Font &font22): font(font1), font2(font22){
	contenidoarchivo=" ";
	mostrarinfo=false;
	//nombre del archivo donde se aloja el texto
	nomarch="comojugargolf.txt";
}
//archivo de texto
void boton1::cargartextodesdearchivo(){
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
void boton1::botinfo(RenderWindow &w, Event &e){
	//dibujamos el boton y su texto 
	w.draw(b); 
	w.draw(botoninfo);
	if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
		Vector2i mousepos=Mouse::getPosition(w);
		if(b.getGlobalBounds().contains((float)mousepos.x,(float)mousepos.y)){
			mostrarinfo=!mostrarinfo; //mostrar y ocultar la informacion
		}
	}
	if(mostrarinfo){
		//si se apreto el boton entonces mostrar el texto 
		textinfo.setString(contenidoarchivo);
		w.draw(textinfo);
	}
}
void boton1::inicializar(){
	//establezco la forma que va a tener el texto del archivo leido
	textinfo.setFont(font);
	textinfo.setCharacterSize(25);
	textinfo.setFillColor(Color::Black);
	textinfo.setPosition(10.f,200.f);
	
	//creo el boton 
	b.setSize(Vector2f(100.f,60.f));
	b.setPosition(480.f,7.f);
	b.setFillColor(Color(0,0,0,0));
	
	//creo el texto del boton
	botoninfo.setString("+INFO");
	botoninfo.setFont(font2);
	botoninfo.setCharacterSize(25);
	botoninfo.setFillColor(Color::Black);
	botoninfo.setPosition(b.getPosition().x+2.f,b.getPosition().y-1.f);
	
	textregresar.setCharacterSize(25);
	textregresar.setFont(font2);
	textregresar.setFillColor(Color::Black);
	textregresar.setPosition(300.f,7.f);
	textregresar.setString("BACK");
}
void boton1::botgenerales(RenderWindow &w, int canttiros, int niveles, int cantmonedas){
	//creo botones para los niveles, la cantidad de tiros y monedas
	Text niv;
	Text tirosText;
	Text monedas;
	
	niv.setFont(font2);
	tirosText.setFont(font2);
	monedas.setFont(font2);
	
	tirosText.setString("TIROS RESTANTES: " + to_string(canttiros));
	niv.setString("NIVEL: " + to_string(niveles));
	monedas.setString("MONEDAS: " + to_string(cantmonedas));
	
	tirosText.setCharacterSize(22);
	niv.setCharacterSize(22);
	monedas.setCharacterSize(22);
	
	tirosText.setFillColor(Color::Black);
	niv.setFillColor(Color::Black);
	monedas.setFillColor(Color::Black);
	
	tirosText.setPosition(10.f,850.f);
	niv.setPosition(400.f,850.f);
	monedas.setPosition(10.f,10.f);
	
	w.draw(tirosText);
	w.draw(niv);
	w.draw(monedas);
	w.draw(textregresar);
}

