#include "Cidade_Abandonada.h"
#include "Constantes_Tamanho.h"
using namespace Entidades::Personagens;
namespace Fases
{
	Cidade_Abandonada::Cidade_Abandonada() :
		Fase(),
		maxLobos(5),
		maxTeias(6)
	{
		configurarFundo(10);
		criarObstaculos();
		criarInimigos();
	}

	Cidade_Abandonada::Cidade_Abandonada(Jogador* jogador, Jogador* jogador2, bool novo) :
		Fase(jogador, jogador2),
		maxLobos(5),
		maxTeias(6)
	{
		configurarFundo(10);
		if (novo) //só cria novas se for uma fase nova e não um save
		{
			criarObstaculos();
			criarInimigos();
		}
	}
	Cidade_Abandonada::~Cidade_Abandonada()
	{
	}

	void Cidade_Abandonada::criarInimigos()
	{
		criarLobos();
		criarCaveiras();
	}

	void Cidade_Abandonada::criarObstaculos()
	{
		criarPlataformas();
		criarTeias();
	}

	void Cidade_Abandonada::criarTeias()
	{
		const int MIN_TEIAS = 4;
		const int QTD_POS = 5;
		const int NUM_TEIAS = MIN_TEIAS + rand() % (maxTeias - MIN_TEIAS + 1);
		float posX[QTD_POS] = { 350.f, 625.f, 900.f, 1175.f, 1450.f };

		vector<Plataforma*> platsLivres = plataformas;

		// Embaralha a ordem do vetor para variar as posições sorteadas no chão
		for (int i = QTD_POS - 1; i > 0; i--)
		{
			int j = rand() % (i + 1);
			float temp = posX[i];
			posX[i] = posX[j];
			posX[j] = temp;
		}

		// Garante 1 teia sempre em frente à porta
		Teia* pTeiaPorta = new Teia();
		pTeiaPorta->setPosicao(porta.getPosition().x - pTeiaPorta->getLado(), PISO - pTeiaPorta->getLado());
		lista_ents.incluir(pTeiaPorta);
		GC.incluirObstaculo(pTeiaPorta);

		for (int i = 0; i < NUM_TEIAS - 1; i++) //-1 por causa da teia ao lado da porta
		{
			Teia* pTeia = new Teia();
			float tamTeia = pTeia->getLado();
			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int indice = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[indice];
				platsLivres.erase(platsLivres.begin() + indice);

				pTeia->setPlataforma(pPlat);
				pTeia->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamTeia) / 2.f), pPlat->getY() - tamTeia); //Deixa no meio da plataforma
			}
			else
				pTeia->setPosicao(posX[i], PISO - tamTeia);

			lista_ents.incluir(pTeia);
			GC.incluirObstaculo(pTeia);
		}
	}

	void Cidade_Abandonada::criarLobos()
	{
		const int MIN_LOBOS = 3;
		const int QTD_POS = 5;
		const int NUM_LOBOS = MIN_LOBOS + rand() % (maxLobos - MIN_LOBOS + 1);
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

		for (int i = 0; i < NUM_LOBOS; i++)
		{
			Lobo* pLobo = new Lobo();
			sf::Vector2f tamLobo = pLobo->getCorpo().getSize();
			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int indice = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[indice];
				platsLivres.erase(platsLivres.begin() + indice);

				pLobo->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamLobo.x) / 2.f), pPlat->getY() - tamLobo.y); // Lobo nasce no meio da plataforma
			}
			else
				pLobo->setPosicao(posX[i], PISO - tamLobo.y);

			pLobo->setJogador1(pJog1);
			pLobo->setJogador2(pJog2);
			lista_ents.incluir(pLobo);
			GC.incluirInimigo(pLobo);
		}
		
	}
	
	const int Cidade_Abandonada::getMaxLobos() const
	{
		return maxLobos;
	}

	const int Cidade_Abandonada::getMaxTeias() const
	{
		return maxTeias;
	}

}	

