#pragma once
#include "Fase.h"

class Fase_1 : public Fase
{
private:
	const int max_inimigos_medios;
protected:
	void criarInimigos();
	void criarObstaculos();
	void criarChefoes();
	void criarObstaculosMedios();
	void criarInimigosMedios();
public:
	Fase_1();
	~Fase_1();
};