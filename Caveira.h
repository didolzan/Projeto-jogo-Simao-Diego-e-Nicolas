#pragma once

#include "Inimigo.h"

namespace Entidades
{
    namespace Personagens
    {
        class Caveira : public Inimigo
        {
        private:
            float distPatrulha;
            float distPercorrida;

        public:
            Caveira(int id_t = 6, float pos_x = 0, float pos_y = 0, bool gravita = true, int vida = 1, int mal = 1, int val = 1, float dist = 20.f);
            ~Caveira();

            void executar();
            void salvar();
            void danificar(Jogador* p);
            void mover();

            void inverterDirecao();
            void setDistPatrulha(float dist);
            const float getDistPatrulha() const;
        };
    }
}