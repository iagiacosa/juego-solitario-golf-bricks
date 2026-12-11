#include "boton3.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include "carta3.h"
#include "mazo3.h"
#include "juego3.h"
#include <fstream>
#include "ventanafinaljuego3.h"
using namespace std;
using namespace sf;

boton3::boton3():cantmonedas(0) {
	mostrarinfo3=false;
	contenidoarchivo3=" ";
	nomarch="comojugarsolitario.txt";
	font.loadFromFile("Silkscreen-Regular.ttf");
	font2.loadFromFile("pixar.ttf");
	segundos=0;
	minutos=0;
	hora=0;
	
	textinfo.setFont(font);
	textinfo.setCharacterSize(27);
	textinfo.setFillColor(Color::Black);
	textinfo.setPosition(10.f,250.f);
	
	//creo el boton
	b.setSize(Vector2f(140.f,70.f));
	b.setPosition(1050.f,90.f);
	b.setFillColor(Color(255,255,255,0));
	
	//creo el texto del boton
	botoninfo.setString("+INFO");
	botoninfo.setFont(font2);
	botoninfo.setCharacterSize(27);
	botoninfo.setFillColor(Color::White);
	botoninfo.setPosition(b.getPosition().x+15.f,b.getPosition().y-1.f);
	
	botonregreso.setSize(Vector2f(140,70));
	botonregreso.setFillColor(Color(255,255,255,0));
	botonregreso.setPosition(1050,8);
	
	textregresar.setCharacterSize(27);
	textregresar.setFont(font2);
	textregresar.setFillColor(Color::White);
	textregresar.setPosition(1070.f,10.f);
	textregresar.setString("BACK");
	
	monedas.setFont(font2);
	monedas.setString("Monedas: " + to_string(cantmonedas));
	monedas.setCharacterSize(27);
	monedas.setFillColor(Color::White);
	monedas.setPosition(10.f,10.f);
	
	textotiempo.setFont(font2);
	textotiempo.setCharacterSize(27);
	textotiempo.setFillColor(Color::White);
	textotiempo.setPosition(400.f,10.f);
}

void boton3::cargartextodesdearchivo3(){
	//para cargar el archivo de texto
	ifstream arch(nomarch);
	if(not arch.is_open()){
		throw runtime_error("error");
	}
	string linea;
	
	contenidoarchivo3="";
	while(getline(arch,linea)){
		contenidoarchivo3=contenidoarchivo3+linea+"\n";
	}
	arch.close();
}

//para el boton de informacion
void boton3::bot3(RenderWindow &w, Event &e){		
	w.draw(b);
	w.draw(botoninfo);
	if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
		Vector2i mousepos=Mouse::getPosition(w);
		if(b.getGlobalBounds().contains((float)mousepos.x,(float)mousepos.y)){
			mostrarinfo3=!mostrarinfo3; //mostrar y ocultar la informacion
		}
	}
	if(mostrarinfo3){
		textinfo.setString(contenidoarchivo3);
		w.draw(textinfo);
	} 
}

void boton3::dibujar(RenderWindow &w){
	//w.draw(textotiempo);
	w.draw(botonregreso);
	w.draw(monedas);
	w.draw(textregresar);
}
void boton3::time(RenderWindow &w, Event &e){ //le ponemos un cronometro del tiempo 
	segundos=cronometro.getElapsedTime().asSeconds();
	
	if(segundos>=60){
		minutos+=(int)(segundos/60);
		cronometro.restart();
	} 
	int segundosrestantes=(int)segundos%60;
	textotiempo.setString("TIME: " + to_string((int)minutos)+"m, "+to_string((int)segundosrestantes)+"s");
	if(minutos>=60){
		hora=hora+1;
		minutos=0;
	}
	w.draw(textotiempo);
}
