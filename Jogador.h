#pragma once
#include "Personagem.h"

class Jogador : public Personagem
{
protected:
	int pontos;
	
public:
	Jogador(int identificacao = 1, int pos_x = 0, int pos_y = 0, int hp = 10, int pod = 5, bool v = true); //id padrao 1 (e 2) reservados para jogadores 1 e 2, hp padrao 10 e poder padrao 5
	~Jogador();
	void executar();
	void salvar();
	void mover(int deslocamento_x, int deslocamento_y);
	const int getPontos() const;
	const int getPoder() const;
	const bool getVivo() const;
};