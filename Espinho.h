#pragma once
#include "Obstaculo.h"

class Espinho : public Obstaculo
{
private:
	short int danosidade;
public:
	Espinho(int identificacao = 5, int pos_x = 0, int pos_y = 0, bool d = true, short int dde = 1); //id padrao 5 reservado para espinhos
	~Espinho();
	void executar();
	void salvar();
	void obstaculizar(Jogador* pJ);
};