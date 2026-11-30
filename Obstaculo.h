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
            void salvarDataBuffer();
        protected:
            bool danoso;
            bool solido;
        public:
            Obstaculo(bool atv = false, bool sol = true);
            virtual ~Obstaculo();
            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void obstaculizar(Jogador* pJ) = 0;
            void danificar(Jogador* p, int dano);
            void setDanoso(bool d);
            const bool getDanoso() const;
            const bool getSolido() const;
        };
    }
}