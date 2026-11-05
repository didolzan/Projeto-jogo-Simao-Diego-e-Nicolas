#pragma once
#include"Inimigo.h"

class Inim_Fraco : public Inimigo
{
private:
	int tamanho; // Colocado tamanho por não ter sido escolhido se algum dos inimigos vai ser um círculo ou não, por isso tamanho no lugar de raio
public:
	Inim_Fraco(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, bool v = false); 
	~Inim_Fraco();
	void executar();
	void danificar(); // Mesma coisa da função danificar virtual void, pode ser que precise receber ponteiro para jogador
	void salvar();
	const int getTamanho() const;
	// Só pra registrar, é possível que as funções de mover tenham que ser diferentes para cada inimigo, mais trabalho, mas talvez seja necessário
};