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
			Plataforma(int id_t = 3, float pos_x = 600.f, float pos_y = 450.f, bool d = false, bool sol = true, bool atv = true);
            ~Plataforma();

            void executar();
            void salvar();
            void obstaculizar(Jogador* pJ);

            const float getComprimento();
            const float getAltura();
        };
    }
}