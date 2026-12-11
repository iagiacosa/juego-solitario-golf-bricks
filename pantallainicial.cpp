#include <SFML/Graphics.hpp>
#include "juego1.h"
#include "audio.h"
#include "pantallainicial.h"
#include "juego2.h"
#include "ventanatabla.h"
#include "tabla.h"
#include "mainjuego3.h"
using namespace std;
using namespace sf;
void pantallainicial::guardarmonedas(){
	ofstream archivo("monedas.dat",ios::binary);
	if(archivo){
		archivo.write(reinterpret_cast<const char*>(&cantmonedas),sizeof(cantmonedas));
		archivo.close();
	}else{
		cerr<<"error al guardar monedas en el archivo"<<endl;
	}
}
void pantallainicial::cargarmonedas(){
	ifstream archivo("monedas.dat", ios::binary);
	if(archivo){
		archivo.read(reinterpret_cast<char*>(&cantmonedas),sizeof(cantmonedas));
		archivo.close();
	} else {
		cantmonedas=0;
	}
}
void pantallainicial::reiniciarmonedas(){
	cantmonedas=0;
	guardarmonedas();
}
int pantallainicial::contadorinstancias=0;
pantallainicial::pantallainicial():
    cantmonedas(0),
    tab(),
    vent(tab,cantmonedas),
    tablamostrada(false){
	
	cargarmonedas();
	
	font2.loadFromFile("pixar.ttf");
	//se crea los botones de los juegos y los textos
	
	t1.loadFromFile("appgolf.png"); //imagenes ilustrativas
	s1.setTexture(t1);
	s1.setPosition(50, 200);
	
	t2.loadFromFile("appbrick.png");
	s2.setTexture(t2);
	s2.setPosition(50, 50);
	
	t5.loadFromFile("appsolitario.jpg");
	s5.setTexture(t5);
	s5.setPosition(50, 350);
	
	botonjuego1.setSize(Vector2f(100,100));
	botonjuego1.setPosition(50,200);
	botonjuego1.setFillColor(Color::Blue);
	
	botonjuego2.setSize(Vector2f(100,100));
	botonjuego2.setPosition(50,50);
	botonjuego2.setFillColor(Color::Green);
	
	botonjuego3.setSize(Vector2f(100,100));
	botonjuego3.setPosition(50,350);
	botonjuego3.setFillColor(Color::Blue);
	
	monedas.setFont(font2);
	monedas.setCharacterSize(24);
	monedas.setFillColor(Color::White);
	monedas.setPosition(340.f,10.f);
	monedas.setString("Monedas: " + to_string(cantmonedas));
	
	if (!t3.loadFromFile("SOL1.png")){
		cerr<<"error 1"<<endl;
	} 
	if(!t4.loadFromFile("SOL2.png")){
		cerr<<"error 2"<<endl;
	} 
	s3.setTexture(t3);
	s3.setPosition(210,500);
	s3.setScale(0.2,0.2);
	
	cambio=0.5f;//cada estos segundos se cambia la imagen
	
	if(nombrejugador.empty() and !tablamostrada){
		tablamostrada=true;
		mostrarventanatabla();
	}
}
void pantallainicial::procesareventos(){
	RenderWindow wmenu(VideoMode(600,900),"Menu de inicio");
	while(wmenu.isOpen()) {
		Event e;
		while(wmenu.pollEvent(e)) {
			if(e.type == Event::Closed){
				vent.actualizarmonedas(nombrejugador,cantmonedas);
				wmenu.close();	
			} else if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
				p.procesarevento(wmenu,e);
				Vector2i mousepos= Mouse::getPosition(wmenu);
				if(botonjuego1.getGlobalBounds().contains(mousepos.x,mousepos.y)){
					j1(); //llamamos a la funcion juego1
					monedas.setString("MONEDAS: "+to_string(cantmonedas));
				} else if(botonjuego2.getGlobalBounds().contains(mousepos.x,mousepos.y)){
					j2(); //llamamos a la funcion juego2
					monedas.setString("MONEDAS: "+to_string(cantmonedas));
				} else if(botonjuego3.getGlobalBounds().contains(mousepos.x,mousepos.y)){
					j3(); //llamamos a la funcion juego3
					monedas.setString("MONEDAS: "+to_string(cantmonedas));
				} 
			}
		}
		//para las imagenes del sol que van cambiando
		if(tiempo.getElapsedTime().asSeconds()>cambio){
			if(s3.getTexture()==&t4){
				s3.setTexture(t3); //cambio a la segunda imagen
			} else {
				s3.setTexture(t4); //cambio a la primera imagen
			}
			tiempo.restart();
		}
		vent.actualizarmonedas(nombrejugador,cantmonedas);
		dibujar(wmenu,e);
	}
}
void pantallainicial::j1(){ 
	//main del juego 1
	juego1 j(cantmonedas);
	j.movimiento();
	cantmonedas=j.vermon();
	vent.actualizarmonedas(nombrejugador, cantmonedas);
}
void pantallainicial::j2(){
	//main del juego 2
	juego2 j(cantmonedas);
	j.play();
	cantmonedas=j.vermon();
	vent.actualizarmonedas(nombrejugador, cantmonedas);
}
void pantallainicial::j3(){
	//main del juego 3
	mainjuego3 j(cantmonedas);
	j.play();
	cantmonedas=j.vermon();
	vent.actualizarmonedas(nombrejugador, cantmonedas);
}
void pantallainicial::mostrarventanatabla(){
	//para mostrar la tabla de recaudacion de monedas
	vent.procesareventos([this](const string& nombre){
		this->establecernombrejugador(nombre); //guardamos el nombre del jugador 
	});
}
void pantallainicial::actualizarmonedas(int nuevasmonedas){
	//actualizamos las monedas en el archivo 
	cantmonedas=nuevasmonedas;
	guardarmonedas();
	tab.actualizaryordenar();
}
void pantallainicial::establecernombrejugador(const string& nombre){
	nombrejugador=nombre;
}
string pantallainicial::obtenernombrejugador() const{
	return nombrejugador;
}
void pantallainicial::dibujar(RenderWindow &wmenu, Event &e){
	//dibujamos los eventos
	wmenu.clear(Color::Black);
	wmenu.draw(botonjuego1);
	wmenu.draw(botonjuego2);
	wmenu.draw(botonjuego3);
	wmenu.draw(s1);
	wmenu.draw(s2);
	wmenu.draw(s3);
	wmenu.draw(s5);
	wmenu.draw(monedas);
	p.renderizar(wmenu);
	wmenu.display();
}
