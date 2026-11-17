/*#include "Gerenciador_Colisoes.h"

Gerenciador_Colisoes::Gerenciador_Colisoes() :
	pJog1(NULL)
{
	LIs.clear();
	LOs.clear();
	LPs.clear();
}

Gerenciador_Colisoes::~Gerenciador_Colisoes()
{
}

const bool Gerenciador_Colisoes::verificarColisao(Entidade* pe1, Entidade* pe2) const
{
	//FAZER
	return false;
}

void Gerenciador_Colisoes::tratarColisoesJogsObstacs()
{
	//FAZER
}

void Gerenciador_Colisoes::tratarColisoesJogsInimgs()
{
	//FAZER
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
{
	//FAZER
}

void Gerenciador_Colisoes::incluirInimigo(Inimigo* pi)
{
	if (!pi)
		cout << "Gerenciador_Colisoes::incluirInimigo() - ponteiro nulo" << endl;
	else
		LIs.push_back(pi);
}

void Gerenciador_Colisoes::incluirObstaculo(Obstaculo* po)
{
	if (!po)
		cout << "Gerenciador_Colisoes::incluirObstaculo() - ponteiro nulo" << endl;
	else
		LOs.push_back(po);
}

void Gerenciador_Colisoes::incluirProjetil(Projetil* pj)
{
	if (!pj)
		cout << "Gerenciador_Colisoes::incluirProjetil() - ponteiro nulo" << endl;

	else
		LPs.insert(pj);
}

void Gerenciador_Colisoes::executar()
{
	//FAZER
}*/