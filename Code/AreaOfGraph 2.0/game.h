#ifndef GRAPH_GAME_GAME_H_
#define GRAPH_GAME_GAME_H_

#include "console_renderer.h"
#include "graph_manager.h"
#include "mini_game.h"
#include "player.h"

#include <windows.h>
#include <vector>

namespace graph_game {


class Game {
 public:
  Game();

  void run();

 private:
  void waitForStart();
  void initialize();
  void gameLoop();
  void processInput(char key);
  void handleObject(COORD next_position);
  void handleGate(COORD next_position,
                  const std::vector<std::string>& object_data);
  void handleBarrier();
  void handleFormula();
  void handleFinish();
  COORD calculateGateExitPosition(COORD character_position) const;
  void renderCurrentRoom();

  GraphManager graph_manager;
  ConsoleRenderer renderer;
  Player player;
  MiniGame mini_game;
  int player_score = 0;
  bool game_finished = false;
};

}  // namespace graph_game

#endif  // GRAPH_GAME_GAME_H_
