#include "Inimigo.h"
#include "Jogador.h"

namespace Entidades 
{
    namespace Personagens 
    {
        Inimigo::Inimigo(bool atv, int vida, int mal, int val) :
            Personagem(atv, vida),
            nivelMaldade(mal),
            valor(val > 0 ? val : mal)
        {
        }

        Inimigo::~Inimigo() 
        {
        }

        void Inimigo::salvarDataBuffer() 
        {
            Personagem::salvarDataBuffer();
            buffer << nivelMaldade << ' ' << valor << ' ';
        }

        const float Inimigo::fatorVelocidade(int maldadeBase) const
        {
            const float BONUS_POR_NIVEL = 0.25f;   // +25% de velocidade por nível acima da base

            float fator = 1.f + BONUS_POR_NIVEL * (nivelMaldade - maldadeBase);
            if (fator < 1.f)
                fator = 1.f;   // nunca fica mais lento que a base
            return fator;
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