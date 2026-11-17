#pragma once
#include "Personagem.h"

class Inimigo : public Personagem
{
protected:
	int nivel_maldade;
public:
	Inimigo(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, bool v = false); // Id de inimigos , desde o newba até Chefão ainda não definidos, assim como range do "nivel de maldade"
	~Inimigo();
	virtual void executar() = 0;
	virtual void danificar() = 0; // Pode ser que precise receber ponteiro para jogador
	virtual void salvar() = 0;
	void salvarDataBuffer();
	void mover(int deslocamento_x, int deslocamento_y); 
	const int getMaldade() const;
};