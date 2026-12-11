#ifndef BLOQUE2_H
#define BLOQUE2_H
#include <vector>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

class bloque2 {
public:
	bloque2(const Vector2f &pos, const Color &color, int max_estado);
	virtual ~bloque2()=default;
	void dibujar(RenderWindow &w);
	RectangleShape &obtenerforma();
	bool esdestruido() const;
	void cambiarcolor();
protected:
	virtual void cambiarcolorespecifico()=0;
	
	RectangleShape shape;
	int estado;
	int maxestado;
};

class bloquerojo:public bloque2{
public:
	bloquerojo(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloquenaranja:public bloque2{
public:
	bloquenaranja(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloqueamarillo:public bloque2{
public:
	bloqueamarillo(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloqueverde:public bloque2{
public:
	bloqueverde(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloqueazul:public bloque2{
public:
	bloqueazul(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloquevioleta:public bloque2{
public:
	bloquevioleta(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};

class bloquerosado:public bloque2{
public:
	bloquerosado(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};
class bloqueblanco:public bloque2{
public:
	bloqueblanco(const Vector2f &pos);
private:
	void cambiarcolorespecifico() override;
};
#endif
