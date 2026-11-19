#pragma once
#include "Entidade.h"
#include "Jogador.h"

namespace Entidades
{
    namespace Obstaculos
    {
        class Obstaculo : public Entidade
        {
        protected:
            bool danoso;
        public:
            Obstaculo(int identificacao = -1, int pos_x = 0, int pos_y = 0, bool d = false);
            ~Obstaculo();
            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void obstaculizar(Personagens::Jogador* pJ) = 0;
            const bool getDanoso() const;
        };
    }
}