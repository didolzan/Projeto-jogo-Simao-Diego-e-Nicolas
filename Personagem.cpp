#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        Personagem::Personagem(int id_t, float pos_x, float pos_y, bool gravita, int vida, bool atv) :
            Entidade(id_t, pos_x, pos_y, gravita, atv),
            numVidas(vida),
            noChao(false)
        {
        }

        Personagem::~Personagem() 
        {
        }

        void Personagem::salvarDataBuffer() 
        {
            //FAZER
        }

        void Personagem::setNoChao(bool grounded) 
        {
            noChao = grounded;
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