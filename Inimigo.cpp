#include "Inimigo.h"
#include "Jogador.h"
#include <cmath>

namespace Entidades 
{
    namespace Personagens 
    {
        Inimigo::Inimigo(int id_t, float pos_x, float pos_y, bool gravita, int vida, int mal, int val) :
            Personagem(id_t, pos_x, pos_y, gravita, vida),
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