#include "obstaculos1.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
using namespace std;
using namespace sf;
///cargo los escenarios, los obstaculos y las imagenes

obstaculos1::obstaculos1() {
	if(!tbloques.loadFromFile("bloquesgolf.png")){
		cerr<<"Error al cargar la textura del obstaculo";
	}
	if(!tarena.loadFromFile("arena1.png")){
		cerr<<"Error al cargar la textura de la arena";
	}
	if(!tagua1.loadFromFile("agua1.png")){
		cerr<<"Error al cargar la textura del agua1";
	}
	if(!tagua2.loadFromFile("agua2.png")){
		cerr<<"Error al cargar la textura del agua2";
	}
	if(!tagua3.loadFromFile("agua3.png")){
		cerr<<"Error al cargar la textura del agua3";
	}
}

void obstaculos1::cargarobstaculos(int nivel){
	agua.clear();
	arena.clear();
	bloques.clear();
	
	//cargamos las imagenes y texturas dependiendo del nivel
	if(nivel==2){
		Sprite arena1(tarena);
		arena1.setPosition(300.f,20.f);
		arena1.setScale(0.2,0.2);
		arena.push_back(arena1);
		
		Sprite arena2(tarena);
		arena2.setPosition(90.f,500.f);
		arena2.setScale(0.2,0.2);
		arena.push_back(arena2);
		
		Sprite bloque1(tbloques);
		bloque1.setScale(0.7,0.7);
		bloque1.setPosition(0.f,200.f);
		bloques.push_back(bloque1);
		
		Sprite bloque2 (tbloques);
		bloque2.setScale(0.7,0.7);
		bloque2.setPosition(350.f,400.f);
		bloques.push_back(bloque2);
		
	} else if (nivel==1){
		
		Sprite agua1(tagua1);
		agua1.setPosition(150.f,200.f);
		agua1.setScale(0.15,0.15);
		agua.push_back(agua1);
		
		Sprite agua3(tagua3);
		agua3.setPosition(380.f,100.f);
		agua3.setScale(0.2,0.2);
		agua.push_back(agua3);
		
		Sprite agua2(tagua2);
		agua2.setPosition(80.f,500.f);
		agua2.setScale(0.2,0.2);
		agua.push_back(agua2);
		
		
	} else if(nivel==3){
		
		Sprite bloque1(tbloques);
		bloque1.setScale(0.8,0.7);
		bloque1.setPosition(0.f,200.f);
		bloques.push_back(bloque1);
		
		Sprite bloque2 (tbloques);
		bloque2.setScale(0.8,0.7);
		bloque2.setPosition(500.f,200.f);
		bloques.push_back(bloque2);
		
		Sprite bloque3(tbloques);
		bloque3.setScale(0.8,0.7);
		bloque3.setPosition(0.f,466.67);
		bloques.push_back(bloque3);
		
		Sprite bloque4 (tbloques);
		bloque4.setScale(0.8,0.7);
		bloque4.setPosition(500.f,466.67);
		bloques.push_back(bloque4);
		
		Sprite arena1(tarena);
		arena1.setPosition(300.f,300.f);
		arena1.setScale(0.2,0.2);
		arena.push_back(arena1);
		
	}
}

void obstaculos1::dibujar(RenderWindow &w){
	for(int i=0;i<agua.size();i++){
		w.draw(agua[i]);
	};
	for(int i=0;i<arena.size();i++){
		w.draw(arena[i]);
	};
	for(int i=0;i<bloques.size();i++){
		w.draw(bloques[i]);
	};
}
bool obstaculos1::colision(CircleShape &player, Vector2f &velocidad, bool &reiniciarnivel) {
	Vector2f posplayer =player.getPosition();
	float deteccion=0.49f; //para reducir el radio de deteccion
	bool hubocolision=false;
	for(int i=0;i<agua.size();i++){
		Vector2f posagua= agua[i].getPosition();
		FloatRect bounds=agua[i].getGlobalBounds();
		Vector2f centro={posagua.x+bounds.width/2.f,posagua.y+bounds.height/2.f};
		float distancia=sqrt(pow(centro.x-posplayer.x,2)+pow(centro.y-posplayer.y,2));
		float rango=agua[i].getGlobalBounds().width/2;
		if(distancia<rango*deteccion){
			reiniciarnivel=true; //si toca el agua se reinicia el nivel
			return true; //hubo colision
		}
	}
	for(int i=0;i<arena.size();i++){
		Vector2f posarena= arena[i].getPosition();
		FloatRect bounds=arena[i].getGlobalBounds();
		Vector2f centro={posarena.x + bounds.width/2.f,posarena.y + bounds.height/2.f};
		float distancia=sqrt(pow(centro.x-posplayer.x,2)+pow(centro.y-posplayer.y,2));
		float rango=arena[i].getGlobalBounds().width/2;
		if(distancia<rango*deteccion){
			velocidad=velocidad*0.98f; //si toca la arena solamente se reduce la velocidad
			return false; //no hubo colision
		}
	}
	for(int i=0;i<bloques.size();i++){
		//si toca un bloque rebota
		FloatRect playerbounds=player.getGlobalBounds();
		FloatRect bloquebounds=bloques[i].getGlobalBounds();
		if(playerbounds.intersects(bloquebounds)){
			if(playerbounds.left<bloquebounds.left or playerbounds.left+playerbounds.width>bloquebounds.left+bloquebounds.width){
				velocidad.x=-velocidad.x; //para que rebote en x
			} 
			if(playerbounds.top<bloquebounds.top or playerbounds.top+playerbounds.height>bloquebounds.top+bloquebounds.height){
				velocidad.y=-velocidad.y; //para que rebote en y
			}
			hubocolision= true;
		}
	}
	return hubocolision;
}

