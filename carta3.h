#ifndef CARTA3_H
#define CARTA3_H
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

class carta3{
public:
	carta3();//constructor por defecto
	carta3(Texture &texturafrente, int val, char pal, bool vis);
	void posicion(float x, float y);
	void voltear(const  Texture &texturareverso);
	bool vercolor();
	
	bool operator==(const carta3 &c) const;
	
	Sprite s;
	bool visible;
	int valor;
	char palo;
private:
	Texture *texturafrente;
	Texture *texturareverso;
};

#endif



