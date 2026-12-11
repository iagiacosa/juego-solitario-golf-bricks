#ifndef OBSTACULOS1_H
#define OBSTACULOS1_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics/CircleShape.hpp>
using namespace std;
using namespace sf;

class obstaculos1{
public:
	obstaculos1(); //nombre del archivo y posicicion donde va a estar ubicado el obstaculo
	void cargarobstaculos(int nivel);
	void dibujar(RenderWindow &w);
	bool colision(CircleShape &player, Vector2f &velocidad, bool &reinicialnivel);
private:
	vector<Sprite> bloques;
	vector<Sprite> arena;
	vector<Sprite> agua;
	Texture tbloques;
	Texture tagua1;
	Texture tagua2;
	Texture tagua3;
	Texture tarena;
	
};

#endif
