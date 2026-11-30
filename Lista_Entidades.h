#pragma once

#include "Lista_Template.h"
#include "Entidade.h"
using namespace Entidades;

namespace Listas
{
    class Lista_Entidades
    {
    private:
        Lista<Entidade> LE;

    public:
        Lista_Entidades();
        ~Lista_Entidades();

        void incluir(Entidade* pE);
        void remover(Entidade* pE);
        void percorrerExecutar();
		void percorrerDesenhar();
        void percorrerSalvar();
        void limpar();
    };
}