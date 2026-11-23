#include "Inimigo.h"
#include "Jogador.h"

namespace Entidades 
{
    namespace Personagens 
    {
        Inimigo::Inimigo(int id_t, bool atv, int vida, int mal, int val) :
            Personagem(id_t, vida, atv),
            nivelMaldade(mal),
            valor(val)
        {
        }

        Inimigo::~Inimigo() 
        {
        }

        void Inimigo::salvarDataBuffer() 
        {
        }

        void Inimigo::perseguir(Jogador* pJ) 
        {
            if (pJ) 
            {
                float posJogadorX = pJ->getX();

                if (posJogadorX < x) 
                    velocidade.x = -velocidadesMaximas.x;
                else if (posJogadorX > x) 
                    velocidade.x = velocidadesMaximas.x;
                else
                    velocidade.x = 0.f;
            }
            else
				cerr << "Erro: ponteiro para Jogador nulo em Inimigo::perseguir()" << endl;
        }

		void Inimigo::setMaldade(int mal)
		{
			nivelMaldade = mal;
		}

        const int Inimigo::getMaldade() const
        {
			return nivelMaldade;
        }

		void Inimigo::setValor(int val)
		{
			valor = val;
		}

        const int Inimigo::getValor() const
        {
            return valor;
        }
    } 
} 