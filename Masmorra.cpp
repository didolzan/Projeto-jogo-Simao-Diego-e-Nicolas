#include "Masmorra.h"
#include "Constantes_Tamanho.h"
namespace Fases
{
	
	Masmorra::Masmorra() :
		Fase(),
		maxMagos(5),
		maxEspinhos(5)
	{
		configurarFundo(11);
		criarInimigos();
		criarObstaculos();
	}

	Masmorra::Masmorra(Jogador* jogador, Jogador* jogador2) :
		Fase(jogador, jogador2),
		maxMagos(5),
		maxEspinhos(5)
	{
		configurarFundo(11);
		criarObstaculos();
		criarInimigos();
	}

	Masmorra::~Masmorra()
	{
	}

	void Masmorra::criarInimigos()
	{
		criarMagos();
		criarCaveiras();
	}

	void Masmorra::criarObstaculos()
	{
		criarPlataformas();
		criarEspinhos();
	}

	void Masmorra::criarMagos()
	{
		const int MIN_MAGOS = 3;
		const int NUM_MAGOS = MIN_MAGOS + rand() % (maxMagos - MIN_MAGOS + 1);
		const float POS_X[5] = { 520.f, 760.f, 980.f, 640.f, 1120.f };

		for (int i = 0; i < NUM_MAGOS; i++)
		{
			Mago* pMago = new Mago();
			pMago->setPosicao(POS_X[i], Constantes::PISO - 100);
			pMago->setJogador1(pJog1);
			pMago->setJogador2(pJog2);
			pMago->setFase(this);

			lista_ents.incluir(pMago);
			GC.incluirInimigo(pMago);
		}
	}

	void Masmorra::criarEspinhos()
	{
		const int MIN_ESPINHOS = 3;
		const int NUM_ESPINHOS = MIN_ESPINHOS + rand() % (maxEspinhos - MIN_ESPINHOS + 1);
		const float POS_X[5] = { 380.f, 560.f, 750.f, 940.f, 1120.f };

		vector<Plataforma*> platsLivres = plataformas;

		for (int i = 0; i < NUM_ESPINHOS; i++)
		{
			Espinho* pEsp = new Espinho();
			sf::Vector2f tamEsp = pEsp->getCorpo().getSize();
			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int idx = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[idx];
				platsLivres.erase(platsLivres.begin() + idx);

				pEsp->setPlataforma(pPlat);
				pEsp->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamEsp.x) / 2.f), pPlat->getY() - tamEsp.y); //Deixa no meio da plataforma
			}
			else
				pEsp->setPosicao(POS_X[i], Constantes::PISO - tamEsp.y);
			lista_ents.incluir(pEsp);
			GC.incluirObstaculo(pEsp);
		}
	}

	const int Masmorra::getMaxMagos() const
	{
		return maxMagos;
	}
	const int Masmorra::getMaxEspinhos() const
	{
		return maxEspinhos;
	}
}
