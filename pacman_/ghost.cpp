#include "ghost.h"
#include "field.h"
#include <cmath>
#include <limits>

static const float GHOST_SPEED = 60.f;
static const float GHOST_SIZE = 32.f;
static const sf::IntRect FRAME_EYES_LEFT(0, 0, 32, 32);
static const sf::IntRect FRAME_EYES_CENTER(32, 0, 32, 32);
static const sf::IntRect FRAME_EYES_RIGHT(64, 0, 32, 32);

const char BLUE_GHOST_TEXTURE[] = "res/ghost-blue.png";
const char PINK_GHOST_TEXTURE[] = "res/ghost-pink.png";
const char RED_GHOST_TEXTURE[] = "res/ghost-red.png";
const char ORANGE_GHOST_TEXTURE[] = "res/ghost-orange.png";

// расчёт расстояния
static float getDistance(sf::Vector2f p1, sf::Vector2f p2)
{
    return std::sqrt(std::pow(p1.x - p2.x, 2) + std::pow(p1.y - p2.y, 2));
}
static void chooseSmartDirection(Ghost &ghost, const Field &field, const sf::Vector2f &packmanPos)
{
    Direction directions[] = { Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT };
    Direction bestDir = ghost.direction;
    float minDistance = std::numeric_limits<float>::max();

    for (Direction dir : directions)
    {
        if (dir == Direction::UP && ghost.direction == Direction::DOWN) continue;
        if (dir == Direction::DOWN && ghost.direction == Direction::UP) continue;
        if (dir == Direction::LEFT && ghost.direction == Direction::RIGHT) continue;
        if (dir == Direction::RIGHT && ghost.direction == Direction::LEFT) continue;

        sf::Vector2f movement(0.f, 0.f);
        float testStep = 2.f;
        if (dir == Direction::UP) movement.y -= testStep;
        if (dir == Direction::DOWN) movement.y += testStep;
        if (dir == Direction::LEFT) movement.x -= testStep;
        if (dir == Direction::RIGHT) movement.x += testStep;

        sf::FloatRect testBounds = ghost.shape.getGlobalBounds();
        if (!checkFieldWallsCollision(field, testBounds, movement))
        {
            sf::Vector2f futurePos = ghost.shape.getPosition() + movement;
            float dist = getDistance(futurePos, packmanPos);
            if (dist < minDistance)
            {
                minDistance = dist;
                bestDir = dir;
            }
        }
    }
    ghost.direction = bestDir;
}
bool initializeGhost(Ghost &ghost, const sf::Vector2f &position, const std::string &texturePath)
{
    if (!ghost.texture.loadFromFile(texturePath))
    {
        return false;
    }
    ghost.direction = Direction::NONE;
    ghost.shape.setSize({GHOST_SIZE, GHOST_SIZE});
    ghost.shape.setPosition(position);
    ghost.shape.setTexture(&ghost.texture);
    ghost.shape.setTextureRect(FRAME_EYES_CENTER);

    return true;
}
void updateGhost(Ghost &ghost, float elapsedTime, const Field &field, const sf::Vector2f &packmanPos)
{
    const float step = GHOST_SPEED * elapsedTime;

    if (ghost.direction == Direction::NONE)
    {
        chooseSmartDirection(ghost, field, packmanPos);
    }
    sf::Vector2f movement(0.f, 0.f);
    if (ghost.direction == Direction::UP) movement.y -= step;
    if (ghost.direction == Direction::DOWN) movement.y += step;
    if (ghost.direction == Direction::LEFT) movement.x -= step;
    if (ghost.direction == Direction::RIGHT) movement.x += step;

    sf::FloatRect ghostBounds = ghost.shape.getGlobalBounds();
    if (checkFieldWallsCollision(field, ghostBounds, movement))
    {
        chooseSmartDirection(ghost, field, packmanPos);
    }
    ghost.shape.move(movement);
    // глаза
    if (ghost.direction == Direction::LEFT)
        ghost.shape.setTextureRect(FRAME_EYES_LEFT);
    else if (ghost.direction == Direction::RIGHT)
        ghost.shape.setTextureRect(FRAME_EYES_RIGHT);
    else
        ghost.shape.setTextureRect(FRAME_EYES_CENTER);
}
void drawGhost(sf::RenderWindow &window, const Ghost &ghost)
{
    window.draw(ghost.shape);
}
sf::FloatRect getGhostBounds(const Ghost &ghost)
{
    return ghost.shape.getGlobalBounds();
}