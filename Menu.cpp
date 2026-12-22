#include "Menu.h"

Menu::Menu(float width, float height)
{
    if (!font.openFromFile("arial.ttf")) {
        return;
    }

    sf::Text t(font);

    t.setFillColor(sf::Color::Cyan);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3, height / 5));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3, height * 2 / 5));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3, height * 3 / 5));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3, height * 4 / 5));
    menu.push_back(t);
}


void Menu::draw(sf::RenderWindow& window)
{
    for (int i = 0; i < MAX_LICZBA_POZYCJI; i++)
    {
        window.draw(menu[i]);
    }
}

void Menu::przesunG()
{
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Regular);

    selectedItem--;

    if (selectedItem < 0)
        selectedItem = MAX_LICZBA_POZYCJI - 1;

    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Bold);
}

void Menu::przesunD()
{
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Regular);

    selectedItem++;

    if (selectedItem >= MAX_LICZBA_POZYCJI)
        selectedItem = 0;

    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Bold);
}

void Menu::drawScores(sf::RenderWindow& window)
{
    sf::Text title(font);
    title.setString("Ostatnie wyniki");
    title.setCharacterSize(30);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition({180.f, 40.f});

    window.draw(title);

    std::ifstream file("wyniki.txt");

    std::vector<std::string> wyniki;
    std::string linia;

    while (std::getline(file, linia))
    {
        wyniki.push_back(linia);
    }

    if (wyniki.empty())
    {
        sf::Text tekst(font);
        tekst.setString("Brak zapisanych wynikow");
        tekst.setCharacterSize(20);
        tekst.setFillColor(sf::Color::White);
        tekst.setPosition({180.f, 120.f});

        window.draw(tekst);
    }
    else
    {
        int start = (int)wyniki.size() - 5;

        if (start < 0)
            start = 0;

        int pozycjaY = 120;

        for (int i = (int)wyniki.size() - 1; i >= start; i--)
        {
            sf::Text tekst(font);

            tekst.setString(
                "Wynik: " + wyniki[i]
            );

            tekst.setCharacterSize(22);
            tekst.setFillColor(sf::Color::White);
            tekst.setPosition({180.f, (float)pozycjaY});

            window.draw(tekst);

            pozycjaY += 40;
        }
    }
}