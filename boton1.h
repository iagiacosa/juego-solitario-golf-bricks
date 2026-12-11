#ifndef BOTON1_H
#define BOTON1_H
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics/CircleShape.hpp>
using namespace std;
using namespace sf;

class boton1 {
public:
	boton1(Font &font1, Font &font22);
	void cargartextodesdearchivo();
	void botgenerales(RenderWindow &w, int canttiros, int niveles, int cantmonedas);
	void inicializar();
	void botinfo(RenderWindow &w, Event &e);
private:
	string contenidoarchivo;
	RectangleShape botonregreso;
	Text textregresar;
	bool mostrarinfo;
	string nomarch;
	Text textinfo;
	RectangleShape b;
	Text botoninfo;
	Font &font;
	Font &font2;
};

#endif
