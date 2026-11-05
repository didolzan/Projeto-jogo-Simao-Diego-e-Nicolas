#include "Inim_Fraco.h"

Inim_Fraco::Inim_Fraco(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, bool v = false) :
	Inimigo(identificacao, pos_x, pos_y, hp, nMal, v), tamanho(tam)
{
}
Inim_Fraco::~Inim_Fraco()
{
	nivel_maldade = 0;
	vivo = false;
}
void Inim_Fraco::executar()
{
	//FAZER
}
void Inim_Fraco::danificar()
{
	//FAZER
}
void Inim_Fraco::salvar()
{
	//FAZER
}
const int Inim_Fraco::getTamanho() const
{
	return tamanho;
}