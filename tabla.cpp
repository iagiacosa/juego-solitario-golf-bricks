#include "tabla.h"
#include <algorithm>
#include <fstream>
#include "jugadores.h"
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

tabla::tabla(): nomarch("tabla.dat"){
	cargar();
}

void tabla::cargar(){
	//para cargar la tabla 
	ifstream arch(nomarch, ios::binary);
	if(!arch.is_open()){
		cerr<<"El archivo "<<nomarch<<"no existe. Creandolo.."<<endl;
		return;
	}
	j.clear();
	while(!arch.eof()){
		size_t tam;
		if(!arch.read(reinterpret_cast<char*>(&tam),sizeof(tam))){
			break;
		}
		if(tam==0 or tam>100){ // si el tamanio es muy grande salir del bucle 
			break;
		}
		string nombre(tam,'\0');
		if(!arch.read(&nombre[0],tam)) break;
		
		int monedas;
		if(!arch.read(reinterpret_cast<char*>(&monedas),sizeof(monedas))) break;
		
		j.push_back(jugadores(nombre,monedas));
	}
	arch.close();
	
	sort(j.begin(), j.end(), [](const jugadores &a, const jugadores &b) {
		//para acomodar los nombres de los usuarios dependiendo de la cantidad de monedas que posean 
		return a.obtenermonedas() > b.obtenermonedas();
	});
}

void tabla::agregarjugador(const jugadores &jug){
	auto it=find_if(j.begin(),j.end(),[&](const jugadores& jugadoreexistente){
		return jugadoreexistente.obtenernombre()==jug.obtenernombre(); //buscamos si ya existe el nombre que ingreso el usuario
	});
	if(it!=j.end()){ //si ya existia y esta partida obtuvo mayor cantidad de monedas, entonces actualizamos las monedas
		if(jug.obtenermonedas()>it->obtenermonedas()){
			it->establecermonedas(jug.obtenermonedas());
		}
	} else { //si no existia establecemos las monedas que gano en esta partida
		j.push_back(jug);
	}
	//volvemos a acomodas la lista 
	sort(j.begin(),j.end(),[](const jugadores &a, const jugadores &b){
		return a.obtenermonedas()>b.obtenermonedas();
	});
	if(j.size()>10){ //solo queremos los 10 mejores jugadores
		j.resize(10);
	}
	guardar(); //guardamos los cambios realizados 
	cout<<"se han cargado los datos"<<endl;
}

void tabla::guardar(){
	//guardamos los cambios que se realizaron
	ofstream arch(nomarch,ios::binary|ios::trunc);
	if(!arch.is_open()){
		cerr<<"error al abrir el archivo"<<nomarch<<endl;
		return; 
	}
	for(const auto &p:j){
		size_t tam=p.obtenernombre().size();
		
		arch.write(reinterpret_cast<const char*>(&tam), sizeof(tam));
		arch.write(p.obtenernombre().c_str(),tam);
		
		int monedas=p.obtenermonedas();
		arch.write(reinterpret_cast<const char*>(&monedas),sizeof(monedas));
	}
	arch.close();
}
vector<jugadores> tabla::obtenermayorjugador()const{
	//para ver la tabla 
	return j;
}
void tabla::actualizarmonedas(const string& nombre, int nuevasmonedas){
	for(auto& jugador: j){
		if(jugador.obtenernombre()==nombre){ //si el usuario ya existe
			if(nuevasmonedas>jugador.obtenermonedas()){//y tiene mas monedas
				jugador.establecermonedas(nuevasmonedas); //las actualizamos
				guardar(); //guardamos
			}
			return;
		}
	}
	j.push_back(jugadores(nombre,nuevasmonedas));//insertamos en la lista
	sort(j.begin(),j.end(),[](const jugadores &a, const jugadores &b){
		return a.obtenermonedas()>b.obtenermonedas(); //acomodamos las listas de mayor a menor 
	});
	if(j.size()>10){ //solo queremos los 10 mejores jugadores
		j.resize(10);
	}
	guardar();
}
void tabla::actualizaryordenar(){
	//volvemos a ordenar la lista
	cargar();
	sort(j.begin(),j.end(),[](const jugadores &a, const jugadores &b){
		return a.obtenermonedas()>b.obtenermonedas();
	});
	guardar();
}
