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
            const float flutuacao;
            float distPercorrida;
        public:
			Plataforma(int id_t = 3, bool atv = true, bool d = false, bool sol = false, float flut = 40.f);
            ~Plataforma();

            void executar();
            void salvar();
            void obstaculizar(Jogador* pJ);

            const float getFlutuacao();
            const float getComprimento();
            const float getAltura();
        };
    }
}