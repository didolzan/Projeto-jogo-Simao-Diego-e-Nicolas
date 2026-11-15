#include "Ente.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 400), "Protótipo de Movimentação e fase inicial");

    /* Texturas player */

    sf::Texture playerTexture;
    sf::Sprite playerSprite;

    if (playerTexture.loadFromFile("Assets/player.png"))
    {
        std::cout << "Carregou player" << std::endl;
        playerSprite.setTexture(playerTexture);
        int playersizeX = 0;
        int Y = 0;
        playerSprite.setPosition(sf::Vector2f(100, 284));
    }


    /* Texturas Inimigo */

    sf::Texture enemyTexture;
    sf::Sprite enemySprite;

    if (enemyTexture.loadFromFile("Assets/caveira.png"))
    {
        std::cout << "Carregou caveira" << std::endl;
        enemySprite.setTexture(enemyTexture);
        enemySprite.setPosition(sf::Vector2f(300, 284));
    }

    /* Chão */
    sf::RectangleShape rectangle(sf::Vector2f(800, 100));
    rectangle.setPosition(sf::Vector2f(0, 300));
    rectangle.setFillColor(sf::Color::White);

    /* Loop principal */
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed)
            {
                /*
                if (event.key.code == sf::Keyboard::W)
                {
                    std::cout << "Apertou W" << std::endl;
                    sf::Vector2f position = playerSprite.getPosition();
                    playerSprite.setPosition(position + sf::Vector2f(0, -1));
                }
                */ //nao anda pra cima

                if (event.key.code == sf::Keyboard::A)
                {
                    std::cout << "Apertou A" << std::endl;
                    sf::Vector2f position = playerSprite.getPosition();
                    playerSprite.setPosition(position + sf::Vector2f(-1, 0));
                }

                /*
                if (event.key.code == sf::Keyboard::S)
                {
                    std::cout << "Apertou S" << std::endl;
                    sf::Vector2f position = playerSprite.getPosition();
                    playerSprite.setPosition(position + sf::Vector2f(0, 1));
                }
                */ //nao anda pra baixo

                if (event.key.code == sf::Keyboard::D)
                {
                    std::cout << "Apertou D" << std::endl;
                    sf::Vector2f position = playerSprite.getPosition();
                    playerSprite.setPosition(position + sf::Vector2f(1, 0));
                }
            }
        }

    /* Renderização */
        window.clear();
        window.draw(rectangle);
        window.draw(enemySprite);
        window.draw(playerSprite);
        window.display();

    }
    
    
   
    return 0;
}