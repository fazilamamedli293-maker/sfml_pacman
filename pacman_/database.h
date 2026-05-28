
#include <string>

namespace db {

    void initialize();
    void saveHighScore(const std::string& name, int score);
    //макс знач
    int getBestScore();

    // получение ТОП-5 в виде строки
    std::string getTopScoresString();

    void printTopScores();
}
