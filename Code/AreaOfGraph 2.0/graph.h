#ifndef GRAPH_GAME_GRAPH_H_
#define GRAPH_GAME_GRAPH_H_

#include "formula.h"
#include "room.h"

#include <map>
#include <vector>

namespace graph_game {

class Graph {
 public:
  explicit Graph(int id);

  int id() const;

  void addRoom(int room_id, COORD position,
               const std::vector<std::string>& objects);
  Room* getRoom(int room_id);
  const Room* getRoom(int room_id) const;

  Room* currentRoom();
  const Room* currentRoom() const;
  bool setCurrentRoom(int room_id);
  bool moveToNextRoom();
  bool moveToPreviousRoom();
  int currentRoomId() const;

  void setFormula(int room_id, const Formula& formula);
  const Formula* currentFormula() const;

  int formulasSize() const;

  void deleteBarriersFromCurrentRoom();
  void deleteFormulasFromCurrentRoom();

  const std::map<int, Room>& rooms() const;

 private:
  int graph_id;
  int current_room_id = 1;
  std::map<int, Room> room_map;
  std::map<int, Formula> formulas;
};

}  // namespace graph_game

#endif  // GRAPH_GAME_GRAPH_H_
