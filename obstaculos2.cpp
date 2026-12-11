#include "obstaculos2.h"
#include "bloque2.h"
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

///cargo los obtaculos del brick breaker

obstaculos2::obstaculos2() {
}

void obstaculos2::cargarniveles(int nivel){ 
	//inicializamos los bloques con sus formas
	bloques.clear();
	vector<Vector2f> posinicial;
	//posinicial.clear();
	if(nivel==3){
		//forma de rectanculo
		posinicial={
			{100,200},{150,200},{200.f,200.f},{250.f,200.f},{300.f,200.f},{350.f,200.f},{400,200},{450,200},//rojo
			{100,250},{150,250},{200.f,250.f},{250.f,250.f},{300.f,250.f},{350.f,250.f},{400,250},{450,250},//naranja
			{100,300},{150,300},{200.f,300.f},{250.f,300.f},{300.f,300.f},{350.f,300.f},{400,300},{450,300},//amarillo
			{100,350},{150,350},{200.f,350.f},{250.f,350.f},{300.f,350.f},{350.f,350.f},{400,350},{450,350},//verde
			{100,400},{150,400},{200.f,400.f},{250.f,400.f},{300.f,400.f},{350.f,400.f},{400,400},{450,400},//azul
			{100,450},{150,450},{200.f,450.f},{250.f,450.f},{300.f,450.f},{350.f,450.f},{400,450},{450,450},//violeta
			{100,500},{150,500},{200.f,500.f},{250.f,500.f},{300.f,500.f},{350.f,500.f},{400,500},{450,500},//rosado
			{100,550},{150,550},{200.f,550.f},{250.f,550.f},{300.f,550.f},{350.f,550.f},{400,550},{450,550}//blanco
		};
		for(int i=0;i<posinicial.size();i++){
			if (i<8){
				bloques.push_back(new bloquerojo(posinicial[i]));
			} else if (i<16){
				bloques.push_back(new bloquenaranja(posinicial[i]));
			} else if(i<24){
				bloques.push_back(new bloqueamarillo(posinicial[i]));
			} else if(i<32){
				bloques.push_back(new bloqueverde(posinicial[i]));
			} else if(i<40){
				bloques.push_back(new bloqueazul(posinicial[i]));
			} else if(i<48){
				bloques.push_back(new bloquevioleta(posinicial[i]));
			} else if(i<56){
				bloques.push_back(new bloquerosado(posinicial[i]));
			} else {
				bloques.push_back(new bloqueblanco(posinicial[i]));
			}
		}
	} else if(nivel==2){
		//forma de corazon
		posinicial={
			{175,200},{375,200},//rojo
			{150,250},{200.f,250.f},{350.f,250.f},{400,250},//naranja
			{100,300},{150,300},{200.f,300.f},{250.f,300.f},{300.f,300.f},{350.f,300.f},{400,300},{450,300},//amarillo
			{100,350},{150,350},{200.f,350.f},{250.f,350.f},{300.f,350.f},{350.f,350.f},{400,350},{450,350},//verde
			{150,400},{200.f,400.f},{250.f,400.f},{300.f,400.f},{350.f,400.f},{400,400},//azul
			{200.f,450.f},{250.f,450.f},{300.f,450.f},{350.f,450.f},//violeta
			{250.f,500.f},{300.f,500.f},//rosado
			{275,550}//blanco
		};
		for(int i=0;i<posinicial.size();i++){
			if (i<2){
				bloques.push_back(new bloquerojo(posinicial[i]));
			} else if (i<6){
				bloques.push_back(new bloquenaranja(posinicial[i]));
			} else if(i<14){
				bloques.push_back(new bloqueamarillo(posinicial[i]));
			} else if(i<22){
				bloques.push_back(new bloqueverde(posinicial[i]));
			} else if(i<28){
				bloques.push_back(new bloqueazul(posinicial[i]));
			} else if(i<32){
				bloques.push_back(new bloquevioleta(posinicial[i]));
			} else if(i<34){
				bloques.push_back(new bloquerosado(posinicial[i]));
			} else {
				bloques.push_back(new bloqueblanco(posinicial[i]));
			}
		}
	} else if(nivel==1){
		posinicial={
			{275,150},
		{250.f,200.f},{300.f,200.f},
		{200.f,250.f},{250.f,250.f},{300.f,250.f},{350.f,250.f},
		{150,300},{200.f,300.f},{250.f,300.f},{300.f,300.f},{350.f,300.f},{400,300},
		{100,350},{150,350},{200.f,350.f},{250.f,350.f},{300.f,350.f},{350.f,350.f},{400,350},{450,350},
		{150,400},{200.f,400.f},{250.f,400.f},{300.f,400.f},{350.f,400.f},{400,400},
		{200.f,450.f},{250.f,450.f},{300.f,450.f},{350.f,450.f},
		{250.f,500.f},{300.f,500.f},
		{275,550}
		};
		for(int i=0;i<posinicial.size();i++){
			if (i<1){
				bloques.push_back(new bloquerojo(posinicial[i]));
			} else if (i<3){
				bloques.push_back(new bloquenaranja(posinicial[i]));
			} else if(i<7){
				bloques.push_back(new bloqueamarillo(posinicial[i]));
			} else if(i<13){
				bloques.push_back(new bloqueverde(posinicial[i]));
			} else if(i<21){
				bloques.push_back(new bloqueazul(posinicial[i]));
			} else if(i<27){
				bloques.push_back(new bloquevioleta(posinicial[i]));
			} else if(i<31){
				bloques.push_back(new bloquerosado(posinicial[i]));
			} else {
				bloques.push_back(new bloqueblanco(posinicial[i]));
			}
		}
	}
}
void obstaculos2::dibujar(RenderWindow &w){
	for(auto& b:bloques){
		b->dibujar(w);
	}
}
void obstaculos2::verificarcolision(CircleShape &player, Vector2f &velocidad){
	for(int i=0;i<bloques.size();i++){
		//si choca con el bloque tiene que rebotar y desaparecer
		if(player.getGlobalBounds().intersects(bloques[i]->obtenerforma().getGlobalBounds())){
			velocidad.y=-velocidad.y;
			if(dynamic_cast<bloqueblanco*>(bloques[i])){// convierto cada elem de bloques a un puntero de tipo bloqueblanco
				delete bloques[i]; //si es blanco se elimina
				bloques.erase(bloques.begin()+i);
				i--;
			}else {
				cambiarcolor(*bloques[i]); //si no es blanco cambio de color 
				if(bloques[i]->obtenerforma().getFillColor().a==0){
					//si es blanco lo borro del vector 
					delete bloques[i];
					bloques.erase(bloques.begin()+i);
					i--;
				}
			}
		} 
	}
}
bool obstaculos2::todosbloquesdestruidos(){
	//si no quedan ningun bloque entonces es true
	if(bloques.empty()){
		return true;
	}
	return false;
}
void obstaculos2::cambiarcolor(bloque2 &b){
	b.cambiarcolor(); //lo llamamos en verificarcolision para cambiar de color
}

obstaculos2::~obstaculos2 ( ) {
	for(auto *b : bloques) delete b; //eliminamos los bloques de la memoria 
}

