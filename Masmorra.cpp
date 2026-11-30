#include "Masmorra.h"
#include "Constantes_Tamanho.h"
namespace Fases
{
	
	Masmorra::Masmorra() :
		Fase(),
		maxMagos(5),
		maxEspinhos(6)
	{
		configurarFundo(11);
		criarObstaculos();
		criarInimigos();
	}

	Masmorra::Masmorra(Jogador* jogador, Jogador* jogador2, bool novo) :
		Fase(jogador, jogador2),
		maxMagos(5),
		maxEspinhos(6)
	{
		configurarFundo(11);
		if (novo) //só cria novas se for uma fase nova e não um save
		{
			criarObstaculos();
			criarInimigos();
		}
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
		const int QTD_POS = 5;
		const int NUM_MAGOS = MIN_MAGOS + rand() % (maxMagos - MIN_MAGOS + 1);
		float posX[QTD_POS] = { 450.f, 725.f, 1000.f, 1275.f, 1550.f };

		vector<Plataforma*> platsLivres = plataformas;

		// Embaralha a ordem do vetor para variar as posições sorteadas no chão
		for (int i = QTD_POS - 1; i > 0; i--)
		{
			int j = rand() % (i + 1);
			float temp = posX[i];
			posX[i] = posX[j];
			posX[j] = temp;
		}

		for (int i = 0; i < NUM_MAGOS; i++)
		{
			Mago* pMago = new Mago();
			sf::Vector2f tamMago = pMago->getCorpo().getSize();
			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int indice = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[indice];
				platsLivres.erase(platsLivres.begin() + indice);

				pMago->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamMago.x) / 2.f), pPlat->getY() - tamMago.y); // Mago nasce no meio da plataforma
			}
			else
				pMago->setPosicao(posX[i], PISO - 100);

			pMago->setJogador1(pJog1);
			pMago->setJogador2(pJog2);
			pMago->setFase(this);

			lista_ents.incluir(pMago);
			GC.incluirInimigo(pMago);
		}
	}

	void Masmorra::criarEspinhos()
	{
		const int MIN_ESPINHOS = 4;
		const int QTD_POS = 5;
		const int NUM_ESPINHOS = MIN_ESPINHOS + rand() % (maxEspinhos - MIN_ESPINHOS + 1);
		float posX[QTD_POS] = { 350.f, 625.f, 900.f, 1175.f, 1350.f };

		vector<Plataforma*> platsLivres = plataformas;

		// Embaralha a ordem do vetor para variar as posições sorteadas no chão
		for (int i = QTD_POS - 1; i > 0; i--)
		{
			int j = rand() % (i + 1);
			float temp = posX[i];
			posX[i] = posX[j];
			posX[j] = temp;
		}

		//Garante 1 espinho sempre ao lado da porta
		Espinho * pEspPorta = new Espinho();
		sf::Vector2f tamEspPorta = pEspPorta->getCorpo().getSize();
		pEspPorta->setPosicao(porta.getPosition().x - tamEspPorta.x, PISO - tamEspPorta.y);
		lista_ents.incluir(pEspPorta);
		GC.incluirObstaculo(pEspPorta);

		for (int i = 0; i < NUM_ESPINHOS - 1; i++) // -1 por causa do espinho ao lado da porta
		{
			Espinho* pEsp = new Espinho();
			sf::Vector2f tamEsp = pEsp->getCorpo().getSize();

			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int indice = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[indice];
				platsLivres.erase(platsLivres.begin() + indice);

				pEsp->setPlataforma(pPlat);
				pEsp->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamEsp.x) / 2.f), pPlat->getY() - tamEsp.y); //Deixa no meio da plataforma
			}
			else
				pEsp->setPosicao(posX[i], PISO - tamEsp.y);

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
