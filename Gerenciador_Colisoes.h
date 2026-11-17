#pragma once
#include <vector>
#include <list>
#include <set>
#include "Inimigo.h"
#include "Obstaculo.h"
#include "Projetil.h"
#include "Jogador.h"
#include "Entidade.h"

using namespace std;

class Gerenciador_Colisoes
{
private:
	vector<Inimigo*> LIs;
	list<Obstaculo*> LOs;
	set<Projetil*> LPs;
	Jogador* pJog1;

	const bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
	void tratarColisoesJogsObstacs();
	void tratarColisoesJogsInimgs();
	void tratarColisoesJogsProjeteis();
public:
	Gerenciador_Colisoes();
	~Gerenciador_Colisoes();
	void incluirInimigo(Inimigo* pi);
	void incluirObstaculo(Obstaculo* po);
	void incluirProjetil(Projetil* pj);
	void executar();
};