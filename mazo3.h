#ifndef MAZO3_H
#define MAZO3_H
#include <SFML/Graphics.hpp>
#include "carta3.h"
#include <vector>
using namespace std;
using namespace sf;

class mazo3{
public:
	carta3 tomarcarta();
	void barajar();
	void agregarcarta(const carta3 &c);
	vector<carta3> cartas;
};

#endif
