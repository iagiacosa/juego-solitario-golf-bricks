#include "juego1.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include "ventanafinal1.h"
#include "boton1.h"
#include "obstaculos1.h"
using namespace std;
using namespace sf;

juego1::juego1(int monedasiniciales):
	w(VideoMode(600,900),"golf"),
	velocidad(0.f,0.f),
	semueve(false),
	k(0.5f),
	masa(0.04593f),
	gravedad(9.8f),
	friccion(k*masa*gravedad),
	b(font, font2),
	player(15,15),
	hoyo(22,22),
	tiroenprogreso(false),
	decremento(false),
	reiniciar(false),
	salir(false),
	v(font2,cantmonedas),
	niveles(1),
	canttiros(5),
    cantmonedas(monedasiniciales){
	
	font.loadFromFile("Silkscreen-Regular.ttf");
	font2.loadFromFile("pixar.ttf");
	
	botonregreso.setSize(Vector2f(130,40));
	botonregreso.setFillColor(Color(255,255,255,0));
	botonregreso.setPosition(300.f,7.f);
	
	b.inicializar();
	b.cargartextodesdearchivo();
	
	//creo la pelota 
	player.setFillColor(Color::White);
	player.setOrigin(10,10);
	player.setPosition(290,820);
	
	//creo el hoyo
	hoyo.setFillColor(Color::Black);
	hoyo.setPosition(50,50);
	
	t.loadFromFile("golffondo.png");
	s.setTexture(t);
	s.setPosition(0, 0);
	
	o.cargarobstaculos(niveles); //cargamos los niveles al inicio del juego 
}

void juego1::movimiento(){
	Vector2i mousestart;
	Vector2i mouseend;
	
	Event clearevent;
	while(w.pollEvent(clearevent)){
		//para que se descarten todos los eventos que quedaron pendientes, no detecte el click y se mueva la pelota
	}
	
	while(w.isOpen()) {
		//opcion para cuando terminas el juego 
		if(reiniciar){
			niveles=1;
			canttiros=5;
			velocidad=Vector2f(0.f,0.f);
			player.setPosition(290,820);
			player.setRadius(15.f);
			player.setOrigin(15.f,15.f);
			o.cargarobstaculos(niveles);
			reiniciar=false;
		}
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed){
				w.close();	
			} else if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
				Vector2i mousepos= Mouse::getPosition(w);
				if(botonregreso.getGlobalBounds().contains(mousepos.x,mousepos.y)){
					w.close();//cerrar la ventana si se toca el "back"
					return;
				}
				mousestart=Mouse::getPosition(w);
				semueve=true;
			} else if(e.type==Event::MouseButtonReleased and e.mouseButton.button==Mouse::Left){
				mouseend=Mouse::getPosition(w);
				semueve=false;
				Vector2f direccion(mousestart.x-mouseend.x,mousestart.y-mouseend.y);//calculo la distancia entre los puntos
				//va a ir en sentido contrario al mouse
				velocidad=direccion*0.02f; //esto hace que la velocidad vaya mas rapido 
				//cuando se suelta el mouse establecemos los siguiente boleanos para el contador de tiros
				tiroenprogreso=true;
				decremento=true;
			}
			//llamo al boton de la informacion
			b.botinfo(w,e);
		}
		
		bool reiniciarnivel=false;
		float tiempo=reloj.restart().asSeconds();
		
		//puse la condicion de velocidad para que no me descuente los clicks cuando toco la patalla
		if(tiroenprogreso and velocidad!=Vector2f(0.f,0.f)){
			Vector2f posicion= player.getPosition();
			//calculamos la posicion ya que si toca los bordes tiene que rebotar
			//se rebota cambiando de signo la velocidad
			if(posicion.x-20<0 or posicion.x+20>600){
				velocidad.x=-velocidad.x;
			}
			if(posicion.y-20<0 or posicion.y+20>850){
				velocidad.y=-velocidad.y;
			}
			
			Vector2f aceleracion= -friccion/masa*(velocidad/sqrt(velocidad.x*velocidad.x+velocidad.y*velocidad.y));
			if(isnan(aceleracion.x)||isnan(aceleracion.y)){
				aceleracion= Vector2f(0.f,0.f);
			}
			velocidad+=aceleracion*tiempo;
			
			//si la velocidad es muy chica entonces que sea 0 y se quede "quieta" la pelota
			if(abs(velocidad.x)<0.01f){
				velocidad.x=0.f;
			}
			if(abs(velocidad.y)<0.01f){
				velocidad.y=0.f;
			};
			
			player.move(velocidad*tiempo*100.f);
			
			//cargo los obstaculos y niveles
			o.cargarobstaculos(niveles);
			
			if(o.colision(player, velocidad, reiniciarnivel)){ 
				//si hubo una colision con el agua se reinicia el nivel 
				if(reiniciarnivel){
					if(niveles==1){
						niveles=1;
					}
					canttiros=5;
					player.setPosition(290,820);
					player.setRadius(15.f);
					velocidad= Vector2f(0.f,0.f);
					o.cargarobstaculos(niveles); //para recargar los obstaculos
				}
			}
			
			//para cuando entra la pelota al hoyo
			Vector2f poshoyo= hoyo.getPosition();
			Vector2f posplayer=player.getPosition();
			float distancia=sqrt(pow(poshoyo.x-posplayer.x,2)+pow(poshoyo.y-posplayer.y,2)); //calculamos la distancia del hoyo con el jugador 
			
			if(distancia<=hoyo.getRadius()*2 and velocidad.x<10.0f and velocidad.y<10.0f){
				//si esta sobre el hoyo y si tiene una velocidad muy chica reducimos su tamanio imitando que entra al hoyo
				float nuevoradio=player.getRadius()-100.f*tiempo;
				if(nuevoradio>0.f){
					//disminuimos su radio
					player.setRadius(nuevoradio);
					//mantenemos el origen
					player.setOrigin(nuevoradio, nuevoradio);
				} else {
					//si el radio es 0 hacemos que desaparezca
					player.setRadius(0.f);
					player.setOrigin(0.f,0.f);
				}
				niveles++;
				cantmonedas=cantmonedas+10;
				if(niveles==4){
					//si se terminaron los niveles llamamos a ventana final
					v.mostrar(w,niveles,canttiros,reiniciar,salir);
					if(salir){
						w.close();
					}
				} else {
					canttiros=5;
					player.setPosition(290,820);
					player.setRadius(15.f);
					velocidad= Vector2f(0.f,0.f);
					o.cargarobstaculos(niveles); //recargar los obstaculos cuando se cambia de nivel 
				}
			}
			//establecemos el contador de los tiros 
			if(velocidad.x==0.f and velocidad.y==0 and tiroenprogreso){
				if(decremento){ //solo disminuye el tiro si el decremento quedo pendiente
					canttiros--; 
					decremento=false;
				}
				tiroenprogreso=false; //termino el tiro
			}
			
			if(canttiros==0){
				//si los tiros se acabaron reiniciamos el juego
				canttiros=5;
				player.setPosition(290,820);
				player.setRadius(15.f);
				velocidad=Vector2f(0.f,0.f);
				if(niveles==1){
					niveles=1;
				}
			} 
			if (player.getRadius()==0.f){
				//si entro al hoyo se pasa al siguiente nivel 
				niveles++;
				canttiros=5;
				player.setPosition(290,820);
				player.setRadius(15.f);
				velocidad=Vector2f(0.f,0.f);
				o.cargarobstaculos(niveles);
			}
		}
		dibujar(w,e);
	}
}

void juego1::dibujar(RenderWindow &w, Event &e){
	w.clear(Color(255,255,255,255));
	w.draw(s);
	w.draw(hoyo);
	o.dibujar(w);
	w.draw(player);
	w.draw(botonregreso);
	//llamo a los botones generales(monedas, tiros restantes y monedas)
	b.botgenerales(w,canttiros,niveles,cantmonedas);
	b.botinfo(w,e);
	
	w.display();
}

int juego1::vermon(){
	return cantmonedas;
}
