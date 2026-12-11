#include "juego3.h"
#include <iostream>
#include <vector>
#include "piladejuegos3.h"
using namespace std;
using namespace sf;


juego3::juego3(){
	//inicializo las cartas 
	cartaseleccionada1=nullptr;
	cartaseleccionada2=nullptr;
	//inicializo la carta del mazo
	Texture vacia;
	cartadelmazo= carta3(vacia,0,' ',false); //carta vacia temporalmente
	
	//inicializo las cartas para los juegos
	p.reserve(4);
	p.emplace_back(Vector2f(100.f,800.f),'c');
	p.emplace_back(Vector2f(400.f,800.f),'d');
	p.emplace_back(Vector2f(700.f,800.f),'t');
	p.emplace_back(Vector2f(1000.f,800.f),'p');
	
}
bool juego3::verificarvictoria(vector<vector<carta3>> &pilas) const{
	for(const auto &pila:pilas){
		if(!pila.empty()){
			return false;
		}
	}
	return true; //si todas las pilas estan vacias se gano 
}
void juego3::eventos(RenderWindow &w, Event &e, vector<vector<carta3>> &pilas, vector<Vector2f> &zonasvacias, vector<carta3> &mazodescarte){ 
	if(e.type==Event::MouseButtonPressed and e.mouseButton.button==Mouse::Left){
		Vector2i mousepos= Mouse::getPosition(w);
		Vector2f mouseposw=w.mapPixelToCoords(mousepos);
		
		cout<<"coordenadas del click del raton "<<mouseposw.x<<" , "<<mouseposw.y<<endl;
		cout<<"numero de zonas vacias: "<<zonasvacias.size()<<endl;
		
		bool click=false;// variable para detectar el click y que no explote el programa 
		
		//para poder hacer juegos con el mazo descarte 
		if(!mazodescarte.empty()){
			carta3 &cartasuperior=mazodescarte.back(); 
			//para que solo pueda identificar las coordenadas (clicks) de la carta superior 
			if(cartasuperior.s.getGlobalBounds().contains(mouseposw.x,mouseposw.y)){
				cartaseleccionada1=&cartasuperior;
				cartaseleccionada2=nullptr;
				click=true;
			}
		}
		
		///si la carta es una k se puede mover a la "zona vacia" DESDE UNA PILA
		if(!click and cartaseleccionada1 and cartaseleccionada1->valor==13){
			//si la carta es una k se puede mover a la zona vacia desde el mazo descarte 
			if(find(mazodescarte.begin(),mazodescarte.end(),*cartaseleccionada1)!=mazodescarte.end()){ //si no esa vacio
				for(int i=0;i<zonasvacias.size();i++){
					FloatRect zona(zonasvacias[i],Vector2f(100.f,150.f));
					if(zona.contains(mouseposw.x,mouseposw.y)){ //si se identifica el click en una zona vacia 
						cartaseleccionada1->s.setPosition(zonasvacias[i].x,zonasvacias[i].y); //se mueve la carta a esa zona vacia
						int piladestino=-1;
						for(int j=0;j<pilas.size();j++){
							if(pilas[j].empty()){
								piladestino=j;
								break;
							}
						}
						if(piladestino!=-1){
							pilas[piladestino].push_back(*cartaseleccionada1); //se agrega la carta a la pila correspondiente
							mazodescarte.pop_back(); //se quita la carta del mazo descarte
						}
						cartaseleccionada1=nullptr; //restablecemos las selecciones de cartas
						cartaseleccionada2=nullptr;
						click=true;
						break;
					}
				}
			} else {
				///para mover una k a una zona vacia si tiene cartas abajo de ella 
				for (int i=0;i<zonasvacias.size();i++){
					FloatRect zona(zonasvacias[i],Vector2f(100.f,150.f)); //se crea un rectangulo del tamanio de una carta 
					cout<<"Zona vacia"<<i<<": "<<zonasvacias[i].x<<" "<<zonasvacias[i].y<<endl;
					if(zona.contains(mouseposw.x,mouseposw.y)){ //se verifica si ese  cuadrado tiene al mouse
						if(cartaseleccionada1!=nullptr){ 
							cout<<"carta seleccionada: "<<cartaseleccionada1->valor<<endl;
							if(cartaseleccionada1->valor==13){
								vector<carta3> secuencia; //para guardar las cartas que estan debajo de la k 
								bool encontrado= false;
								int indice=-1;
								//entramos a este bucle para que cuando se mueva la k se mueva todo lo que esta debajo
								for(int j=0;j<pilas.size();j++){ ///ACA MODIFIQUE
									vector<carta3> &pilaactual=pilas[j];
									for(int k=0;k<pilaactual.size();k++){
										if(&pilaactual[k]==cartaseleccionada1){ //buscamos la k en las cartas de las pilas
											encontrado=true;
											indice=j;
											secuencia.assign(pilaactual.begin()+k,pilaactual.end()); //desde la carta hasta el final lo ponemos en un vector provisorio
											pilaactual.erase(pilaactual.begin()+k,pilaactual.end()); //en la pila de origen se elimina
											if(!pilaactual.empty()){ //se da vuelta la carta que le sigue a la k si no esta vacia
												carta3 &cartadetras=pilaactual.back();
												cartadetras.visible=true;
												cartadetras.voltear(cartadadavuelta);
												cout<<"carta detras volteada "<<endl;
											} else {
												cout<<"no hay carta debajo para voltear"<<endl;
											}
											break;
										}
									}
									if(encontrado){ 
										break;
									}
								}
								int piladestino=-1;
								for(int j=0;j<pilas.size();j++){
									if(pilas[j].empty()){
										piladestino=j; //buscamos el indice de la pila destino
										break;
									}
								}
								if(piladestino!=-1){ //si se hallo ese indice entonces...
									for(int j=0;j<secuencia.size();j++){
										secuencia[j].s.setPosition(zonasvacias[i].x,zonasvacias[i].y+50*j);
										pilas[piladestino].push_back(secuencia[j]);
									}
								}
								cartaseleccionada1 = nullptr;  // Limpiar la selección
								cartaseleccionada2 = nullptr;
								click=true;
								break;
							} else {
								cout<<"La carta seleccionada no es una K"<<endl;
							}
						} else {
							cout<<"no hay cartas seleccionada para mover "<<endl;
						}
					}
				}
			}
		}
		
		if(!click){
			///si la carta no es  una k se seleccionan dos cartas 
			for(int i=0;i<pilas.size();i++){
				vector<carta3> &pila=pilas[i];
				for(int j=pila.size()-1;j>=0;j--){
					carta3 &c=pila[j];
					if (!c.visible){ //para seleccionar la que esta dada vuelta 
						if(c.s.getGlobalBounds().contains(mouseposw.x,mouseposw.y)){
							if (cartaseleccionada1==nullptr) { //si no hay otra carta ya seleccionada -> c1
								cartaseleccionada1=&c;
							} else if (cartaseleccionada2==nullptr &&  &c!=cartaseleccionada1){ //si no  hay otra carta ya seleccionada y no es c1 -> c2
								cartaseleccionada2=&c;
							} else {
								cout<<"carta ya seleccionada o invalida "<<endl;
								cartaseleccionada2=nullptr;
							}
							cout<<"click en "<<mouseposw.x<<", "<<mouseposw.y<<endl;
							procesarseleccion(&c,pilas,w,zonasvacias,mazodescarte);
							click=true;
							break;
						}
					}
				}
				if(click) break;
			}
		}
		if(!click and cartaseleccionada1!=nullptr){
			///verificar si se hizo click en  la pila de juegos (lo de abajo)
			for(int i=0;i<p.size();i++){
				if(p[i].verificar(*cartaseleccionada1,pilas,mazodescarte)){ 
					//si cumple con las reglas se agrega
					p[i].agregarcarta(*cartaseleccionada1);
					if(find(mazodescarte.begin(),mazodescarte.end(),*cartaseleccionada1)!=mazodescarte.end()){ //si esta en el mazo descarte se elimina
						mazodescarte.pop_back(); //la buscamos y la eliminamos
					} else {
						for(vector<carta3> &pila:pilas){ //si esta en las pilas se elimina 
							auto it= find(pila.begin(),pila.end(),*cartaseleccionada1);
							if(it!=pila.end()){
								pila.erase(it);
								//si se encontro la carta se da vuelta la carta de abajo (si tiene)
								if(!pila.empty()){
									carta3 &cartadebajo=pila.back();
									cartadebajo.visible=true;
									cartadebajo.voltear(cartadadavuelta);
								}
								break;
							}
						}
					}
					cartaseleccionada1=nullptr;
					click=true;
					break;
				}
			}
		}
		if(!click){
			cartaseleccionada1=nullptr;
			cartaseleccionada2=nullptr;
		}
	}
}
void juego3::dibujar(RenderWindow &w,vector<Vector2f> &zonasvacias, vector<carta3> &mazodescarte){
	//dibuja las  cartas vacias para poder mover la k
	//establezco un cuadrado trasparente como simulacion de un espacio vacio 
	for(int i=0;i<zonasvacias.size();i++){
		RectangleShape r(Vector2f(100.f,150.f));
		r.setPosition(zonasvacias[i]);
		r.setFillColor(Color(0,0,0,0));
		w.draw(r);
	}
	//dibuja todas las pilas
	for(int i=0;i<pilas.size();i++){
		vector<carta3> &pila=pilas[i];
		for(int j=0;j<pila.size();j++){
			carta3 &c=pila[j];
			w.draw(c.s);
		}
	}
	for (carta3 &c : mazodescarte) {
		w.draw(c.s); // Dibuja las cartas del mazo descartado
	}
	for(piladejuegos3 &pil:p){
		pil.dibujar(w);
	}
}

bool juego3::verificarreglas(carta3 *c1, carta3 *c2){
	//para verificar las reglas del juego y si los movimientos son validos
	cout<<"verificando......."<<endl;
	if(c1->valor==13 and c2==nullptr){
		cout<<"carta 1 es k y carta 2 es vacia "<<endl;
		return true;
	}
	cout<<"carta 1:"<<c1->valor<<", "<<c1->vercolor()<<endl;
	cout<<"carta 2: "<<c2->valor<<" ,"<<c2->vercolor()<<endl;
	if((c1->valor == c2->valor-1) and (c1->vercolor()!=c2->vercolor())){
		return true;
	}
	return false;
	
}
void juego3::procesarseleccion(carta3 *cartaseleccionada, vector<vector<carta3>> &pilas, RenderWindow &w, vector<Vector2f> &zonasvacias, vector<carta3> &mazodescarte){
	if (cartaseleccionada1==nullptr){
		//si no hay ninguna carta seleccionada se le asigna la carta 1 
		cartaseleccionada1=cartaseleccionada;
	} else if(cartaseleccionada2==nullptr){
		//si ya hay una carta seleccionaada se le asigna la carta 2
		cartaseleccionada2=cartaseleccionada;
	} 
	if (cartaseleccionada1 == cartaseleccionada2) {
		cout << "No puedes seleccionar la misma carta dos veces." << endl;
		cartaseleccionada2 = nullptr; // Restablece para permitir una nueva selección válida.
		return;
	}
	/// si la carta seleccionada 1 esta en el mazo descarte 
	if(cartaseleccionada1){
		if(find(mazodescarte.begin(),mazodescarte.end(),*cartaseleccionada1)!=mazodescarte.end()){
			cout<<"Procesando carta del mazo descarte: "<<cartaseleccionada1->valor<<" "<<cartaseleccionada1->palo<<endl;
			if(cartaseleccionada2){
				if(verificarreglas(cartaseleccionada1,cartaseleccionada2)){
					for(vector<carta3> &pila:pilas){
						if(!pila.empty() and &pila.back()==cartaseleccionada2){
							cartaseleccionada1->s.setPosition(
							cartaseleccionada2->s.getPosition().x,
							cartaseleccionada2->s.getPosition().y + 50.f
							);
							pila.push_back(*cartaseleccionada1);
							mazodescarte.pop_back();
							cartaseleccionada1=nullptr;
							cartaseleccionada2=nullptr;
							return;
						}
					}
					
				} else {
					cout<<"movimiento invalido desde el mazo descarte "<<endl;
				}
			} else {
				//para mover la carta del mazo de descarte automaticamente
				cartaseleccionada1=nullptr;
				cartaseleccionada2=nullptr;
			}
		}
	}
	
	vector<carta3> *pilaorigen=nullptr;
	vector<carta3> *piladestino=nullptr;
	int indicecarta1=-1;
	bool kyaenlazonavacia=false;
	
	
	/// si la carta seleccionada es una K
	if(verificarreglas(cartaseleccionada1,cartaseleccionada2)){ 
		if(cartaseleccionada1!=nullptr and cartaseleccionada1->valor==13){
			for(int i=0;i<pilas.size();i++){
				vector<carta3> &pila=pilas[i];
				if(pila.empty()){
					for(int j=0;j<zonasvacias.size();j++){
						if(cartaseleccionada1->s.getPosition().x==zonasvacias[j].x and
						   cartaseleccionada1->s.getPosition().y==zonasvacias[j].y){
							kyaenlazonavacia=true;
							break;
						}
					}
					if(kyaenlazonavacia){
						cartaseleccionada1=nullptr;
						cartaseleccionada2=nullptr;
						break;
					}
					cout<<"Moviendo la carta k a una pila vacia"<<endl;
					vector<carta3> secuencia;
					bool encontrado=false;
					//para mover todo lo que este debajo de la k
					for(int j=0;j<pilas.size();j++){
						vector<carta3> &pilaactual=pilas[j]; //PUSE PILA ACTUAL EN VEZ DE PILA 
						for(int k=0;k<pilaactual.size();k++){ 
							if(&pilaactual[k]==cartaseleccionada1){
								encontrado=true;
								secuencia.assign(pilaactual.begin()+k,pilaactual.end());
								pilaactual.erase(pilaactual.begin()+k,pilaactual.end());
								if(!pilaactual.empty()){
									carta3 &cartadetras=pilaactual.back();
									cartadetras.visible=true;
									cartadetras.voltear(cartadadavuelta);
									cout<<"carta detras volteada "<<endl;
								} else {
									cout<<"no hay carta debajo para voltear"<<endl;
								}
								break;
							}
						}
						if(encontrado){
							break;
						}
					}
					if(!secuencia.empty() and i<zonasvacias.size()){
						for(int j=0;j<secuencia.size();j++){
							secuencia[j].s.setPosition(zonasvacias[i].x,zonasvacias[i].y+50*j);
							piladestino->push_back(secuencia[j]);
						}
					} 
					cartaseleccionada1=nullptr;
					cartaseleccionada2=nullptr;
					break;
				}
			}
		} else{
			//verificamos si se cumplen las reglas y procedemos a moverla
			cout<<"MOVIMIENTO VAALIDO"<<endl;
			//ahora recorro cada pila en busqueda de la carta 1 
			for(int i=0;i<pilas.size();i++){
				vector<carta3> &pila=pilas[i];
				for(int j=0;j<pila.size();j++){
					if(pila[j].valor==cartaseleccionada1->valor and pila[j].palo==cartaseleccionada1->palo){
						//una vez que la encuentro guardo las cartas de la pila de origen y el numero dde pila
						pilaorigen=&pila;
						indicecarta1=j;
						break;
					}
				}
				if(pilaorigen!=nullptr){
					break;
					//una vez que lo encuentra sale del bucle
				}
			}
			//hacemos lo mismo para la carta dos 
			for(int i=0;i<pilas.size();i++){
				vector<carta3> &pila=pilas[i];
				for(int j=0;j<pila.size();j++){
					if(pila[j].valor==cartaseleccionada2->valor and pila[j].palo==cartaseleccionada2->palo){
						//una vez que la encuentro guardo las cartas de la pila de destino
						piladestino=&pila;
						break;
					}
				}
				if(piladestino!=nullptr){
					break;
					//una vez que lo encuentra sale del bucle
				}
			}
			if(pilaorigen and piladestino){
				//si no son nullptr movemos las cartas
				vector<carta3> cartasparamover(pilaorigen->begin()+indicecarta1,pilaorigen->end());
				//inserto la carta en la segunda seleccionada
				piladestino->insert(piladestino->end(),cartasparamover.begin(),cartasparamover.end());
				//elimino la primer carta seleccionada
				pilaorigen->erase(pilaorigen->begin()+indicecarta1,pilaorigen->end());
				float nuevax=cartaseleccionada2->s.getPosition().x;
				float nuevay=cartaseleccionada2->s.getPosition().y+50;
				for (int i=0; i<cartasparamover.size(); i++) {
					carta3 &c = (*piladestino)[piladestino->size() - cartasparamover.size() + i];
					c.s.setPosition(nuevax, nuevay + 50.f * i);
				}
				
				if(!pilaorigen->empty()){
					carta3 &cartadetras=pilaorigen->back();
					cartadetras.visible=true; 
					cartadetras.voltear(cartadadavuelta);
					cout<<"Carta detras volteada "<<endl;
				} else {
					cout<<"No hay carta debajo para voltear "<<endl;
				}
			}
		}
	} else {
		cout<<"MOVIMIENTO INVALIDO"<<endl;
	}
	
	cartaseleccionada1=nullptr;
	cartaseleccionada2=nullptr; //reinicio las selecciones
}
