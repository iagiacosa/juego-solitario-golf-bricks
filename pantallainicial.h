#ifndef PANTALLAINICIAL_H
#define PANTALLAINICIAL_H
#include <SFML/Graphics.hpp>
#include "audio.h"
#include "ventanatabla.h"
#include "tabla.h"
using namespace sf;

class pantallainicial {
public:
	pantallainicial();
	void procesareventos();
	void j1();
	void j2();
	void j3();
	int vermonedas();
	void reiniciarcontadordemoneda();
	int cantmonedas; //se hace publica la variable para que se pueda acceder 
	
	void mostrarventanatabla();
	void actualizarmonedas(int nuevasmonedas);
	void cargarmonedas();
	void guardarmonedas();
	void reiniciarmonedas();
	void establecernombrejugador(const string& nombre);
	string obtenernombrejugador() const;
	void dibujar(RenderWindow &w, Event &e);
private:
	static int contadorinstancias;
	Texture t1,t2, t3, t4, t5;
	audio p;
	int cantmonedas2;
	Font font2;
	Sprite s1,s2, s3, s5;
	RectangleShape botonjuego1, botonjuego2, botonjuego3;
	Text monedas;
	Clock tiempo;
	float cambio;// para cambiar los frames cada cirtos segundos
	bool primeraejecucion; //para controlr la primera ejecucion y las monedas
	
	string nombrejugador;
	ventanatabla vent;
	tabla tab;
	bool tablamostrada=false;
};

#endif

