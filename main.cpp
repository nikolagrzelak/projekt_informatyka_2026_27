#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class GameStatus
{
    Menu,
    Playing,
    Scores,
    Exiting
};

int main()
{
    // Tworzenie okna
    sf::RenderWindow window{sf::VideoMode({640u, 480u}), "Arkanoid"};

    window.setFramerateLimit(60);

    // Tworzenie obiektow
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;

    GameStatus currentState = GameStatus::Menu;

    sf::Clock deltaClock;

    // Petla glowna
    while (window.isOpen() && currentState != GameStatus::Exiting)
    {
        // OBSLUGA ZDARZEN
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed =
                event->getIf<sf::Event::KeyPressed>())
            {
                // MENU
                if (currentState == GameStatus::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunG();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunD();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            currentState = GameStatus::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            if (game.loadState("zapis.txt"))
                            {
                                std::cout << "Gra wczytana!" << std::endl;
                                currentState = GameStatus::Playing;
                            }
                            else
                            {
                                std::cout << "Blad wczytywania gry!" << std::endl;
                            }
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameStatus::Scores;
                            std::cout << "Ostatnie wyniki...\n";
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            currentState = GameStatus::Exiting;
                        }
                    }
                }

                // GRA
                else if (currentState == GameStatus::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameStatus::Menu;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        GameState savedState = game.captureState();
                    
                        if (savedState.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana!" << std::endl;
                        } else {
                            std::cout << "Blad zapisu gry!" << std::endl;
                        }
                    }
                }

                // WYNIKI
                else if (currentState == GameStatus::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameStatus::Menu;
                    }
                }
            }
        }

        sf::Time dt = deltaClock.restart();

        if (currentState == GameStatus::Playing)
        {
            game.update(dt);
        }

        window.clear();

        if (currentState == GameStatus::Menu)
        {
            menu.draw(window);
        }

        else if (currentState == GameStatus::Playing)
        {
            game.render(window);
        }

        else if (currentState == GameStatus::Scores)
        {
            menu.drawScores(window);
        }

        window.display();
    }

    return 0;
}
