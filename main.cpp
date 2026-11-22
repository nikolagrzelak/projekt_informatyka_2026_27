#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <optional>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float sszerokosc,
            float swysokosc, float spredkosc)
        : x(sx), y(sy), szerokosc(sszerokosc),
          wysokosc(swysokosc), predkosc(spredkosc) {

        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2, wysokosc / 2});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Yellow);
    }

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2 < 0)
        x = szerokosc / 2;

    if (x + szerokosc / 2 > width)
        x = width - szerokosc / 2;

    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}


// KLASA PILKA

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx,
          float svy, float sradius)
        : x(sx), y(sy), vx(svx), vy(svy), radius(sradius) {

        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {

    if (x - radius <= 0) {
        x = radius;
        bounceX();
    }

    if (x + radius >= width) {
        x = width - radius;
        bounceX();
    }

    if (y - radius <= 0) {
        y = radius;
        bounceY();
    }

    shape.setPosition({x, y});
}

bool Pilka::collidePaddle(const Paletka& p) {

    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    float lewa = palX - palW / 2;
    float prawa = palX + palW / 2;
    float gora = palY - palH / 2;

    if (x >= lewa && x <= prawa &&
        (y + radius) >= gora &&
        (y - radius) < gora &&
        vy > 0) {

        vy = -std::abs(vy);
        y = gora - radius;
        shape.setPosition({x, y});

        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}


// MAIN

int main() {

    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(
        sf::VideoMode({640u, 480u}),
        "Arkanoid"
    );

    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Left)) {
            pal.moveLeft();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Right)) {
            pal.moveRight();
        }

        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));

        pal.draw(window);
        pilka.draw(window);

        window.display();
    }

    return 0;
}
