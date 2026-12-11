#ifndef JUEGO3_H
#define JUEGO3_H
#include <vector>
#include "carta3.h"
#include "piladejuegos3.h"
using namespace std;
using namespace sf;
struct zonavacia{
	Vector2f pos;
	int indicepila;
};

class juego3 {
public:
	juego3();
	void eventos(RenderWindow &w, Event &e, vector<vector<carta3>>&pilas,vector<Vector2f> &zonasvacias,vector<carta3> &mazodescarte);
	void dibujar(RenderWindow &w,vector<Vector2f> &zonasvacias, vector<carta3> &mazodescarte);
	bool verificarreglas(carta3 *c1, carta3 *c2);
	void procesarseleccion(carta3 *cartaseleccionada, vector<vector<carta3>> &pilas, RenderWindow &w, vector<Vector2f> &zonasvacias,vector<carta3> &mazodescarte);
	bool verificarvictoria(vector<vector<carta3>> &pilas) const;
private:
	carta3 *cartaseleccionada1;
	carta3 *cartaseleccionada2;
	vector<vector<carta3>> pilas;
	carta3 cartadelmazo;
	Texture cartadadavuelta;
	vector<piladejuegos3> p;
};

#endif

