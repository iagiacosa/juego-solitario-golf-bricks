#ifndef JUEGO2_H
#define JUEGO2_H
#include <SFML/Graphics.hpp>
#include <fstream>
#include <vector>
#include "obstaculos2.h"
#include "boton2.h"
using namespace std;
using namespace sf;

class juego2{
public:
	juego2(int monedasiniciales);
	void play();
	void dibujar(RenderWindow &w, Event &e);
	int vermon();
private:
	Vector2f posoriginal;
	int monedasiniciales;
	Texture t;
	Sprite s;
	obstaculos2  o;
	int nivelactual, vidas, cantmonedas;
	boton2 b;
	CircleShape player;
	RectangleShape bloque, botonregreso;
	bool semueve; //movimiento de la pelota
	bool searrastra; //movimiento del bloque 
	bool resetrectangulo;//para resetear el rectangulo si se cae la pelota
	Vector2f velocidad;
	Clock reloj;
	Font font2;
	bool reiniciar,salir;
	
};

#endif

