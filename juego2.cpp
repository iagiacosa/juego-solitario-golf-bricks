#include "juego2.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include "ventanafinal2.h"
using namespace std;
using namespace sf;

juego2::juego2(int monedasiniciales) {
	nivelactual=1;
	vidas=3;
	cantmonedas=monedasiniciales;
	
	//creo la pelota
	player.setRadius(15);
	player.setFillColor(Color::White);
	player.setPosition(290,750);
	
	//creo la barrita
	bloque.setSize(Vector2f(100.f,20.f));
	bloque.setFillColor(Color::Cyan);
	
	posoriginal= Vector2f(255,810);
	bloque.setPosition(posoriginal);
	
	semueve=false; 
	searrastra=false;
	resetrectangulo=false;
	
	velocidad=Vector2f(50.f,-600.f);
	
	font2.loadFromFile("pixar.ttf");
	
	reiniciar=false;
	salir=false;
	
	botonregreso.setSize(Vector2f(130,40));
	botonregreso.setFillColor(Color(255,255,255,0));
	botonregreso.setPosition(300.f,7.f);
	
}

void juego2::play(){
	RenderWindow w(VideoMode(600,900),"BRICK BREAK");
	w.setFramerateLimit(60);
	
	//cargo los botones del juego
	b.cargartextodesdearchivo();
	b.inicializar();
	
	//cargo los niveles
	o.cargarniveles(nivelactual);
	
	ventanafinal2 v(font2,cantmonedas);
	
	while(w.isOpen()) {
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed){
				w.close();	
			} 
			if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Right){
				if(not semueve){
					semueve=true; //para que se mueva la pelota hay que apretar click derecho
				}
			}
			if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
				Vector2i mousepos= Mouse::getPosition(w);
				if(botonregreso.getGlobalBounds().contains(mousepos.x,mousepos.y)){
					w.close();//cerrar la ventana si se toca el "back"
					return;
				}
				searrastra=true; //para arrastrar la barrita
			}
			
		}
		float tiempo=reloj.restart().asSeconds(); // calculo el tiempo
		if(semueve){
			//comienza el juego 
			//si choca contra las paredes 
			player.move(velocidad*tiempo);
			Vector2f posicion=player.getPosition();
			if(posicion.x<=0 or posicion.x+15>=600){
				velocidad.x=-velocidad.x;
			}
			if(posicion.y<=100){
				velocidad.y=-velocidad.y;
			}
			if(player.getGlobalBounds().intersects(bloque.getGlobalBounds())){
				//para que la pelota rebote con un angulo y no en forma de cuadrado
				//calculamos el cento de la barra 
				float centrobloquex=bloque.getPosition().x+bloque.getSize().x/2;
				float pelotax=player.getPosition().x+player.getRadius();
				
				float diferencia=(pelotax-centrobloquex)/bloque.getSize().x;
				if(diferencia>0.5f){
					diferencia=0.5f;
				}
				if(diferencia<-0.5f){
					diferencia=-0.5f;
				}
				
				const float magnitudconstante=600.f; //para que vaya siempre con la misma velocidad la pelota 
			
				float angulomaximo=1.f;  // el angulo para que no "resbale la pelota"
				float nuevoangulo=diferencia*angulomaximo;
				velocidad.x=magnitudconstante*sin(nuevoangulo);
				velocidad.y=-magnitudconstante*cos(nuevoangulo);
				
				resetrectangulo=false; //no volver a la posicion original
			}
			if(posicion.y>bloque.getPosition().y+bloque.getSize().y){ //si no golpea la barrita se reinicia
				resetrectangulo=true;
			}
		}
		//verificco las colisiones con los bloques a traves de la clase obstaculos
		o.verificarcolision(player,velocidad);
		
		if(searrastra){
			//para mover el bloque con el mouse si se esta arrastrando
			Vector2i mousepos=Mouse::getPosition(w);
			bloque.setPosition((float)mousepos.x-bloque.getSize().x/2,bloque.getPosition().y);
		}
		
		if(resetrectangulo){
			//si perdiste las 3 vidas
			vidas--;
			if(vidas<=0){
				if(nivelactual==1){
					nivelactual=1;
				} 
				bloque.setPosition(posoriginal);
				player.setPosition(290,750);
				vidas=3;
				semueve=false;
				resetrectangulo=false;
				velocidad=Vector2f(50.f,-600.f);
				o.cargarniveles(nivelactual);
			} else {
				bloque.setPosition(posoriginal);
				player.setPosition(290,750);
				semueve=false;
				resetrectangulo=false;
				velocidad=Vector2f(50.f,-600.f);
			}
		}
		
		if(o.todosbloquesdestruidos()){
			//si ya no queda ningun bloque entonces se sube de nivel
			nivelactual++;
			cantmonedas=cantmonedas+10;
			if(nivelactual>3){ //el nivel 3 es el limite
				//si ya no hay mas niveles mostramos la ventana final
				v.mostrar(w,nivelactual,vidas,reiniciar,salir);
				if(salir){
					w.close();
				} 
				if(reiniciar){
					nivelactual=1;
					bloque.setPosition(posoriginal);
					player.setPosition(290,750);
					vidas=3;
					semueve=true;
					resetrectangulo=false;
					velocidad=Vector2f(50.f,-600.f);
					o.cargarniveles(nivelactual);
				}
			} else {
				bloque.setPosition(posoriginal);
				player.setPosition(290,750);
				vidas=3;
				semueve=false;
				resetrectangulo=false;
				velocidad=Vector2f(50.f,-600.f);
				o.cargarniveles(nivelactual);
			}
		}
		dibujar(w,e);
	}
}
void juego2::dibujar(RenderWindow &w, Event &e){
	w.clear(Color::Black);
	
	o.dibujar(w);
	w.draw(s);
	w.draw(player);
	w.draw(bloque);
	w.draw(botonregreso);
	
	b.botgenerales(w,nivelactual,vidas,cantmonedas);
	
	b.bot(w, e);
	
	w.display();
}
int juego2::vermon(){
	return cantmonedas;
}
