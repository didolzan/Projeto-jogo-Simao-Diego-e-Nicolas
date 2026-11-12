#pragma once
#pragma once

template <class TL>
class Lista {
public:
    template <class TE>
    class Elemento {
    private:
        Elemento<TE>* pProx;
        TE* pinfo;
    public:
        Elemento();
        ~Elemento();
        void setInfo(TE* p);
        void setProx(Elemento<TE>* pE);
        Elemento<TE>* getProximo();
        TE* getInfo();
    };
private:
    Elemento<TL>* pPrimeiro;
    Elemento<TL>* pUltimo;

public:
    Lista();
    ~Lista();

    void incluir(TL* p);
    void limpar();

    Elemento<TL>* getPrimeiro();
    Elemento<TL>* getUltimo();
};
