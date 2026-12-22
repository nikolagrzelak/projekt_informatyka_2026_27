#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include "Game.h"

Game::Game(): 
    m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(320.f, 330.f, 240.f, 180.f, 8.f)
{
    // m_window.setFramerateLimit(60);

    const float WIDTH = 640.f;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;

    const float ROZMIAR_BLOKU_Y = 25.f;

    const float ROZMIAR_BLOKU_X =
        (WIDTH - (ILOSC_KOLUMN - 1) * 2.f)
        / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::reset()
{
    m_score = 0;
    m_gameOver = false;
    
    m_paletka.setPosition({320.f, 440.f});

    m_pilka.reset(
        {320.f, 330.f},
        {240.f, 180.f}
    );

    m_bloki.clear();

    const float WIDTH = 640.f;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;

    const float ROZMIAR_BLOKU_Y = 25.f;

    const float ROZMIAR_BLOKU_X =
        (WIDTH - (ILOSC_KOLUMN - 1) * 2.f)
        / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt)
{
    // if (m_gameOver)
    // return;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Left))
    {
        m_paletka.moveLeft();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Right))
    {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(640.f);

    m_pilka.move(dt.asSeconds());
    m_pilka.collideWalls(640.f, 480.f);

    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki)
    {
        if (blok.isDestroyed())
            continue;

        float bx = blok.getPosition().x;
        float by = blok.getPosition().y;
        float bw = blok.getSize().x;
        float bh = blok.getSize().y;

        float px = m_pilka.getX();
        float py = m_pilka.getY();
        float r = m_pilka.getRadius();

        if (px + r >= bx && px - r <= bx + bw &&
            py + r >= by && py - r <= by + bh)
        {
            if (blok.getHP() == 1)
            {
                m_score += 1;
            }

            blok.trafienie();
            m_pilka.bounceY();
            break;
        }
    }

    size_t i = 0;

    while (i < m_bloki.size())
    {
        if (m_bloki[i].isDestroyed())
        {
            m_bloki.erase(m_bloki.begin() + i);
        }
        else
        {
            i++;
        }
    }

    if (m_pilka.getY() - m_pilka.getRadius() > 480.f && !m_gameOver)
    {
        std::cout << "MISS! KONIEC GRY\n";

        m_gameOver = true;

        std::ofstream file("wyniki.txt", std::ios::app);

        if (file.is_open())
        {
            file << m_score << "\n";
            file.close();
        }
    }
}


void Game::render(sf::RenderTarget& target)
{
    for (auto& blok : m_bloki)
    {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}

// void Game::run()
// {
//     while (m_window.isOpen())
//     {
//         processEvents();

//         sf::Time dt = m_deltaClock.restart();

//         update(dt);

//         render();
//     }
// }
GameState Game::captureState() const {
    GameState state;

    state.capture(m_paletka, m_pilka, m_bloki);

    return state;
}

bool Game::loadState(const std::string& filename) {
    GameState state;

    if (!state.loadFromFile(filename)) {
        return false;
    }

    state.apply(m_paletka, m_pilka, m_bloki);

    return true;
}