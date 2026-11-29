#pragma once

#include "Inimigo.h"

namespace Entidades
{
    namespace Personagens
    {
        class Caveira : public Inimigo
        {
        protected:
            void salvarDataBuffer();
        private:
            float distPatrulha;
            float distPercorrida;

        public:
            Caveira(bool atv = true, int vida = 1, int mal = 0, int val = 0);
            ~Caveira();

            void executar();
            void salvar();
            void danificar(Jogador* p);
            void mover();

            void inverterDirecao();
            void setDistPatrulha(float dist, float perc = 0.f);
            const float getDistPatrulha() const;
        };
    }
}