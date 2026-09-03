#ifndef GRAPH_GAME_MINI_GAME_H_
#define GRAPH_GAME_MINI_GAME_H_

#include "formula.h"

#include <random>
#include <string>
#include <vector>

namespace graph_game {

class ConsoleRenderer;

class MiniGame {
 public:
  enum class Result {
    kSolved,
    kSkipped,
  };

  explicit MiniGame(ConsoleRenderer& renderer);

  Result start(const Formula& target, int graph_id);
  int scoreForLastGame() const;

 private:
  std::string formatFormula(const Formula& formula, int graph_id) const;
  void changeCurrentValue(int direction, int column, std::vector<double>& values,
                          std::vector<int>& positions, int graph_id);

  ConsoleRenderer& renderer;
  std::mt19937 generator;
  int score_for_last_game = 0;
};
//int MiniGame::scoreForLastGame() const { return score_for_last_game; }
}  // namespace graph_game

#endif  // GRAPH_GAME_MINI_GAME_H_
