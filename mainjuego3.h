#ifndef MAINJUEGO3_H
#define MAINJUEGO3_H
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include "carta3.h"
#include "mazo3.h"
#include "juego3.h"
#include <fstream>
#include "ventanafinaljuego3.h"
#include "boton3.h"
using namespace std;
using namespace sf;
class mainjuego3{
public:
	mainjuego3(int monedasiniciales);
	void distribuircartas(mazo3 &maz,vector<vector<carta3>>&pilas, Texture &cartadadavuelta, RenderWindow &w);
	void inicializarzonasvacias(vector<Vector2f> &zonasvacias, vector<vector<carta3>> &pilas);
	void reiniciarmazo(mazo3 &maz, vector<carta3> &mazodescarte, const Texture &cartadadavuelta);
	void voltearcartainicial(carta3 &c, const Texture &cartadadavuelta);
	void dibujar(RenderWindow &w, Event &e);
	void inicializar();
	void play();
	int vermon();
private:
	int cantmonedas,c, monedasiniciales;
	vector<string> nomcartas;
	vector<Texture> texturas;
	Font font2;
	RectangleShape botonregreso; 
	Texture cartadadavuelta;
	bool reiniciar,salir;
	boton3 b;
	mazo3 maz;
	juego3 j; //creo un juego
	vector<vector<carta3>> pilas; //cada pila tiene su monton de cartas
	vector<Vector2f> zonasvacias; //para poner las k
	vector<carta3> mazodescarte; //para las cartas descartadas 
	carta3 cartadelmazo; //para las cartas del mazo
};

#endif

