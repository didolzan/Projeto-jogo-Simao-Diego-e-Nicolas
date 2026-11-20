#pragma once
#include "Entidade.h"
#include "Jogador.h"
using namespace Entidades;
using namespace Personagens;

namespace Entidades
{
    namespace Obstaculos
    {
        class Obstaculo : public Entidade
        {
        protected:
            bool danoso;
        public:
            Obstaculo(int identificacao = -1, float pos_x = 0, float pos_y = 0, bool d = false, bool atv = true);
            virtual ~Obstaculo();
            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void obstaculizar(Jogador* pJ) = 0;
			void salvarDataBuffer();
            void danificar(Jogador* p, int dano);
            const bool getDanoso() const;
        };
    }
}