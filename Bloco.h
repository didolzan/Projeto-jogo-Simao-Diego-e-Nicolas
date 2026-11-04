#pragma once
#include "Obstaculo.h"

class Bloco : public Obstaculo
{
private:
	float largura;
public:
	Bloco(int identificacao = 4, int pos_x = 0, int pos_y = 0, bool d = false, float l = 0.0f); //id padrao 4 reservado para (DEFINIR NOME)
	~Bloco();
	void executar();
	void salvar();
	void obstaculizar(Jogador* pJ);
	void setLargura(float l);
	const float getLargura() const;
};