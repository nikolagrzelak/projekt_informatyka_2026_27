#include <fstream>
#include "GameState.h"

void GameState::capture(
    const Paletka& paletka,
    const Pilka& pilka,
    const std::vector<Stone>& bloki
) {
    paddlePosition = {
        paletka.getX(), 
        paletka.getY()
    };

    ballPosition = {
        pilka.getX(),
        pilka.getY()
    };

    ballVelocity = {
        pilka.getVx(),
        pilka.getVy()
    };

    blocks.clear();

    for (const Stone& blok : bloki) {
        sf::Vector2f pozycja = blok.getPosition();

        BlockData dane;
        dane.x = pozycja.x;
        dane.y = pozycja.y;
        dane.hp = blok.getHP();

        blocks.push_back(dane);
    }
}

bool GameState::saveToFile(const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    file << "BALL " << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";

    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();

    return !file.fail();
}


bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    std::string label;

    // Odczyt paletki
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y)
        || label != "PADDLE") {
        return false;
    }

    // Odczyt pilki
    if (!(file >> label >> ballPosition.x >> ballPosition.y
        >> ballVelocity.x >> ballVelocity.y)
        || label != "BALL") {
        return false;
    }

    // Odczyt liczby blokow
    int blocksCount;

    if (!(file >> label >> blocksCount)
        || label != "BLOCKS_COUNT"
        || blocksCount < 0 || blocksCount > 10000) {
        return false;
    }

    blocks.clear();

    // Odczyt blokow
    for (int i = 0; i < blocksCount; i++) {
        BlockData dane;

        if (!(file >> dane.x >> dane.y >> dane.hp)) {
            return false;
        }

        blocks.push_back(dane);
    }

    return true;
}


void GameState::apply(
    Paletka& paletka,
    Pilka& pilka,
    std::vector<Stone>& bloki
) {
    // Przywracanie paletki
    paletka.setPosition(paddlePosition);

    // Przywracanie pilki
    pilka.reset(ballPosition, ballVelocity);

    // Usuwamy obecne bloki
    bloki.clear();

    // Wymiary blokow takie same jak podczas tworzenia gry
    const float WIDTH = 640.f;

    const int ILOSC_KOLUMN = 6;

    const float ROZMIAR_BLOKU_Y = 25.f;

    const float ROZMIAR_BLOKU_X =
        (WIDTH - (ILOSC_KOLUMN - 1) * 2.f)
        / ILOSC_KOLUMN;

    sf::Vector2f size(
        ROZMIAR_BLOKU_X,
        ROZMIAR_BLOKU_Y
    );

    // Odtwarzamy bloki
    for (const auto& dane : blocks) {
        bloki.emplace_back(
            sf::Vector2f(dane.x, dane.y),
            size,
            dane.hp
        );
    }
}
