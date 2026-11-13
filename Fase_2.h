#pragma once

#include "Fase.h"

class Fase_2 : public Fase
{
private:
	const int max_chefoes;
protected:
	void criarInimigos();
	void criarObstaculos();
	void criarChefoes();
	void criarObstaculosMedios();
	void criarProjeteis();
public:
	Fase_2();
	~Fase_2();
};