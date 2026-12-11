#ifndef VENTANAFINALJUEGO3_H
#define VENTANAFINALJUEGO3_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;
using namespace sf;
class ventanafinaljuego3 {
public:
	ventanafinaljuego3(Font &font, int  cantmonedas);
	void mostrar(RenderWindow &w, bool &reiniciar, bool &salir);
	bool mostrarboton(bool &boton, Event &e, RectangleShape &botonrectangulo, Text &botontexto, RenderWindow &w);
	void dibujar(RenderWindow &w, Event &e);
private:
	Text textofin;
	Text monedas;
	Text botones[2];
	RectangleShape rectangulosbotones[2];
};

#endif
