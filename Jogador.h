#pragma once
#include "Personagem.h"

class Jogador : public Personagem
{
protected:
	int pontos;
	int poder; // variavel responsavel por definir a quantidade de dano que o personagem causa em ataques bem sucedidos
public:
	Jogador(int identificacao = 1, int pos_x = 0, int pos_y = 0, int hp = 10, int pod = 5, bool v = true); //id padrao 1 (e 2) reservados para jogadores 1 e 2, hp padrao 10 e poder padrao 5
	Jogador(sf::Vector2f pos);
	~Jogador();
	void executar();
	void salvar();
	void mover();
	void pular();
	const int getPontos() const;
	const int getPoder() const;
};