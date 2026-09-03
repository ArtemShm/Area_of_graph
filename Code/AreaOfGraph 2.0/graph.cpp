#include "graph.h"

namespace graph_game {

namespace {

const std::vector<std::string> kBarrierNames = {
    "barrier_Left", "barrier_Right", "barrier_Top", "barrier_Bottom",
    "barrier_Top_Right", "barrier_Top_Left", "barrier_Bottom_Right",
    "barrier_Bottom_Left"};

const std::vector<std::string> kFormulaNames = {
    "formula_Left", "formula_Right", "formula_Top", "formula_Bottom",
    "formula_Top_Right", "formula_Top_Left", "formula_Bottom_Right",
    "formula_Bottom_Left"};

}  // namespace

Graph::Graph(int id) : graph_id(id) {}

int Graph::id() const { return graph_id; }

void Graph::addRoom(int room_id, COORD position,
                    const std::vector<std::string>& objects) {
  room_map[room_id] = Room(room_id, position, objects);
}

Room* Graph::getRoom(int room_id) {
  auto it = room_map.find(room_id);
  return it == room_map.end() ? nullptr : &it->second;
}

const Room* Graph::getRoom(int room_id) const {
  auto it = room_map.find(room_id);
  return it == room_map.end() ? nullptr : &it->second;
}

Room* Graph::currentRoom() { return getRoom(current_room_id); }

const Room* Graph::currentRoom() const { return getRoom(current_room_id); }

bool Graph::setCurrentRoom(int room_id) {
  if (!getRoom(room_id)) {
    return false;
  }
  current_room_id = room_id;
  return true;
}

bool Graph::moveToNextRoom() {
  return setCurrentRoom(current_room_id + 1);
}

bool Graph::moveToPreviousRoom() {
  return setCurrentRoom(current_room_id - 1);
}

int Graph::currentRoomId() const { return current_room_id; }

void Graph::setFormula(int room_id, const Formula& formula) {
  formulas[room_id] = formula;
}

const Formula* Graph::currentFormula() const {
  auto it = formulas.find(current_room_id);
  return it == formulas.end() ? nullptr : &it->second;
}

int Graph::formulasSize() const { return static_cast<int>(formulas.size()); }

void Graph::deleteBarriersFromCurrentRoom() {
  Room* room = currentRoom();
  if (room) {
    room->removeObjects(kBarrierNames);
  }
}

void Graph::deleteFormulasFromCurrentRoom() {
  Room* room = currentRoom();
  if (room) {
    room->removeObjects(kFormulaNames);
  }
}

const std::map<int, Room>& Graph::rooms() const { return room_map; }

}  // namespace graph_game
