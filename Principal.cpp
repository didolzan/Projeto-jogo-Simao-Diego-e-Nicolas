#include "Principal.h"
Principal::Principal(): 
window(sf::VideoMode(800, 400), "Recomeço"),
pJog1()
{
    window.setFramerateLimit(60);
}
Principal::~Principal()
{

}

void Principal::executar()
{
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            
        }

    /* Renderização */
        window.clear();
        window.draw(pJog1.getCorpo());
        pJog1.mover();
        window.display();

    }
    
    
   
}