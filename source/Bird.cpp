#include "Bird.h"
#include <cmath>

Bird::Bird() {
    setSize(sf::Vector2f(16, 16));
    setPosition(sf::Vector2f(Game::WINDOW_WIDTH / 4, Game::WINDOW_HEIGHT / 2));
    setOrigin(8, 8);
}

void Bird::update() {
    setFillColor(sf::Color::Black);
    setOutlineThickness(2);
    if (isKilled) {
        setOutlineColor(sf::Color::Red);
    } else {
        setOutlineColor(sf::Color::White);
    }

    if (!Game::GAME_STARTED) return;

    if (velocity > 0) velocity += 0.15f;
    else velocity += 0.08f;

    if (getPosition().y < Game::WINDOW_HEIGHT - (16 + Game::WALLS_SIZE_Y) && getPosition().y > 16 + Game::WALLS_SIZE_Y) {
        setPosition(sf::Vector2f(getPosition().x, getPosition().y + velocity));
    } else if (getPosition().y >= Game::WINDOW_HEIGHT - (16 + Game::WALLS_SIZE_Y)) {
        velocity = 0;
    } else if (getPosition().y <= 16 + Game::WALLS_SIZE_Y) {
        velocity = std::fmax(velocity, 0.0f);
        setPosition(sf::Vector2f(getPosition().x, getPosition().y + velocity));
    }

    if (getPosition().y <= 16 + Game::WALLS_SIZE_Y || getPosition().y >= Game::WINDOW_HEIGHT - (16 + Game::WALLS_SIZE_Y)) {
        if (!isKilled) kill();
    }
}

void Bird::jump() {
    if (isKilled) return;
    if (velocity > 0) velocity = 0;
    velocity += -4;
    if (velocity < -6) velocity = -6;
}

void Bird::kill() {
    isKilled = true;
    Game::GAMEOVER = true;
}
