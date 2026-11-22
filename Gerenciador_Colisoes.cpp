#include "Gerenciador_Colisoes.h"
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;
using namespace Entidades;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

namespace Gerenciadores
{
    Gerenciador_Colisoes::Gerenciador_Colisoes() :
		pJog1(NULL), pChao(NULL)
    {
        limparListas();
    }

    Gerenciador_Colisoes::~Gerenciador_Colisoes()
    {
        limparListas();
        pJog1 = NULL;
		pChao = NULL;
    }

    const bool Gerenciador_Colisoes::verificarColisao(Entidade* pe1, Entidade* pe2) const
    {
        if (!pe1 || !pe2)
        {
            cout << "ponteiro nulo em Gerenciador_Colisoes::verificarColisao()" << endl;
            return false;
        }

        sf::Vector2f tam1 = pe1->getCorpo().getSize();
        sf::Vector2f tam2 = pe2->getCorpo().getSize();

        float centroX1 = pe1->getX() + tam1.x / 2.f;
        float centroY1 = pe1->getY() + tam1.y / 2.f;
        float centroX2 = pe2->getX() + tam2.x / 2.f;
        float centroY2 = pe2->getY() + tam2.y / 2.f;

        float distX = abs(centroX1 - centroX2);
        float distY = abs(centroY1 - centroY2);

        float somaMetadeX = (tam1.x + tam2.x) / 2.f;
        float somaMetadeY = (tam1.y + tam2.y) / 2.f;

        return (distX < somaMetadeX) && (distY < somaMetadeY);
    }

    const bool Gerenciador_Colisoes::verificarColisao(Entidade* pE, const sf::RectangleShape* pC) const
    {
        if (!pE || !pC)
        {
            cout << "ponteiro nulo em Gerenciador_Colisoes::verificarColisao()" << endl;
            return false;
        }

        sf::Vector2f tam1 = pE->getCorpo().getSize();
        sf::Vector2f tam2 = pC->getSize();

        float centroX1 = pE->getX() + tam1.x / 2.f;
        float centroY1 = pE->getY() + tam1.y / 2.f;
        float centroX2 = pC->getPosition().x + tam2.x / 2.f;
        float centroY2 = pC->getPosition().y + tam2.y / 2.f;

        float distX = abs(centroX1 - centroX2);
        float distY = abs(centroY1 - centroY2);

        float somaMetadeX = (tam1.x + tam2.x) / 2.f;
        float somaMetadeY = (tam1.y + tam2.y) / 2.f;

        return (distX < somaMetadeX) && (distY < somaMetadeY);
    }

    void Gerenciador_Colisoes::tratarColisoesJogsObstacs()
    {
        if (!pJog1 || pJog1->getNumVidas() <= 0)
            return;

        sf::Vector2f tamJog = pJog1->getCorpo().getSize();

        for (list<Obstaculo*>::iterator it = LOs.begin(); it != LOs.end(); ++it)
        {
            Obstaculo* pObst = *it;

            if (pObst && verificarColisao(pJog1, pObst))
            {
                if (pObst->getSolido())
                {
                    sf::Vector2f tamObst = pObst->getCorpo().getSize();

                    float dist_x = (pJog1->getX() + tamJog.x / 2.f) - (pObst->getX() + tamObst.x / 2.f);
                    float dist_y = (pJog1->getY() + tamJog.y / 2.f) - (pObst->getY() + tamObst.y / 2.f);

                    float sobreposicaoX = ((tamJog.x + tamObst.x) / 2.f) - abs(dist_x);
                    float sobreposicaoY = ((tamJog.y + tamObst.y) / 2.f) - abs(dist_y);

                    // Colisão Horizontal
                    if (sobreposicaoX <= sobreposicaoY)
                    {
                        if (dist_x < 0.f)
                            pJog1->setPosicao(pJog1->getX() - sobreposicaoX, pJog1->getY());
                        else
                            pJog1->setPosicao(pJog1->getX() + sobreposicaoX, pJog1->getY());
                    }
                    // Colisão Vertical 
                    else
                    {
                        if (dist_y < 0.f)
                            pJog1->setPosicao(pJog1->getX(), pJog1->getY() - sobreposicaoY);
                        else
                        {
                            pJog1->setPosicao(pJog1->getX(), pJog1->getY() + sobreposicaoY);
                            if (pJog1->getVelocidades().y < 0.f)
                                pJog1->setVelocidadeY(0.f);
                        }
                    }
                }

                pObst->obstaculizar(pJog1);
            }
        }
    }

    void Gerenciador_Colisoes::tratarColisoesJogsInimgs()
    {
        if (!pJog1 || pJog1->getNumVidas() <= 0)
            return;

        sf::Vector2f tamJog = pJog1->getCorpo().getSize();

        for (vector<Inimigo*>::iterator it = LIs.begin(); it != LIs.end();)
        {
            Inimigo* pInim = *it;

            if (!pInim || pInim->getNumVidas() <= 0)
            {
                it = LIs.erase(it);
                continue;
            }
            if (pJog1->getAtacando() && verificarColisao(pInim, &pJog1->getAreaAtaque()))
            {
                pInim->operator-=(pJog1->getPoder());

                    if (pJog1->getAreaAtaque().getPosition().x >= pJog1->getX())
                        pInim->setPosicao(pInim->getX() + 20.f, pInim->getY());
                    else
                        pInim->setPosicao(pInim->getX() - 20.f, pInim->getY());

                    if (pInim->getNumVidas() <= 0)
                    {
                        pJog1->operator+=(pInim->getValor());
						pInim->setAtivo(false);
                        it = LIs.erase(it);
                        continue;
                    }
            }

            if (verificarColisao(pJog1, pInim))
            {
                sf::Vector2f tamInim = pInim->getCorpo().getSize();

                float dist_x = (pJog1->getX() + tamJog.x / 2.f) - (pInim->getX() + tamInim.x / 2.f);
                float dist_y = (pJog1->getY() + tamJog.y / 2.f) - (pInim->getY() + tamInim.y / 2.f);

                float sobreposicaoX = ((tamJog.x + tamInim.x) / 2.f) - abs(dist_x);
                float sobreposicaoY = ((tamJog.y + tamInim.y) / 2.f) - abs(dist_y);

                // Colisão Horizontal
                if (sobreposicaoX <= sobreposicaoY)
                {
                    if (dist_x < 0.f)
                        pJog1->setPosicao(pJog1->getX() - (sobreposicaoX + 30.0f), pJog1->getY());
                    else
                        pJog1->setPosicao(pJog1->getX() + (sobreposicaoX + 30.0f), pJog1->getY());
                    pInim->danificar(pJog1);
                }                    
                // Colisão Vertical 
                else
                {
                    if (dist_y < 0.f)
                        pJog1->setPosicao(pJog1->getX(), pJog1->getY() - (sobreposicaoY + 30.0f));
                    else
                        pJog1->setPosicao(pJog1->getX(), pJog1->getY() + (sobreposicaoY + 30.0f));
                    pInim->danificar(pJog1);
                }
				if (pJog1->getNumVidas() <= 0)
		    		cout << "Jogador morreu!" << endl;  
            }
            it++;
        }
    }

    void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
    {
        //FAZER
    }

    void Gerenciador_Colisoes::tratarColisoesInimigsObstacs()
    {
        // FAZER
    }

    void Gerenciador_Colisoes::tratarColisoesJogsChao()
    {
        if (!pChao)
        {
            cout << "Ponteiro para chão nulo no gerenciador de colisões" << endl;
            return;
        }
        if (!pJog1)
        {
            cout << "Ponteiro para jogador nulo no gerenciador de colisões" << endl;
            return;
        }

        float topoChao = pChao->getPosition().y;
        if (verificarColisao(pJog1, pChao))
        {
            float alturaJog = pJog1->getCorpo().getSize().y;
            pJog1->setPosicao(pJog1->getX(), topoChao - alturaJog);
            pJog1->setNoChao(true);
        }

    }
    void Gerenciador_Colisoes::tratarColisoesInimgsChao()
    {
        if (!pChao)
        {
            cout << "Ponteiro para chão nulo no gerenciador de colisões" << endl;
			return;
        }
		float topoChao = pChao->getPosition().y;
        for (vector<Inimigo*>::iterator it = LIs.begin(); it != LIs.end(); ++it)
        {
            Inimigo* pInim = *it;
            if (pInim && verificarColisao(pInim, pChao))
            {
                float alturaInim = pInim->getCorpo().getSize().y;
                pInim->setPosicao(pInim->getX(), topoChao - alturaInim);
                pInim->setNoChao(true);
            }
        }

    }

    void Gerenciador_Colisoes::incluirInimigo(Inimigo* pi)
    {
        if (!pi)
            cout << "Gerenciador_Colisoes::incluirInimigo() - ponteiro nulo" << endl;
        else
            LIs.push_back(pi);
    }

    void Gerenciador_Colisoes::incluirObstaculo(Obstaculo* po)
    {
        if (!po)
            cout << "Gerenciador_Colisoes::incluirObstaculo() - ponteiro nulo" << endl;
        else
            LOs.push_back(po);
    }

    void Gerenciador_Colisoes::incluirProjetil(Magia* pj)
    {
        if (!pj)
            cout << "Gerenciador_Colisoes::incluirProjetil() - ponteiro nulo" << endl;

        else
            LPs.insert(pj);
    }

    void Gerenciador_Colisoes::removerObstaculo(Obstaculo* po)
    {
        LOs.remove(po);
    }

    void Gerenciador_Colisoes::removerProjetil(Magia* pj)
    {
        LPs.erase(pj);
    }

    void Gerenciador_Colisoes::executar()
    {
        tratarColisoesInimgsChao();
        tratarColisoesJogsChao();
        tratarColisoesJogsInimgs();
        tratarColisoesJogsObstacs();
        tratarColisoesJogsProjeteis();
        tratarColisoesInimigsObstacs();
    }
    
    void Gerenciador_Colisoes::setJogador(Jogador* pJ)
    {
        pJog1 = pJ;
    }

	void Gerenciador_Colisoes::setChao(const sf::RectangleShape* pC)
	{
		pChao = pC;
	}

    void Gerenciador_Colisoes::limparListas()
    {
        LIs.clear();
        LOs.clear();
        LPs.clear();
    }
}

    