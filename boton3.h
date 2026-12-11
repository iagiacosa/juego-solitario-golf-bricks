#ifndef BOTON3_H
#define BOTON3_H
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include "carta3.h"
#include "mazo3.h"
#include "juego3.h"
#include <fstream>
#include "ventanafinaljuego3.h"
using namespace std;
using namespace sf;

class boton3{
public:
	boton3();
	boton3(int cantmonedas1);
	void cargartextodesdearchivo3();
	void bot3(RenderWindow &w, Event &e);
	void dibujar(RenderWindow &w);
	void time(RenderWindow &w, Event &e);
private:
	int cantmonedas;
	bool mostrarinfo3;
	string contenidoarchivo3, nomarch;
	Font font, font2;
	RectangleShape b, botonregreso;
	Text textregresar, monedas, botoninfo, textinfo;
	Clock cronometro;
	Text textotiempo;
	float segundos, minutos, hora;
};

#endif
