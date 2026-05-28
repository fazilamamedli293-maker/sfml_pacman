#include "packman.h"
#include "field.h"
#include "utils.h"
#include <cmath>

static const sf::Color PACKMAN_COLOR = sf::Color(255, 216, 0);
static const float PACKMAN_SPEED = 120.f;
static const float PACKMAN_RADIUS = 16.0f;
static const float PACKMAN_VISIBLE_RADIUS = 12.0f;
static const float PACKMAN_MOUTH_ANGLE = 110.f;
static const float PACKMAN_ANIMATION_PERIOD = 0.3f;

static sf::Vector2f getRadialPoint(float angle, float radius) {
    return utils::polarToDecartian(radius, angle - 90);
}

static void assignShape(sf::ConvexShape &shape, const std::vector<sf::Vector2f> &points) {
    shape.setPointCount(points.size());
    for (size_t i = 0; i < points.size(); ++i) shape.setPoint(i, points[i]);
}

static void assignPackmanShape(sf::ConvexShape &topShape, sf::ConvexShape &bottomShape, float animationPhase) {
    const float deviationAngle = 0.5f * (2.f * std::abs(0.5f - animationPhase)) * PACKMAN_MOUTH_ANGLE;
    const float radius = PACKMAN_VISIBLE_RADIUS;
    std::vector<sf::Vector2f> points;
    sf::Vector2f center(0, 0.25f * radius);

    // Верхняя челюсть
    for (float angle = 180.f; angle >= deviationAngle; angle -= 5.f) points.push_back(getRadialPoint(angle, radius));
    points.push_back(center);
    assignShape(topShape, points);
    points.clear();

    // Нижняя челюсть
    for (float angle = 180.f; angle <= 360.f - deviationAngle; angle += 5.f) points.push_back(getRadialPoint(angle, radius));
    points.push_back(center);
    assignShape(bottomShape, points);
}

static void updatePackmanDirection(Packman &packman) {
    packman.direction = Direction::NONE;

    // Исправлено: теперь все направления связаны через else if, исключая залипания
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        packman.direction = Direction::UP;
        packman.orientationDegrees = 0;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        packman.direction = Direction::DOWN;
        packman.orientationDegrees = 180;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        packman.direction = Direction::LEFT;
        packman.orientationDegrees = 270;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        packman.direction = Direction::RIGHT;
        packman.orientationDegrees = 90;
    }
}

void initializePackman(Packman &packman) {
    packman.direction = Direction::NONE;
    packman.position = getPackmanStartPosition(0);
    packman.eatenCookies = 0;
    packman.orientationDegrees = 90;
    packman.animationPhase = 0.25f;

    packman.topShape.setFillColor(PACKMAN_COLOR); // Используем константу цвета
    packman.bottomShape.setFillColor(PACKMAN_COLOR);
}

void updatePackman(Packman &packman, float elapsedTime, Field &field) {
    const float step = PACKMAN_SPEED * elapsedTime;
    updatePackmanDirection(packman);

    // Компактный расчёт вектора движения вместо громоздкого switch-case
    sf::Vector2f movement(0.f, 0.f);
    if (packman.direction == Direction::UP)    movement.y -= step;
    if (packman.direction == Direction::DOWN)  movement.y += step;
    if (packman.direction == Direction::LEFT)  movement.x -= step;
    if (packman.direction == Direction::RIGHT) movement.x += step;

    if (checkFieldWallsCollision(field, getPackmanBounds(packman), movement)) {
        packman.direction = Direction::NONE;
    }

    packman.eatenCookies += eatAllCookiesInBounds(field, getPackmanBounds(packman));
    packman.position += movement;

    // Анимация рта (сжато с помощью тернарного оператора и std::fmod)
    packman.animationPhase = (packman.direction == Direction::NONE) ? 0.25f :
        std::fmod(packman.animationPhase + (elapsedTime / PACKMAN_ANIMATION_PERIOD), 1.f);

    assignPackmanShape(packman.topShape, packman.bottomShape, packman.animationPhase);
}

void drawPackman(sf::RenderWindow &window, const Packman &packman) {
    sf::RenderStates states;
    states.transform.translate(packman.position).rotate(packman.orientationDegrees); // Цепочка вызовов (Fluent API)

    window.draw(packman.topShape, states);
    window.draw(packman.bottomShape, states);
}

sf::FloatRect getPackmanBounds(const Packman &packman) {
    float size = 2.f * PACKMAN_RADIUS;
    return {packman.position.x - PACKMAN_RADIUS, packman.position.y - PACKMAN_RADIUS, size, size};
}

