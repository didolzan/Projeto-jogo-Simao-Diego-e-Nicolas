#pragma once
#include "Obstaculo.h"

namespace Entidades
{
    namespace Obstaculos
    {
        class Plataforma : public Obstaculo
        {
        private:
            static const float altura;
            static const float comprimento;
        public:
			Plataforma(int id_t = 3, bool atv = true, bool d = false, bool sol = true);
            ~Plataforma();

            void executar();
            void salvar();
            void obstaculizar(Jogador* pJ);

            const float getComprimento();
            const float getAltura();
        };
    }
}