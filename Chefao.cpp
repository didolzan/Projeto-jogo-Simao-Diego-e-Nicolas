#include "Chefao.h"

Chefao::Chefao(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, short int frc = 0, bool v = false) :
	Inimigo(identificacao, pos_x, pos_y, hp, nMal, v), tamanho(tam), forca(frc)
{
}
Chefao::~Chefao()
{
	nivel_maldade = 0;
	forca = 0;
	vivo = false;
}
void Chefao::executar()
{
	//FAZER
}
void Chefao::danificar()
{
	//FAZER
}
void Chefao::salvar()
{
	//FAZER
}
const int Chefao::getTamanho() const
{
	return tamanho;
}
const short int Chefao::getForca() const
{
	return forca;
}