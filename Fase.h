#pragma once
#include "Ente.h"
#include "Lista_Entidades.h"

class Fase : public Ente
{
protected:
	Lista_Entidades lista_ents;
	//Gerenciador_Colisoes GC;
public:
	Fase();
	~Fase();
	virtual void executar();
	void criarInimigosFaceis();
	void criarPlataformas();
	void criarCenario();
	virtual void criarInimigos() = 0;
	virtual void criarObstaculos() = 0;
};