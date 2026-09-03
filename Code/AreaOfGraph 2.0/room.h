#ifndef GRAPH_GAME_ROOM_H_
#define GRAPH_GAME_ROOM_H_

#include <windows.h>
#include <string>
#include <vector>

namespace graph_game {

class Room {
 public:
  Room() = default;
  Room(int id, COORD position, const std::vector<std::string>& objects);

  int id() const;
  COORD position() const;
  const std::vector<std::string>& objects() const;

  void addObject(const std::string& object_name);
  void removeObject(const std::string& object_name);
  void removeObjects(const std::vector<std::string>& object_names);

 private:
  int room_id = 0;
  COORD room_position = {0, 0};
  std::vector<std::string> object_names;
};

}  // namespace graph_game

#endif  // GRAPH_GAME_ROOM_H_
