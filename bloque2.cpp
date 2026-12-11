#include "bloque2.h"
#include <SFML/Graphics.hpp>
using namespace sf;

//polimorfismo 
bloque2::bloque2(const Vector2f &pos, const Color &color, int max_estado):estado(0),maxestado(max_estado){
	shape.setSize(Vector2f(50.f,20.f));
	shape.setFillColor(color);
	shape.setPosition(pos);
}

void bloque2::dibujar(RenderWindow &w){
	//para dibujar los bloques 
	w.draw(shape);
}

RectangleShape&bloque2::obtenerforma(){
	return shape;
}

bool bloque2::esdestruido() const{
	//bool para saber si el bloque tiene que "ser destruido"
	return estado>=maxestado;
}

void bloque2::cambiarcolor(){
	//para cambiar los colores dependiendo del numero del estado
	if(estado<maxestado){
		cambiarcolorespecifico();
		estado++;
	}
}
bloquerojo::bloquerojo(const Vector2f &pos): bloque2(pos,Color::Red,8){}
void bloquerojo::cambiarcolorespecifico(){ //si es rojo...
	static const Color colores[]={Color(255,165,0),Color::Yellow,Color::Green, Color::Blue, Color(238,130,238), Color(255,105,180), Color::White, Color(255,255,255,0)};
    shape.setFillColor(colores[estado]);
}

bloquenaranja::bloquenaranja(const Vector2f &pos): bloque2(pos,Color(255,165,0),7){}
void bloquenaranja::cambiarcolorespecifico(){
	static const Color colores[]={Color::Yellow,Color::Green, Color::Blue, Color(238,130,238), Color(255,105,180), Color::White, Color(255,255,255,0)};
    shape.setFillColor(colores[estado]);
}

bloqueamarillo::bloqueamarillo(const Vector2f &pos):bloque2(pos,Color::Yellow,6){}
void bloqueamarillo::cambiarcolorespecifico(){
	static const Color colores[]={(Color::Green, Color::Blue, Color(238,130,238), Color(255,105,180), Color::White, Color(255,255,255,0))};
    shape.setFillColor(colores[estado]);
}

bloqueverde::bloqueverde(const Vector2f &pos):bloque2(pos,Color::Green,5){}
void bloqueverde::cambiarcolorespecifico(){
	static const Color colores[]={Color::Blue, Color(238,130,238), Color(255,105,180), Color::White, Color(255,255,255,0)};
    shape.setFillColor(colores[estado]);
}

bloqueazul::bloqueazul(const Vector2f &pos):bloque2(pos,Color::Blue,4){}
void bloqueazul::cambiarcolorespecifico(){ 
	static const Color colores[]={Color(238,130,238), Color(255,105,180), Color::White, Color(255,255,255,0)};
    shape.setFillColor(colores[estado]);
}

bloquevioleta::bloquevioleta(const Vector2f &pos): bloque2(pos,Color(238,130,238),3){}
void bloquevioleta::cambiarcolorespecifico(){
	static const Color colores[]={Color(255,105,180), Color::White, Color(255,255,255,0)};
    shape.setFillColor(colores[estado]);
}
bloquerosado::bloquerosado(const Vector2f &pos): bloque2(pos,Color(255,105,180),2){}
void bloquerosado::cambiarcolorespecifico(){
	static const Color colores[]={(Color::White, Color(255,255,255,0))};
    shape.setFillColor(colores[estado]);
}
bloqueblanco::bloqueblanco(const Vector2f &pos):bloque2(pos,Color::White,1){}
void bloqueblanco::cambiarcolorespecifico(){
	shape.setFillColor(Color(255,255,255,0)); //cambia a transparente
}

