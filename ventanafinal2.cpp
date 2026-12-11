#include "ventanafinal2.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;
using namespace sf;

///BOTONES DE SALIR Y REINICIAR

ventanafinal2::ventanafinal2(Font &font, int cantmonedas) {
	textofin.setString("HAS GANADO!");
	textofin.setFont(font);
	textofin.setCharacterSize(60);
	textofin.setFillColor(Color::White);
	textofin.setPosition(15.f,50.f);
	
	rectangulosbotones[0].setSize(Vector2f(300.f,70.f));
	rectangulosbotones[0].setPosition(150.f,300.f);
	rectangulosbotones[0].setFillColor(Color::Black);
	
	botones[0].setString("REINICIAR");
	botones[0].setFont(font);
	botones[0].setCharacterSize(30);
	botones[0].setFillColor(Color::White);
	botones[0].setPosition(190.f,315.f);
	
	rectangulosbotones[1].setSize(Vector2f(300.f,70.f));
	rectangulosbotones[1].setPosition(150.f,400.f);
	rectangulosbotones[1].setFillColor(Color::Black);
	
	botones[1].setString("SALIR");
	botones[1].setFont(font);
	botones[1].setCharacterSize(30);
	botones[1].setFillColor(Color::White);
	botones[1].setPosition(190.f,415.f);
	
	monedas.setString("+10 MONEDAS");
	monedas.setFont(font);
	monedas.setCharacterSize(60);
	monedas.setFillColor(Color::White);
	monedas.setPosition(5.f,550.f);
	
}
void ventanafinal2::mostrar(RenderWindow &w, int &nivelactual, int &vidas, bool &reiniciar, bool &salir){
	while(w.isOpen()){
		Event e;
		while(w.pollEvent(e)){
			if(e.type==Event::Closed){
				w.close();
			}
			if(mostrarboton(reiniciar,e,rectangulosbotones[0],botones[0],w)){
				nivelactual=1;
				vidas=3;
				reiniciar=true;
				return;
			}
			if(mostrarboton(reiniciar,e,rectangulosbotones[1],botones[1],w)){
				salir=true;
				return;
			}
		}
		dibujar(w,e);
	}
}
void ventanafinal2::dibujar(RenderWindow &w, Event &e){
	w.clear(Color::Magenta);
	w.draw(textofin);
	w.draw(monedas);
	
	for(int i=0;i<2;i++){
		w.draw(rectangulosbotones[i]);
		w.draw(botones[i]);
	}
	w.display();
}
bool ventanafinal2::mostrarboton(bool &boton, Event &e, RectangleShape &botonrectangulo, Text &botontexto, RenderWindow &w){
	if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
		Vector2i mousepos =Mouse::getPosition(w);
		if(botonrectangulo.getGlobalBounds().contains((float)mousepos.x,(float)mousepos.y)){
			boton=true;
			return true;
		}
	}
	return false;
}
