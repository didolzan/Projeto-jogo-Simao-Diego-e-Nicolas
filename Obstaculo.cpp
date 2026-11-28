#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Obstaculo::Obstaculo(int id_t, bool atv, bool sol) :
			Entidade(id_t, atv), danoso(rand() % 2), solido(sol)
		{
		}

		Obstaculo::~Obstaculo()
		{
			danoso = false;
			solido = false;
		}

		void Obstaculo::salvarDataBuffer()
		{
			//FAZER
		}

		void Obstaculo::danificar(Jogador* p, int dano)
		{
			if (p)
				p->operator-=(dano);
			else
				cout << "ponteiro nulo em Obstaculo::danificar()" << endl;
		}

		const bool Obstaculo::getDanoso() const
		{
			return danoso;
		}
		const bool Obstaculo::getSolido() const
		{
			return solido;
		}
	}
}