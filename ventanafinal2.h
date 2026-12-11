#ifndef VENTANAFINAL2_H
#define VENTANAFINAL2_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;
using namespace sf;
class ventanafinal2{
public:
	ventanafinal2(Font &font, int  cantmonedas);
	void mostrar(RenderWindow &w, int &nivelactual, int &vidas, bool &reiniciar, bool &salir);
	void dibujar(RenderWindow &w, Event &e);
	bool mostrarboton(bool &boton, Event &e, RectangleShape &botonrectangulo, Text &botontexto, RenderWindow &w);
private:
	Text textofin;
	Text monedas;
	Text botones[2];
	RectangleShape rectangulosbotones[2];
};

#endif
