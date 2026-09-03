#ifndef GRAPH_GAME_PLAYER_H_
#define GRAPH_GAME_PLAYER_H_

#include <windows.h>

namespace graph_game {

class Player {
 public:
  explicit Player(COORD position);

  COORD position() const;
  void setPosition(COORD position);
  void moveUp();
  void moveDown();
  void moveLeft();
  void moveRight();

 private:
  COORD player_position;
};

}  // namespace graph_game

#endif  // GRAPH_GAME_PLAYER_H_
