#include "utils.h"
#include <cmath>

void utils::centerizeTextOrigin(sf::Text &text)
{
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(0.5f * bounds.width, 0.5f * bounds.height);
}

sf::FloatRect utils::uniteRects(const sf::FloatRect &a, const sf::FloatRect &b)
{
    const float left = std::min(a.left, b.left);
    const float top = std::min(a.top, b.top);
    const float right = std::max(a.left + a.width, b.left + b.width);
    const float bottom = std::max(a.top + a.height, b.top + b.height);
    return {left, top, right - left, bottom - top};
}

sf::FloatRect utils::moveRectBy(const sf::FloatRect &a, const sf::Vector2f &movement)
{
    return {a.left + movement.x, a.top + movement.y, a.width, a.height};
}

float utils::degreesToRadians(float degrees)
{
    return (degrees * utils::PI / 180.f);
}

sf::Vector2f utils::polarToDecartian(float radius, float degrees)
{
    const float radians = utils::degreesToRadians(degrees);
    return radius * sf::Vector2f(std::cos(radians), std::sin(radians));
}
