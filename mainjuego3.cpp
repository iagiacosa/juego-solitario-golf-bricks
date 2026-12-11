#include "mainjuego3.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include "carta3.h"
#include "mazo3.h"
#include "juego3.h"
#include <fstream>
#include "ventanafinaljuego3.h"
#include "boton3.h"
using namespace std;
using namespace sf;

mainjuego3::mainjuego3(int monedasiniciales): cantmonedas(monedasiniciales){
	font2.loadFromFile("pixar.ttf");
	
	b.cargartextodesdearchivo3();
	
	botonregreso.setSize(Vector2f(140,70));
	botonregreso.setFillColor(Color(255,255,255,0));
	botonregreso.setPosition(1050,8);
	
	if(!cartadadavuelta.loadFromFile("catras.png")){
		cerr<<"error al cargar la carta dada vuelta ";
	}
	
	c=0;
	
	texturas=vector<Texture>(52);
	nomcartas ={"c","d","t","p"};
	
	reiniciar=false;
	salir=false;
}

void mainjuego3::distribuircartas(mazo3 &maz,vector<vector<carta3>>&pilas, Texture &cartadadavuelta, RenderWindow &w){
	//distribuyo las cartas 
	for(int i=0;i<7;i++){ //7 pilas
		vector<carta3>pilaactual;
		for(int j=0;j<=i;j++){ //cantidad de cartas por pila (1 menos que el n de la fila)
			carta3 c=maz.tomarcarta();
			c.visible=(j==i); //solo la ultima carta esta visible
			c.voltear(cartadadavuelta);
			c.posicion(150+i*130,50+j*30);
			
			c.s.setScale(3.8f,3.8f);
			pilaactual.push_back(c);
		}
		pilas.push_back(pilaactual);
	}
}

void mainjuego3::inicializarzonasvacias(vector<Vector2f> &zonasvacias, vector<vector<carta3>> &pilas){
	//inicializo las zonas vacias 
	zonasvacias.clear();
	for(int i=0;i<pilas.size();i++){
		if(pilas[i].empty()){
			zonasvacias.push_back(Vector2f(150+i*130,50));
		}
	}
}
void mainjuego3::reiniciarmazo(mazo3 &maz, vector<carta3> &mazodescarte, const Texture &cartadadavuelta){
	//si nos quedamos sin cartas en el mazo agregamos las cartas del mazo descarte al mazo normal y mezclamos
	for(auto &c:mazodescarte){
		c.visible=false;
		c.voltear(cartadadavuelta);
		maz.agregarcarta(c);
	}
	mazodescarte.clear();
	maz.barajar();
}
void mainjuego3::voltearcartainicial(carta3 &c, const Texture &cartadadavuelta){
	//si es la primera carta tiene que eestar boca para arriba
	c.visible=false;
	c.voltear(cartadadavuelta);
}
void mainjuego3::play(){
	RenderWindow w(VideoMode(1200,980),"Solitario");
	//cargo las texturas de mis cartas
	for(int j=0;j<nomcartas.size();j++){
		string palo=nomcartas[j];
		for(int i=1;i<=13;i++){
			string nomarch=to_string(i)+palo+".png";
			texturas[c].loadFromFile(nomarch);
			c++;
		}
	}
	c=0;
	//creo y cargo las cartas 
	for(int j=0;j<nomcartas.size();j++){
		string palo=nomcartas[j];
		for(int i=1;i<=13;i++){
			carta3 nuevacarta=carta3(texturas[c],i,palo[0],true);
			voltearcartainicial(nuevacarta,cartadadavuelta);
			maz.agregarcarta(nuevacarta);
			c++;
		}
	}
	maz.barajar(); //mezclo las cartas
	
	distribuircartas(maz,pilas,cartadadavuelta, w); //distruibuimos las cartas
	inicializarzonasvacias(zonasvacias,pilas); //inicializamos las zonas vacias
	
	if(!maz.cartas.empty()){
		cartadelmazo= maz.tomarcarta();  
		cartadelmazo.posicion(40,50); // la ubicamos a todas una arriba de la otra
	}
	
	ventanafinaljuego3 v(font2,cantmonedas); //llamo a la clase ventanafinal
	while(w.isOpen()) {
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed){
				w.close();	
			} 
			if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
				Vector2i mousepos =Mouse::getPosition(w);
				Vector2f mouseposw = w.mapPixelToCoords(mousepos);
				if(cartadelmazo.s.getGlobalBounds().contains(mouseposw.x,mouseposw.y)){ //si tocas la carta del mazo
					if(!maz.cartas.empty()){ //si el mazo tiene cartas todavia
						carta3 nuevacarta=maz.tomarcarta(); //tomamos una carta
						nuevacarta.voltear(cartadadavuelta); //damos vuelta la carta 
						nuevacarta.posicion(40,150); //colocamos la carta en una nueva posicion
						mazodescarte.push_back(nuevacarta); //metemos la carta dentro del mazo descarte
					} else {
						reiniciarmazo(maz,mazodescarte,cartadadavuelta); //si no hay cartas se reinicia 
					}
				}else { //si tocas la carta del juego
					j.eventos(w,e,pilas,zonasvacias,mazodescarte); //procesamos los eventos
					inicializarzonasvacias(zonasvacias,pilas);
				}
			}
			if(e.type==Event::MouseButtonPressed){
				if(botonregreso.getGlobalBounds().contains(e.mouseButton.x,e.mouseButton.y)){
					w.close();
				}
			}
		}
		dibujar(w,e);
		
		if(j.verificarvictoria(pilas)){ //si no hay mas cartas se muestra la ventana final
			v.mostrar(w,reiniciar,salir);
			cantmonedas=cantmonedas+100;
			cout<<"has ganado "<<endl;
			break;
		}
		w.display();
	}
}
void mainjuego3::dibujar(RenderWindow &w, Event &e){
	w.clear(Color(0,128,0));
	//dibujamos las zonas vacias y el mazodescarte
	j.dibujar(w,zonasvacias,mazodescarte);
	
	//dibujamos las caartas del juego 
	for(int i=0;i<pilas.size();i++){
		vector<carta3>&pila =pilas[i];
		for(int j=0;j<pila.size();j++){
			carta3 &c=pila[j];
			w.draw(c.s);
		}
	}
	
	if (!maz.cartas.empty()) {
		w.draw(cartadelmazo.s);
	}
	
	if (!mazodescarte.empty()) {
		for (size_t i = 0; i < mazodescarte.size(); i++) {
			mazodescarte[i].posicion(40, 150);
			w.draw(mazodescarte[i].s);
		}
	}
	
	//llamo al metodo boton
	b.bot3(w,e);
	b.time(w,e);
	b.dibujar(w);
}
int mainjuego3::vermon(){
	return cantmonedas;
}
