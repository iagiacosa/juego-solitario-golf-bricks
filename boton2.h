#ifndef BOTON2_H
#define BOTON2_H
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
using namespace sf;
using namespace std;

class boton2 {
public:
	boton2();
	void inicializar();
	void botgenerales(RenderWindow &w, int nivelactual, int vidas, int cantmonedas);
	void cargartextodesdearchivo();
	void bot(RenderWindow &w, Event &e);
private:
	bool mostrarinfo;
	string contenidoarchivo;
	Font font, font2;
	RectangleShape b;
	string nomarch;
	Text niv, tirosText, textregresar, textinfo, botoninfo, monedas;
	Event e;
};

#endif



