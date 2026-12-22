#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include <vector>
#define MAX_LICZBA_POZYCJI 4

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    void draw(sf::RenderWindow& window);

    void przesunG();
    void przesunD();

    void drawScores(sf::RenderWindow& window);

    int getSelectedItem() {
        return selectedItem;
    }
};