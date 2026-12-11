#ifndef JUGADORES_H
#define JUGADORES_H
#include <string>
#include <SFML/Graphics.hpp>
using namespace std;


class jugadores {
public:
	jugadores();
	jugadores(const string &nombre, int cantmonedas);
	~jugadores();
	
	string obtenernombre() const;
	int obtenermonedas() const;
	void establecermonedas(int cantmonedas);
	void establecernombre(const string &nombre);
private:
	string nombre;
	int cantmonedas;
};

#endif

