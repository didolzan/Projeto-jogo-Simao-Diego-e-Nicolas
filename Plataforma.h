#pragma once
#include "Obstaculo.h"

namespace Entidades
{
    namespace Obstaculos
    {
        class Plataforma : public Obstaculo
        {
        protected:
            void salvarDataBuffer();
        private:
            static const float altura;
            static const float comprimento;
            const float flutuacao;
            float distPercorrida;
        public:
			Plataforma(bool atv = true, bool sol = true , float flut = 0.f, float dist = 0.f);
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