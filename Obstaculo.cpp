#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Obstaculo::Obstaculo(int identificacao, float pos_x, float pos_y, bool d, bool sol, bool atv) :
			Entidade(identificacao, pos_x, pos_y, atv), danoso(d), solido(sol)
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