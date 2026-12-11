#ifndef VENTANAFINAL1_H
#define VENTANAFINAL1_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <SFML/System.hpp>
#include <SFML/Graphics/CircleShape.hpp>
using namespace std;
using namespace sf;
class ventanafinal1 {
public:
	ventanafinal1(Font &font, int  cantmonedas);
	void mostrar(RenderWindow &w, int &niveles, int &canttiross, bool &reiniciar, bool &salir);
	void dibujar(RenderWindow &w, Event &e);
	bool mostrarboton(bool &boton, Event &e, RectangleShape &botonrectangulo, Text &botontexto, RenderWindow &w);
private:
	Text textofin;
	Text monedas;
	Text botones[2];
	RectangleShape rectangulosbotones[2];
};

#endif


