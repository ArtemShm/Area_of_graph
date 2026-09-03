#include "room.h"

#include <algorithm>

namespace graph_game {

Room::Room(int id, COORD position, const std::vector<std::string>& objects)
    : room_id(id), room_position(position), object_names(objects) {}

int Room::id() const { return room_id; }

COORD Room::position() const { return room_position; }

const std::vector<std::string>& Room::objects() const { return object_names; }

void Room::addObject(const std::string& object_name) {
  object_names.push_back(object_name);
}

void Room::removeObject(const std::string& object_name) {
  auto it = std::find(object_names.begin(), object_names.end(), object_name);
  if (it != object_names.end()) {
    object_names.erase(it);
  }
}

void Room::removeObjects(const std::vector<std::string>& object_names) {
  for (const std::string& object_name : object_names) {
    removeObject(object_name);
  }
}

}  // namespace graph_game
