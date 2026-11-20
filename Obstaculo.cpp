#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Obstaculo::Obstaculo(int identificacao, float pos_x, float pos_y, bool d, bool atv) :
			Entidade(identificacao, pos_x, pos_y, atv), danoso(d)
		{
		}

		Obstaculo::~Obstaculo()
		{
			danoso = false;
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
	}
}