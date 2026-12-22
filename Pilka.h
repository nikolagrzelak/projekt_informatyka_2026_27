#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    sf::Vector2f velocity; //wprowadzenie przesuniecia zaleznego od czasu
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx,
        float svy, float sradius)
        : x(sx), y(sy), velocity(svx, svy), radius(sradius) {

        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move(float dt) {
        shape.move(velocity * dt);
        sf::Vector2f position = shape.getPosition();
        x = position.x;
        y = position.y;
    }

    void bounceX() {
        velocity.x = -velocity.x;
    }

    void bounceY() {
        velocity.y = -velocity.y;
    }

    void collideWalls(float width, float height) {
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

    bool collidePaddle(const Paletka& p) {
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
            velocity.y > 0) {

            velocity.y = -std::abs(velocity.y);
            y = gora - radius;
            shape.setPosition({x, y});

            return true;
        }

        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    void reset(sf::Vector2f position, sf::Vector2f sVelocity) {
        x = position.x;
        y = position.y;
        velocity = sVelocity;

        shape.setPosition({x, y});
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return velocity.x; }
    float getVy() const { return velocity.y; }
    float getRadius() const { return radius; }
};