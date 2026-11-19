#pragma once
#include"Inimigo.h"

class Inim_Medio : public Inimigo
{
private:
	int tamanho;
public:
	Inim_Medio(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, bool v = false);
	~Inim_Medio();
	void executar();
	void danificar(); // Mesma coisa da função danificar virtual void, pode ser que precise receber ponteiro para jogador
	void salvar();
	const int getTamanho() const;
	// Possíveis funções adicionais que venham a diferenciar esse inimigo do inimigo fraco
};