#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Obstaculo::Obstaculo(bool atv, bool sol) :
			Entidade(atv), danoso(rand() % 2), solido(sol)
		{
		}

		Obstaculo::~Obstaculo()
		{
			danoso = false;
			solido = false;
		}

		void Obstaculo::salvarDataBuffer()
		{
			Entidade::salvarDataBuffer();
			buffer << danoso << ' ' << solido << ' ';
		}

		void Obstaculo::danificar(Jogador* p, int dano)
		{
			if (p)
				p->operator-=(dano);
			else
				cout << "ponteiro nulo em Obstaculo::danificar()" << endl;
		}

		void Obstaculo::setDanoso(bool d)
		{
			danoso = d;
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