#pragma once
#include "Entidade.h"

class Personagem : public Entidade
{
protected:
	int hit_points;
	bool vivo;
	
public:
	Personagem(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int pod = 0, bool v = false);
	~Personagem();
	virtual void executar() = 0;
	virtual void salvar() = 0;
	virtual void mover(int deslocamento_x, int deslocamento_y) = 0;
	void salvarDataBuffer();
	void receberDano(int dano);
	const int getHP() const;
	const bool getVivo() const;
};