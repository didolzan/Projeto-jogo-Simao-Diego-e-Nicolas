#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        Personagem::Personagem(bool atv, int vida) :
            Entidade(atv),
            numVidas(vida),
            noChao(false)
        {
        }

        Personagem::~Personagem() 
        {
        }

        void Personagem::salvarDataBuffer() 
        {
            Entidade::salvarDataBuffer();
            buffer << numVidas << ' ';
        }

        void Personagem::setNoChao(bool grounded) 
        {
            noChao = grounded;
            if (noChao)
		        velocidade.y = 0.f;
        }

        const bool Personagem::getNoChao() const 
        {
            return noChao;
        }

        void Personagem::operator-=(int dano) 
        {
            numVidas -= dano;
            if (numVidas < 0)
                numVidas = 0;
        }

		void Personagem::setVida(int vida)
		{
			numVidas = vida;
		}

        const int Personagem::getNumVidas() const 
        {
            return numVidas;
        }

    } 
}