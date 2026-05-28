#include "database.h"
#include "sqlite3.h"
#include <iostream>

// Вспомогательный колбэк
static int scoreCallback(void*, int, char** argv, char**) {
    if (argv && argv[0] && argv[1]) {
        std::cout << " -> " << argv[0] << ": " << argv[1] << " печенек\n";
    }
    return 0;
}
void db::initialize() {
    sqlite3* sdb;
    if (sqlite3_open("pacman.db", &sdb) != SQLITE_OK) {
        std::cerr << "Error opening database!\n";
        return;
    }
    const char* sql = "CREATE TABLE IF NOT EXISTS high_scores ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "name TEXT NOT NULL, "
                      "score INTEGER NOT NULL);";
    if (sqlite3_exec(sdb, sql, nullptr, nullptr, nullptr) != SQLITE_OK) {
        std::cerr << "Error creating table!\n";
    }
    sqlite3_close(sdb);
}
void db::saveHighScore(const std::string& name, int score) {
    sqlite3* sdb;
    if (sqlite3_open("pacman.db", &sdb) == SQLITE_OK) {
        std::string sql = "INSERT INTO high_scores (name, score) VALUES ('" + name + "', " + std::to_string(score) + ");";
        sqlite3_exec(sdb, sql.c_str(), nullptr, nullptr, nullptr);
    }
    sqlite3_close(sdb);
}
//лучший
int db::getBestScore() {
    sqlite3* sdb;
    int bestScore = 0;

    if (sqlite3_open("pacman.db", &sdb) == SQLITE_OK) {
        sqlite3_stmt* stmt;
        const char* sql = "SELECT MAX(score) FROM high_scores;";

        if (sqlite3_prepare_v2(sdb, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                bestScore = sqlite3_column_int(stmt, 0);
            }
        }
        sqlite3_finalize(stmt);
    }
    sqlite3_close(sdb);
    return bestScore;
}
std::string db::getTopScoresString() {
    sqlite3* sdb;
    std::string result = "--- TOP 5 LEADERBOARD ---\n";
    if (sqlite3_open("pacman.db", &sdb) == SQLITE_OK) {
        sqlite3_stmt* stmt;
        const char* sql = "SELECT name, score FROM high_scores ORDER BY score DESC LIMIT 5;";
        if (sqlite3_prepare_v2(sdb, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            int rank = 1;
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                std::string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                int score = sqlite3_column_int(stmt, 1);
                result += std::to_string(rank) + ". " + name + " : " + std::to_string(score) + "\n";
                rank++;
            }
        }
        sqlite3_finalize(stmt);
    }
    sqlite3_close(sdb);
    return result;
}
void db::printTopScores() {
    sqlite3* sdb;
    if (sqlite3_open("pacman.db", &sdb) == SQLITE_OK) {
        std::cout << "\n=== ТАБЛИЦА РЕКОРДОВ PACMAN ===\n";
        const char* sql = "SELECT name, score FROM high_scores ORDER BY score DESC LIMIT 5;";
        sqlite3_exec(sdb, sql, scoreCallback, nullptr, nullptr);
        std::cout << "===============================\n\n";
    }
    sqlite3_close(sdb);
}