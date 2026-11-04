#pragma once
#include "Obstaculo.h"

class Plataforma : public Obstaculo
{
private:
	static const int altura;
	static const int comprimento;
public:
	Plataforma(int identificacao = 3, int pos_x = 0, int pos_y = 0, bool d = false); //id padrao 3 reservado para plataformas
	~Plataforma();
	void executar();
	void salvar();
	void obstaculizar(Jogador* pJ);
	const int getComprimento();
	const int getAltura();
};

