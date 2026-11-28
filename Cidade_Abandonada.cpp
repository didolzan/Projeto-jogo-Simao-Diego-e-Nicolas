#include "Cidade_Abandonada.h"
#include "Constantes_Tamanho.h"
using namespace Entidades::Personagens;
namespace Fases
{
	Cidade_Abandonada::Cidade_Abandonada() :
		Fase(),
		maxLobos(5),
		maxTeias(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
	}

	Cidade_Abandonada::Cidade_Abandonada(Jogador* jogador, Jogador* jogador2) :
		Fase(jogador, jogador2),
		maxLobos(5),
		maxTeias(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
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
		const int MIN_TEIAS = 3;
		const int NUM_TEIAS = MIN_TEIAS + rand() % (maxTeias - MIN_TEIAS + 1);
		const float POS_X[5] = {420, 640, 1020, 780, 900};

		vector<Plataforma*> platsLivres = plataformas;

		for (int i = 0; i < NUM_TEIAS; i++)
		{
			Teia* pTeia = new Teia();
			float tamTeia = pTeia->getLado();
			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int idx = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[idx];
				platsLivres.erase(platsLivres.begin() + idx);

				pTeia->setPlataforma(pPlat);
				pTeia->setPosicao(pPlat->getX() + ((pPlat->getComprimento() - tamTeia) / 2.f), pPlat->getY() - tamTeia); //Deixa no meio da plataforma
			}
			else
				pTeia->setPosicao(POS_X[i],Constantes::PISO - tamTeia);
			lista_ents.incluir(pTeia);
			GC.incluirObstaculo(pTeia);
		}
	}

	void Cidade_Abandonada::criarLobos()
	{
		const int MIN_LOBOS = 3;
		const int NUM_LOBOS = MIN_LOBOS + rand() % (maxLobos - MIN_LOBOS + 1);
		const float POS_X[5] = {500, 740, 1150, 680, 850};
	

		for (int i = 0; i < NUM_LOBOS; i++)
		{
		
			Lobo* pLobo = new Lobo();
			pLobo->setPosicao(POS_X[i], Constantes::PISO - 80);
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

