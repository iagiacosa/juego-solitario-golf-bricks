#ifndef PILADEJUEGOS3_H
#define PILADEJUEGOS3_H
#include <vector>
#include "carta3.h"
using namespace std;

class piladejuegos3{
public:
	piladejuegos3(Vector2f pos, char palo);
	bool verificar(carta3 &c,const vector<vector<carta3>> &pilas, vector<carta3> &mazodescarte);
	void agregarcarta(carta3 &c);
	void dibujar(RenderWindow &w);
private:
	char palo;
	vector<carta3> cartas;
	RectangleShape r;
};

#endif
