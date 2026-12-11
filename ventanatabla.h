#ifndef VENTANATABLA_H
#define VENTANATABLA_H
#include "tabla.h"
#include <SFML/Graphics.hpp>
#include <functional>
using namespace std;
using namespace sf;

class ventanatabla {
public:
	ventanatabla(tabla& t, int& cantmonedas);
	void procesareventos(function<void(const string&)> callback);
	void dibujar(RenderWindow &w);
	void actualizarmonedas(const string& nombre, int nuevasmonedas);
private:
	RenderWindow w;
	int& cantmonedas; //referencia a la cantidad de monedas
	tabla& t; //referencia a la tabla
	Font font2;
	Text nombrejugador, textoinicio;
};

#endif
