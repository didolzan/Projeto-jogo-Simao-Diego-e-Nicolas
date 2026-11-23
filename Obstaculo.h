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
            bool solido;
        public:
            Obstaculo(int id_t = -1, bool atv = false, bool d = false, bool sol = true);
            virtual ~Obstaculo();
            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void obstaculizar(Jogador* pJ) = 0;
			void salvarDataBuffer();
            void danificar(Jogador* p, int dano);
            const bool getDanoso() const;
            const bool getSolido() const;
        };
    }
}