#ifndef AUDIO_H
#define AUDIO_H
#include <vector>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

class audio {
public:
	audio();
	void procesarevento(RenderWindow &w, Event &e);
	void renderizar(RenderWindow &w);
	void mostrarmenucanciones();
private:
	Font font2;
	Text nomusica;
	vector<Text> botones;
	vector<string> canciones;
	vector<Text> textocanciones;
	RectangleShape bot;
	Text textoboton;
	bool mostrarmenu;
	Music musica;
};

#endif

