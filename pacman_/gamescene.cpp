#include "gamescene.h"
#include "database.h"
#include "utils.h"
#include <cassert>
#include <map>

static const sf::Color TRANSPARENT_GRAY = sf::Color(200, 200, 200, 200);
static const std::map<GhostId, std::string> TEXTURE_MAPPING = {
    { GhostId::BLINKY, RED_GHOST_TEXTURE }, { GhostId::PINKY, PINK_GHOST_TEXTURE },
    { GhostId::INKY, BLUE_GHOST_TEXTURE }, { GhostId::CLYDE, ORANGE_GHOST_TEXTURE }
};
static bool initGhost(std::map<GhostId, Ghost> &g, GhostId id, int lvl) {
    return initializeGhost(g[id], getGhostStartPosition(id, lvl), TEXTURE_MAPPING.at(id));
}
static unsigned getRemCookies(const GameScene &s) { return s.totalCookieCount - s.packman.eatenCookies; }

static void setLabel(sf::Text &l, sf::Font &f, const std::string &str, unsigned sz, sf::Color c, sf::Vector2f pos) {
    l.setFont(f); l.setString(str); l.setCharacterSize(sz); l.setFillColor(c); l.setPosition(pos);
    utils::centerizeTextOrigin(l);
}
void initializeGameScene(GameScene &s, const sf::Vector2f &sz, int lvl) {
    if (!s.arial.loadFromFile("res/arialn.ttf")) { assert(false); exit(1); }
    initializeField(s.field, lvl);
    initializePackman(s.packman);

    if (!initGhost(s.ghosts, GhostId::BLINKY, lvl) || !initGhost(s.ghosts, GhostId::PINKY, lvl) ||
        !initGhost(s.ghosts, GhostId::INKY, lvl) || !initGhost(s.ghosts, GhostId::CLYDE, lvl)) { assert(false); exit(1); }

    s.gameState = GameState::Playing;
    s.totalCookieCount = countRemainingCookies(s.field);
    s.scoreSaved = false;

    setLabel(s.gameOverLabel, s.arial, "", 30, sf::Color::Black, 0.5f * sz);
    setLabel(s.highContestLabel, s.arial, "HIGH SCORE: " + std::to_string(db::getBestScore()), 24, sf::Color::Yellow, {sz.x * 0.5f, 10.f});
    setLabel(s.topScoresLabel, s.arial, "", 20, sf::Color::White, {sz.x * 0.5f, sz.y * 0.38f});

    s.gameOverBackground.setFillColor(TRANSPARENT_GRAY);
    s.gameOverBackground.setSize(sz);
    s.retryButton.setSize({160.f, 50.f});
    s.retryButton.setFillColor(sf::Color(70, 70, 70));
    s.retryButton.setOutlineThickness(2.f);
    s.retryButton.setOutlineColor(sf::Color::White);
    s.retryButton.setPosition(sz.x * 0.5f - 80.f, sz.y * 0.85f);
    setLabel(s.retryButtonLabel, s.arial, "RETRY", 24, sf::Color::Green, {sz.x * 0.5f, sz.y * 0.85f + 25.f});
}
void updateGameScene(GameScene &s, float dt) {
    if (s.gameState == GameState::Playing) {
        updatePackman(s.packman, dt, s.field);
        for (auto &p : s.ghosts) updateGhost(p.second, dt, s.field, s.packman.position);

        for (const auto &p : s.ghosts) {
            if (getGhostBounds(p.second).intersects(getPackmanBounds(s.packman))) {
                s.gameOverLabel.setString("Game Over! You lose.");
                utils::centerizeTextOrigin(s.gameOverLabel);
                s.gameState = GameState::PlayerLosed;
                break;
            }
        }
        if (getRemCookies(s) == 0) {
            int nxt = s.field.currentLevel + 1;
            if (nxt < 2) {
                initializeField(s.field, nxt);
                s.packman.position = getPackmanStartPosition(nxt);
                s.packman.eatenCookies = 0;
                s.totalCookieCount = getRemCookies(s);
                for (auto &p : s.ghosts) p.second.shape.setPosition(getGhostStartPosition(p.first, nxt));
            } else {
                s.gameOverLabel.setString("Congratulations, you won!");
                utils::centerizeTextOrigin(s.gameOverLabel);
                s.gameState = GameState::PlayerWon;
            }
        }
    }
    if (s.gameState != GameState::Playing && !s.scoreSaved) {
        db::saveHighScore("PLAYER", s.packman.eatenCookies);
        s.scoreSaved = true;
        s.topScoresLabel.setString(db::getTopScoresString());
        utils::centerizeTextOrigin(s.topScoresLabel);
    }
}
std::string getGameSceneWindowTitle(const GameScene &s) {
    return (s.gameState == GameState::Playing) ? "Packman: " + std::to_string(getRemCookies(s)) + " Cookies Left" :
           (s.gameState == GameState::PlayerWon) ? "Packman: Congratulations, You Won!" : "Packman: Unfortunately, You Lose";
}
void drawGameScene(sf::RenderWindow &w, const GameScene &s) {
    drawField(w, s.field);
    drawPackman(w, s.packman);
    for (const auto &p : s.ghosts) drawGhost(w, p.second);
    w.draw(s.highContestLabel);

    if (s.gameState != GameState::Playing) {
        w.draw(s.gameOverBackground); w.draw(s.gameOverLabel);
        if (s.scoreSaved) w.draw(s.topScoresLabel);
        w.draw(s.retryButton); w.draw(s.retryButtonLabel);
    }
}
void destroyGameScene(GameScene &s) { destroyField(s.field); }
