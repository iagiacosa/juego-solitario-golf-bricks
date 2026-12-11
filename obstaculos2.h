#ifndef OBSTACULOS2_H
#define OBSTACULOS2_H
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include "bloque2.h"
class bloque2;
using namespace std;
using namespace sf;

class obstaculos2 {
public:
	obstaculos2();
	~obstaculos2();
	void cargarniveles(int nivel);
	void dibujar(RenderWindow &w);
	void verificarcolision(CircleShape &player, Vector2f &velocidad);
	bool todosbloquesdestruidos();
	void cambiarcolor(bloque2 &b);
private:
	vector<bloque2*> bloques;
};

#endif 

