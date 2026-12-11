#include "piladejuegos3.h"
#include "carta3.h"

///para hacer juegos de AS, 1,2,3,4,5,6......

piladejuegos3::piladejuegos3(Vector2f pos, char palo):palo(palo) {
	r.setSize(Vector2f(90.f,140.f));
	r.setPosition(pos);
	r.setFillColor(Color(0,0,0,0));
	r.setOutlineColor(Color::Green);
	r.setOutlineThickness(1);
}

bool piladejuegos3::verificar(carta3 &c, const vector<vector<carta3>> &pilas, vector<carta3> &mazodescarte){
	if(c.palo!=palo){
		return false; //se verifica el palo
	}
	bool esultimacarta=false;
	if(find(mazodescarte.begin(),mazodescarte.end(),c)==mazodescarte.end()){
		//verificamos si la ultima carta de esta pila es la c (carta que nos pasaran)
		for(const auto &pila:pilas){
			if(!pila.empty() and &pila.back()==&c){
				esultimacarta=true; //si es la ultima carta se puede mover 
				break;
			}
		}
		if(!esultimacarta){
			return false;
			//si tiene una carta debajo entonces no se puede mover a la pila de juegos
		}
	}
	if(cartas.empty()){
		//la primera carta tienen que ser un As
		return c.valor==1;
	}
	carta3 &ultimacarta=cartas.back();
	return c.valor==ultimacarta.valor+1;
}
void piladejuegos3::agregarcarta(carta3 &c){ //para agregar una carta arriba de la otra 
	c.s.setPosition(r.getPosition().x,r.getPosition().y);
	cartas.push_back(c);
}
void piladejuegos3::dibujar(RenderWindow &w){
	w.draw(r);
	for(carta3 &car:cartas){
		w.draw(car.s);
	}
}
