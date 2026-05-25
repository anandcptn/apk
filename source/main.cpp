#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#endif

#include "Game.h"
#include "Bird.h"
#include "Pillar.h"
#include "Walls.h"

// --- Game statics ---
int   Game::WINDOW_WIDTH  = 400;
int   Game::WINDOW_HEIGHT = 600;
float Game::SCREEN_SPEED  = 2.0f;
int   Game::WALLS_SIZE_Y  = 32;
float Game::TIME          = 0.0f;
int   Game::SCORE         = 0;
int   Game::HIGH_SCORE    = 0;
bool  Game::GAME_STARTED  = false;
bool  Game::GAMEOVER      = false;
bool  Game::CAN_RESTART   = false;

// --- Globals used by the main loop ---
sf::RenderWindow* window   = nullptr;
Bird*             bird     = nullptr;
std::vector<Pillar> pillars;
Walls*            walls    = nullptr;
sf::Text          scoreText;
sf::Clock         restartClock;

// ---------------------------------------------------------------------------
// localStorage helpers (no-op on desktop builds)
// ---------------------------------------------------------------------------
static void saveHighScore(int score) {
#ifdef __EMSCRIPTEN__
    // EM_ASM_ lets us drop raw JS inline
    EM_ASM_({ localStorage.setItem('flappy_highscore', $0); }, score);
#endif
}

static int loadHighScore() {
#ifdef __EMSCRIPTEN__
    return EM_ASM_INT({
        var v = localStorage.getItem('flappy_highscore');
        return v ? parseInt(v, 10) : 0;
    });
#else
    return 0;
#endif
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
void drawPillars(sf::RenderWindow& w) {
    for (auto& p : pillars) {
        w.draw(p);
        w.draw(p.secondPillar);
    }
}

void updatePillars() {
    for (auto& p : pillars) p.update();
}

void calculatePillarsCollision(Bird& b) {
    for (auto& p : pillars) p.calculateCollision(b);
}

void updateScore() {
    std::string s = "Score: " + std::to_string(Game::SCORE) +
                    "  Highscore: " + std::to_string(Game::HIGH_SCORE);
    scoreText.setString(s);
}

void restart() {
    window->clear();
    bird->setPosition(sf::Vector2f(bird->getPosition().x, Game::WINDOW_HEIGHT / 2));
    bird->velocity = 0;

    for (auto& p : pillars) p.setPosition(p.startPosition);

    if (Game::SCORE > Game::HIGH_SCORE) {
        Game::HIGH_SCORE = Game::SCORE;
        saveHighScore(Game::HIGH_SCORE);
    }
    Game::SCORE       = 0;
    Game::CAN_RESTART = false;
    Game::GAME_STARTED = false;
    bird->isKilled    = false;
    Game::GAMEOVER    = false;
}

// ---------------------------------------------------------------------------
// Main loop — called by emscripten_set_main_loop (or a while-loop on desktop)
// ---------------------------------------------------------------------------
void mainLoop() {
    sf::Event event;
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
#ifdef __EMSCRIPTEN__
            emscripten_cancel_main_loop();
#endif
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (!Game::GAME_STARTED) Game::GAME_STARTED = true;
                if (Game::CAN_RESTART)  restart();
                else                    bird->jump();
            }
            if (event.key.code == sf::Keyboard::R) restart();
        }
        // Touch / mouse click for mobile browsers
        if (event.type == sf::Event::MouseButtonPressed ||
            event.type == sf::Event::TouchBegan) {
            if (!Game::GAME_STARTED) Game::GAME_STARTED = true;
            if (Game::CAN_RESTART)  restart();
            else                    bird->jump();
        }
    }

    if (Game::GAMEOVER) {
        if (restartClock.getElapsedTime().asSeconds() >= 1.5f) {
            Game::CAN_RESTART = true;
            restartClock.restart();
        }
    } else {
        restartClock.restart();
    }

    bird->update();
    updatePillars();
    calculatePillarsCollision(*bird);
    walls->update();
    updateScore();

    window->clear();
    window->draw(*bird);
    drawPillars(*window);
    walls->drawSelf(*window);
    window->draw(scoreText);
    window->display();
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------
int main() {
    window = new sf::RenderWindow(
        sf::VideoMode(Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT),
        "SlappySquare");
    window->setVerticalSyncEnabled(true);

    bird  = new Bird();
    walls = new Walls();

    for (int i = 0; i < 2; i++)
        pillars.push_back(Pillar(i * Game::WINDOW_WIDTH / 2));

    sf::Font font;
    if (font.loadFromFile("arial.ttf")) {
        scoreText.setString("[Score text]");
        scoreText.setFont(font);
        scoreText.setCharacterSize(16);
        scoreText.setPosition(3, 8 + Game::WALLS_SIZE_Y);
    }

    Game::HIGH_SCORE = loadHighScore();

    restartClock.restart();

#ifdef __EMSCRIPTEN__
    // 0 = use browser's requestAnimationFrame; simulate_infinite_loop = 1
    emscripten_set_main_loop(mainLoop, 0, 1);
#else
    while (window->isOpen()) mainLoop();
#endif

    delete bird;
    delete walls;
    delete window;
    return 0;
}
