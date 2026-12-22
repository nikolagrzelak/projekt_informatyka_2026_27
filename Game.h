#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"
#include "GameState.h"

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_score = 0; //do ostatnich wynikow
    bool m_gameOver = false;
public:
    Game();
    void reset(); //pilka po zrresetowaniu gry zostaje poza ekranem
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    GameState captureState() const;
    bool loadState(const std::string& filename);
};

