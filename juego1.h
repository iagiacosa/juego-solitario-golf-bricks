#ifndef JUEGO1_H
#define JUEGO1_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <SFML/System.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include "ventanafinal1.h"
#include "boton1.h"
#include "obstaculos1.h"
#include "pantallainicial.h"
using namespace std;
using namespace sf;

class juego1{
public:
	juego1(int monedasiniciales); //recibimos la cantidad de monedas iniciales
	void movimiento();
	void dibujar(RenderWindow &w, Event &e);
	int vermon();
private:
	RenderWindow w;
	Vector2f velocidad;
	bool semueve;
	float k, masa, gravedad;
	float friccion;
	CircleShape player, hoyo;
	bool tiroenprogreso, decremento;
	obstaculos1 o;
	bool reiniciar, salir;
	int niveles, canttiros, cantmonedas;
	Font font, font2;
	Clock reloj;
	Texture t;
	Sprite s;
	boton1 b;
	ventanafinal1 v;
	RectangleShape botonregreso;
};

#endif



