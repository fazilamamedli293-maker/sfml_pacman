#pragma once

#include "field.h"
#include "ghost.h"
#include "packman.h"
#include <map>

enum class GameState
{
    Playing,
    PlayerLosed,
    PlayerWon,
};

struct GameScene
{
    Field field;
    Packman packman;
    std::map<GhostId, Ghost> ghosts;
    GameState gameState;
    unsigned totalCookieCount;
    bool scoreSaved = false;

    //рекорд и ретрай
    std::string playerName = "";
    sf::Text playerNameLabel;
    sf::Text topScoresLabel;
    sf::RectangleShape retryButton;
    sf::Text retryButtonLabel;

    sf::Font arial;
    sf::RectangleShape gameOverBackground;
    sf::Text gameOverLabel;
    sf::Text highContestLabel;
};

void initializeGameScene(GameScene &scene, const sf::Vector2f &sceneSize, int levelIndex = 0);
void updateGameScene(GameScene &scene, float elapsedTime);
std::string getGameSceneWindowTitle(const GameScene &scene);
void drawGameScene(sf::RenderWindow &window, const GameScene &scene);
void destroyGameScene(GameScene &scene);
