#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Obstaculo::Obstaculo(int identificacao, bool atv, bool d, bool sol) :
			Entidade(identificacao, atv), danoso(d), solido(sol)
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
			{
				if (danoso)
					p->operator-=(dano);
				else
					cout << "tentativa de dano com obstaculo não danoso." << endl;
			}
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