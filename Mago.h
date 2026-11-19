#pragma once
#include"Inimigo.h"

class Chefao : public Inimigo
{
private:
	int tamanho;
	short int forca;
public:
	Chefao(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, short int frc = 0, bool v = false);
	~Chefao();
	void executar();
	void danificar(); // Mesma coisa da função danificar virtual void, pode ser que precise receber ponteiro para jogador
	void salvar();
	const int getTamanho() const;
	const short int getForca() const;
	// Aqui poderá haver as funções referentes as planejadas inserções de "padrões de projeto" requeridas 
};