#include "Gerenciador_Colisoes.h"
#include "Constantes_Tamanho.h"
#include <algorithm>
#include <iostream>

using namespace Constantes;
using namespace std;
using namespace Entidades;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

namespace Gerenciadores
{
    Gerenciador_Colisoes::Gerenciador_Colisoes() :
		 pChao(NULL)
    {
        limparListas();
    }

    Gerenciador_Colisoes::~Gerenciador_Colisoes()
    {
        limparListas();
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
        for (vector<Jogador*>::iterator itJ = LJs.begin(); itJ != LJs.end(); ++itJ)
        {
            Jogador* pJog = *itJ;

            if (!pJog || pJog->getNumVidas() <= 0)
                continue;

            sf::Vector2f tamJog = pJog->getCorpo().getSize();

            for (list<Obstaculo*>::iterator it = LOs.begin(); it != LOs.end();)
            {
                Obstaculo* pObst = *it;

                if (!pObst || !pObst->getAtivo())
                {
                    it = LOs.erase(it);
                    continue;
                }

                if (verificarColisao(pJog, pObst))
                {
                    if (pObst->getSolido())
                    {
                        sf::Vector2f tamObst = pObst->getCorpo().getSize();

                        float dist_x = (pJog->getX() + tamJog.x / 2.f) - (pObst->getX() + tamObst.x / 2.f);
                        float dist_y = (pJog->getY() + tamJog.y / 2.f) - (pObst->getY() + tamObst.y / 2.f);

                        float sobreposicaoX = ((tamJog.x + tamObst.x) / 2.f) - abs(dist_x);
                        float sobreposicaoY = ((tamJog.y + tamObst.y) / 2.f) - abs(dist_y);

                        // Colisão Horizontal
                        if (sobreposicaoX <= sobreposicaoY)
                        {
                            if (dist_x < 0.f)
                                pJog->setPosicao(pJog->getX() - sobreposicaoX, pJog->getY());
                            else
                                pJog->setPosicao(pJog->getX() + sobreposicaoX, pJog->getY());
                        }
                        // Colisão Vertical 
                        else
                        {
                            if (dist_y < 0.f)
                                pJog->setPosicao(pJog->getX(), pJog->getY() - sobreposicaoY);
                            else
                            {
                                pJog->setPosicao(pJog->getX(), pJog->getY() + sobreposicaoY);
                                if (pJog->getVelocidades().y < 0.f)
                                    pJog->setVelocidadeY(0.f);
                            }
                        }
                    }

                    pObst->obstaculizar(pJog);
                }
                it++;
            }

        }
    }

    void Gerenciador_Colisoes::tratarColisoesJogsInimgs()
    {
        for (vector<Jogador*>::iterator itJ = LJs.begin(); itJ != LJs.end(); ++itJ)
        {
            Jogador* pJog = *itJ;

            if (!pJog || pJog->getNumVidas() <= 0)
                continue;

            sf::Vector2f tamJog = pJog->getCorpo().getSize();

            for (vector<Inimigo*>::iterator it = LIs.begin(); it != LIs.end();)
            {
                Inimigo* pInim = *it;

                if (!pInim || pInim->getNumVidas() <= 0)
                {
                    it = LIs.erase(it);
                    continue;
                }
                if (pJog->getAtacando() && verificarColisao(pInim, &pJog->getAreaAtaque()))
                {
                    pInim->operator-=(pJog->getPoder());

                    if (pJog->getAreaAtaque().getPosition().x >= pJog->getX())
                        pInim->setPosicao(pInim->getX() + 20.f, pInim->getY());
                    else
                        pInim->setPosicao(pInim->getX() - 20.f, pInim->getY());

                    if (pInim->getNumVidas() <= 0)
                    {
                        pJog->operator+=(pInim->getValor());
                        pInim->setAtivo(false);
                        it = LIs.erase(it);
                        continue;
                    }
                }

                if (verificarColisao(pJog, pInim))
                {
                    sf::Vector2f tamInim = pInim->getCorpo().getSize();

                    float dist_x = (pJog->getX() + tamJog.x / 2.f) - (pInim->getX() + tamInim.x / 2.f);
                    float dist_y = (pJog->getY() + tamJog.y / 2.f) - (pInim->getY() + tamInim.y / 2.f);

                    float sobreposicaoX = ((tamJog.x + tamInim.x) / 2.f) - abs(dist_x);
                    float sobreposicaoY = ((tamJog.y + tamInim.y) / 2.f) - abs(dist_y);

                    // Colisão Horizontal
                    if (sobreposicaoX <= sobreposicaoY)
                    {
                        if (dist_x < 0.f)
                            pJog->setPosicao(pJog->getX() - sobreposicaoX, pJog->getY());
                        else
                            pJog->setPosicao(pJog->getX() + sobreposicaoX, pJog->getY());
                    }
                    // Colisão Vertical 
                    else
                    {
                        if (dist_y < 0.f)
                            pJog->setPosicao(pJog->getX(), pJog->getY() - sobreposicaoY);
                        else
                            pJog->setPosicao(pJog->getX(), pJog->getY() + sobreposicaoY);
                    }
                    if (!pJog->emKnockback())
                    {
                        float dirX = (dist_x < 0.f) ? -1.f : 1.f;
                        pJog->aplicarKnockback(dirX * 9.f, -7.f);

                        pInim->danificar(pJog);
                    }
                    if (pJog->getNumVidas() <= 0)
                        cout << "Jogador morreu!" << endl;
                }
                it++;
            }
        }
    }

    void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
    {
        for (set<Magia*>::iterator itP = LPs.begin(); itP != LPs.end(); )
        {
            Magia* pMag = *itP;

            if (!pMag || !pMag->getAtivo())
            {
                itP = LPs.erase(itP);
                continue;
            }

            bool colidiu = false;
            for (vector<Jogador*>::iterator itJ = LJs.begin(); itJ != LJs.end(); ++itJ)
            {
                Jogador* pJog = *itJ;

                if (!pJog || pJog->getNumVidas() <= 0)
                    continue;

                if (verificarColisao(pJog, pMag))
                {
                    pMag->danificar(pJog);
                    pMag->setAtivo(false);
                    colidiu = true;
                    break;
                }
            }

            if (colidiu)
                itP = LPs.erase(itP);
            else
                ++itP;
        }
    }

    void Gerenciador_Colisoes::tratarColisoesInimigsObstacs()
    {
        for (vector<Inimigo*>::iterator itI = LIs.begin(); itI != LIs.end(); ++itI)
        {
            Inimigo* pInim = *itI;

            if (!pInim || pInim->getNumVidas() <= 0)
                continue;

            sf::Vector2f tamInim = pInim->getCorpo().getSize();

            for (list<Obstaculo*>::iterator it = LOs.begin(); it != LOs.end();)
            {
                Obstaculo* pObst = *it;

                if (!pObst || !pObst->getAtivo())
                {
                    it = LOs.erase(it);
                    continue;
                }

                if (pObst->getSolido() && verificarColisao(pInim, pObst))
                {
                    sf::Vector2f tamObst = pObst->getCorpo().getSize();

                    float dist_x = (pInim->getX() + tamInim.x / 2.f) - (pObst->getX() + tamObst.x / 2.f);
                    float dist_y = (pInim->getY() + tamInim.y / 2.f) - (pObst->getY() + tamObst.y / 2.f);

                    float sobreposicaoX = ((tamInim.x + tamObst.x) / 2.f) - abs(dist_x);
                    float sobreposicaoY = ((tamInim.y + tamObst.y) / 2.f) - abs(dist_y);

                    // Colisão Horizontal
                    if (sobreposicaoX <= sobreposicaoY)
                    {
                        if (dist_x < 0.f)
                            pInim->setPosicao(pInim->getX() - sobreposicaoX, pInim->getY());
                        else
                            pInim->setPosicao(pInim->getX() + sobreposicaoX, pInim->getY());
                    }
                    // Colisão Vertical
                    else
                    {
                        if (dist_y < 0.f)
                        {
                            pInim->setPosicao(pInim->getX(), pInim->getY() - sobreposicaoY);
                            pInim->setVelocidadeY(0.f);
                            pInim->setNoChao(true);
                        }
                        else
                        {
                            pInim->setPosicao(pInim->getX(), pInim->getY() + sobreposicaoY);
                            if (pInim->getVelocidades().y < 0.f)
                                pInim->setVelocidadeY(0.f);
                        }
                    }
                }
                it++;
            }
        }
    }

    void Gerenciador_Colisoes::tratarColisoesJogsLimitesFase()
    {
        if (!pChao)
        {
            cout << "Ponteiro para chão nulo no gerenciador de colisões" << endl;
            return;
        }
        if (LJs.empty())
        {
            cout << "Lista de jogadores nula no gerenciador de colisões" << endl;
            return;
        }

        float topoChao = pChao->getPosition().y;

        for (vector<Jogador*>::iterator itJ = LJs.begin(); itJ != LJs.end(); ++itJ)
        {
            Jogador* pJog = *itJ;
            if (pJog)
            {
                sf::Vector2f tamJog = pJog->getCorpo().getSize();

                //Colisão com Chão
                if (verificarColisao(pJog, pChao))
                {
                    pJog->setPosicao(pJog->getX(), topoChao - tamJog.y);
                    pJog->setNoChao(true);
                }

                //Colisão com laterais
                if (pJog->getX() < 0.f)
                    pJog->setPosicao(0.f, pJog->getY());
                else if (pJog->getX() + tamJog.x > Constantes::LARGURA_J)
                    pJog->setPosicao(Constantes::LARGURA_J - tamJog.x, pJog->getY());
            }
        }
    }
    void Gerenciador_Colisoes::tratarColisoesInimgsLimitesFase()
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
            if (pInim)
            {
                sf::Vector2f tamInim = pInim->getCorpo().getSize();

                //Colisão com Chão
                if (verificarColisao(pInim, pChao))
                {
                    pInim->setPosicao(pInim->getX(), topoChao - tamInim.y);
                    pInim->setNoChao(true);
                }

                //Colisão com laterais
                if (pInim->getX() < 0.f)
                    pInim->setPosicao(0.f, pInim->getY());
                else if (pInim->getX() + tamInim.x > Constantes::LARGURA_J)
                    pInim->setPosicao(Constantes::LARGURA_J - tamInim.x, pInim->getY());
            }
        }

    }
    void Gerenciador_Colisoes::tratarColisoesProjeteisLimitesFase()
    {
        for (set<Magia*>::iterator itP = LPs.begin(); itP != LPs.end(); )
        {
            Magia* pMag = *itP;

            if (!pMag || !pMag->getAtivo())
            {
                itP = LPs.erase(itP);
                continue;
            }
            if (pMag->getX() < -MARGEM_FORA_TELA || pMag->getX() > LARGURA_J + MARGEM_FORA_TELA ||
                pMag->getY() < -MARGEM_FORA_TELA || pMag->getY() > ALTURA_J + MARGEM_FORA_TELA ||
                (pChao && verificarColisao(pMag, pChao)))
            {
                pMag->setAtivo(false);
                itP = LPs.erase(itP);
                continue;
            }
            itP++;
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
        tratarColisoesInimgsLimitesFase();
        tratarColisoesJogsLimitesFase();
        tratarColisoesProjeteisLimitesFase();
        tratarColisoesJogsInimgs();
        tratarColisoesJogsObstacs();
        tratarColisoesJogsProjeteis();
        tratarColisoesInimigsObstacs();
    }
    
    void Gerenciador_Colisoes::incluirJogador(Jogador* pJ)
    {
        if (!pJ)
            cout << "ERRO: ponteiro para jogador nulo em Gerenciador_Colisoes::incluiorJogador(Jogador* pJ)" << endl;
        else if (find(LJs.begin(), LJs.end(), pJ) == LJs.end())
            LJs.push_back(pJ);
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

    