#ifndef TABLA_H
#define TABLA_H
#include "jugadores.h"
#include "tabla.h"
#include <SFML/Graphics.hpp>
#include <vector>
using namespace std;

class tabla {
public:
	tabla();
	void agregarjugador(const jugadores &j);
	void cargar();
	void guardar();
	void actualizarmonedas(const string& nombre, int nuevasmonedas);
	void actualizaryordenar();
	vector<jugadores> obtenermayorjugador() const;
private:
	string nomarch;
	vector<jugadores> j;
};

#endif

