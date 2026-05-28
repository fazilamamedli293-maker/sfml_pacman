#include "gamescene.h"
#include <SFML/Graphics.hpp>
#include "sqlite3.h"
#include <iostream>
#include "utils.h"
#include "database.h"

void handleEvents(sf::RenderWindow& window, GameScene& scene)
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window.close();

        if (scene.gameState == GameState::PlayerLosed || scene.gameState == GameState::PlayerWon)
        {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (scene.retryButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                {
                    // перезапускаем игру с 1 уровня
                    initializeGameScene(scene, sf::Vector2f(window.getSize()), 0);
                }
            }
        }
    }
}
void update(sf::Clock& clock, GameScene& scene)
{
    const float elapsedTime = clock.getElapsedTime().asSeconds();
    clock.restart();
    updateGameScene(scene, elapsedTime);
}
void render(sf::RenderWindow& window, const GameScene& scene)
{
    window.clear();
    drawGameScene(window, scene);
    window.display();
}
int main(int, char* [])
{
    db::initialize(); // файлы и таблицы при запуске

    std::cout << "SQLite Version: " << sqlite3_libversion() << std::endl;

    sf::ContextSettings settings;
    settings.antialiasingLevel = 4;
    sf::RenderWindow window(sf::VideoMode(800, 800), "PacMan Game Clone", sf::Style::Close, settings);

    sf::Clock clock;
    GameScene scene;
    initializeGameScene(scene, sf::Vector2f(window.getSize()));

    while (window.isOpen())
    {
        handleEvents(window,scene);
        update(clock, scene);
        window.setTitle(getGameSceneWindowTitle(scene));
        render(window, scene);
    }
    destroyGameScene(scene);
    return 0;
}

