#include "audio.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
using namespace std;
using namespace sf;

audio::audio() {
	font2.loadFromFile("pixar.ttf");
	
	mostrarmenu=false;
	
	//cargo el nombre de los audios
	canciones={
		"audio5.ogg","audio6.ogg","audio7.ogg","audio8.ogg",
		"audio9.ogg","audio10.ogg","audio11.ogg","audio12.ogg",
		"audio13.ogg","audio14.ogg","audio15.ogg"
	};
	
	//configuramos el boton
	bot.setSize(Vector2f(200,50));
	bot.setPosition(25,850);
	bot.setFillColor(Color(255,255,255,0));
	
	textoboton.setFont(font2);
	textoboton.setString("Musica");
	textoboton.setCharacterSize(25);
	textoboton.setFillColor(Color::White);
	textoboton.setPosition(25,850);

	nomusica.setFont(font2);
	nomusica.setString("MUSIC OFF");
	nomusica.setCharacterSize(20);
	nomusica.setFillColor(Color::White);
	nomusica.setPosition(50, 500);
	botones.push_back(nomusica);
}

void audio::procesarevento(RenderWindow &w, Event &e){
	Vector2i mousepos=Mouse::getPosition(w);
	if(e.type==Event::MouseButtonPressed and bot.getGlobalBounds().contains(mousepos.x,mousepos.y)){
		mostrarmenucanciones();
	}
}
void audio::renderizar(RenderWindow &w){
	w.draw(bot);
	w.draw(textoboton);
}
void audio::mostrarmenucanciones(){
	RenderWindow w(VideoMode(300,550),"Playlist");
	
	for (int i=0;i<canciones.size();i++) {
		Text text;
		text.setFont(font2);
		//les pongo otro nombre para lo visual
		if(canciones[i]=="audio5.ogg"){
			text.setString("SONG 1");
		} else if(canciones[i]=="audio6.ogg"){
			text.setString("SONG 2");
		} else if(canciones[i]=="audio7.ogg"){
			text.setString("SONG 3");
		} else if(canciones[i]=="audio8.ogg"){
			text.setString("SONG 4");
		} else if(canciones[i]=="audio9.ogg"){
			text.setString("SONG 5");
		} else if(canciones[i]=="audio10.ogg"){
			text.setString("SONG 6");
		} else if(canciones[i]=="audio11.ogg"){
			text.setString("SONG 7");
		} else if(canciones[i]=="audio12.ogg"){
			text.setString("SONG 8");
		} else if(canciones[i]=="audio13.ogg"){
			text.setString("SONG 9");
		} else if(canciones[i]=="audio14.ogg"){
			text.setString("SONG 10");
		} else if(canciones[i]=="audio55.ogg"){
			text.setString("SONG 11");
		}
		text.setCharacterSize(20);
		text.setFillColor(Color::White);
		text.setPosition(50, 50+i*40);
		botones.push_back(text);
	}
	
	while(w.isOpen()){
		Event e;
		while(w.pollEvent(e)){
			if(e.type==Event::Closed){
				w.close();
			} else if(e.type==Event::MouseButtonPressed){
				Vector2i mousepos=Mouse::getPosition(w);
				for(int i=0;i<botones.size();i++){
					if(botones[i].getGlobalBounds().contains(mousepos.x,mousepos.y)){
						if(i==0){
							musica.stop();
						} else{
							if(!musica.openFromFile(canciones[i])){
								cerr<<"error al cargar las canciones"<<canciones[i]<<endl;
							} else {
								musica.play();
								musica.setLoop(true);
							}
						}
						
						w.close();
					}
				}
			}
		}
		w.clear(Color::Black);
		for(const auto &b:botones){
			w.draw(b);
		}
		w.display();
	}
}
