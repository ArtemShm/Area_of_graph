#include "graph_manager.h"

#include <cmath>
#include <iostream>

namespace graph_game {

namespace {

const std::map<std::pair<int, int>, std::pair<std::string, int>>
    kGateNextPositionList = {
        {{1, 1}, {"Gate_Top_Right_Next", 1}},
        {{1, 0}, {"Gate_Right_Next", 2}},
        {{1, -1}, {"Gate_Bottom_Right_Next", 3}},
        {{0, -1}, {"Gate_Bottom_Next", 4}},
        {{-1, -1}, {"Gate_Bottom_Left_Next", 5}},
        {{-1, 0}, {"Gate_Left_Next", 6}},
        {{-1, 1}, {"Gate_Top_Left_Next", 7}},
        {{0, 1}, {"Gate_Top_Next", 8}}};

const std::map<std::pair<int, int>, std::pair<std::string, int>>
    kGatePreviousPositionList = {
        {{1, 1}, {"Gate_Top_Right_Prev", 1}},
        {{1, 0}, {"Gate_Right_Prev", 2}},
        {{1, -1}, {"Gate_Bottom_Right_Prev", 3}},
        {{0, -1}, {"Gate_Bottom_Prev", 4}},
        {{-1, -1}, {"Gate_Bottom_Left_Prev", 5}},
        {{-1, 0}, {"Gate_Left_Prev", 6}},
        {{-1, 1}, {"Gate_Top_Left_Prev", 7}},
        {{0, 1}, {"Gate_Top_Prev", 8}}};

const std::map<int, std::vector<std::string>> kFormulaPositionList = {
    {1, {"formula_Top_Right", "barrier_Top_Right"}},
    {2, {"formula_Right", "barrier_Right"}},
    {3, {"formula_Bottom_Right", "barrier_Bottom_Right"}},
    {4, {"formula_Bottom", "barrier_Bottom"}},
    {5, {"formula_Bottom_Left", "barrier_Bottom_Left"}},
    {6, {"formula_Left", "barrier_Left"}},
    {7, {"formula_Top_Left", "barrier_Top_Left"}},
    {8, {"formula_Top", "barrier_Top"}}};

double roundTheNumber(double value) {
  if (std::ceil(value) - value == 0.5) {
    return std::floor(value);
  }
  return std::round(value);
}

}  // namespace

GraphManager::GraphManager() : graph_1(1), graph_2(2), generator(std::random_device{}()) {}

void GraphManager::generateGraph1() {
  current_graph_id = 1;
  map_rooms.clear();

  std::vector<std::string> room_objects;
  std::uniform_int_distribution<> e_distribution(0,
                                                  a_c_e_values.size() - 1);
  std::uniform_int_distribution<> f_distribution(0, f_values.size() - 1);

  double a = a_c_e_values[e_distribution(generator)];
  double b = f_values[f_distribution(generator)];
  bool x_changes_less_than_y = a < 1 && a > -1;

  double y = 0;
  double x = (y - b) / a;
  double next_x = 100;
  double next_y = 100;
  double prev_x = 0;
  double prev_y = 0;

  std::cout << "This is your graph." << std::endl
            << std::endl
            << "Press 1 to continue.";

  bool formula_in_previous_room = false;
  std::uniform_int_distribution<int> formulas_in_room(0, 1);
  std::uniform_int_distribution<int> current_formula(0, 5);

  for (int room_id = 9; room_id > 0; --room_id) {
    room_objects = {
        "Wall_Top", "Wall_Left", "Wall_Bottom", "Wall_Right"};

    if (x_changes_less_than_y) {
      prev_x = x - 1;
      prev_y = prev_x * a + b;
    } else {
      prev_y = y - a / std::abs(a);
      prev_x = (prev_y - b) / a;
    }

    COORD next_difference = {
        static_cast<short>(roundTheNumber(next_x) - roundTheNumber(x)),
        static_cast<short>(roundTheNumber(next_y) - roundTheNumber(y))};
    COORD previous_difference = {
        static_cast<short>(roundTheNumber(prev_x) - roundTheNumber(x)),
        static_cast<short>(roundTheNumber(prev_y) - roundTheNumber(y))};

    auto next_gate_it = kGateNextPositionList.find(
        {next_difference.X, next_difference.Y});
    auto previous_gate_it = kGatePreviousPositionList.find(
        {previous_difference.X, previous_difference.Y});

    if (room_id != 9 && next_gate_it != kGateNextPositionList.end()) {
      room_objects.push_back(next_gate_it->second.first);
    }

    if (room_id != 1 &&
        previous_gate_it != kGatePreviousPositionList.end()) {
      room_objects.push_back(previous_gate_it->second.first);
    }

    if (room_id != 1 && room_id != 9 &&
        next_gate_it != kGateNextPositionList.end() &&
        previous_gate_it != kGatePreviousPositionList.end()) {
      std::vector<std::string> formulas_list;

      for (const auto& [position_id, object_names] : kFormulaPositionList) {
        if (position_id != next_gate_it->second.second &&
            position_id != previous_gate_it->second.second) {
          formulas_list.push_back(object_names[0]);
          formulas_list.push_back(object_names[1]);
        }
      }

      if (room_id % 2 == 0) {
        if (formulas_in_room(generator) == 1) {
          formula_in_previous_room = true;
          int selection = current_formula(generator);
          room_objects.push_back(formulas_list[selection * 2]);
          room_objects.push_back(formulas_list[selection * 2 + 1]);
          addFormula(room_id);
        } else {
          formula_in_previous_room = false;
        }
      } else if (!formula_in_previous_room) {
        int selection = current_formula(generator);
        room_objects.push_back(formulas_list[selection * 2]);
        room_objects.push_back(formulas_list[selection * 2 + 1]);
        addFormula(room_id);
      }
    } else if (room_id == 9) {
      room_objects.push_back("finish_point");
    }

    COORD position = {
        static_cast<short>(roundTheNumber(x)),
        static_cast<short>(roundTheNumber(y))};

    graph_1.addRoom(room_id, position, room_objects);
    map_rooms[{roundTheNumber(x), roundTheNumber(y)}] = "1";

    next_x = x;
    next_y = y;
    x = prev_x;
    y = prev_y;
  }
}

void GraphManager::generateGraph2() {
  // Граф 2 пока не имеет собственной генерации, как и в исходной версии.
}

Graph& GraphManager::currentGraph() {
  return current_graph_id == 1 ? graph_1 : graph_2;
}

const Graph& GraphManager::currentGraph() const {
  return current_graph_id == 1 ? graph_1 : graph_2;
}

int GraphManager::currentGraphId() const { return current_graph_id; }

void GraphManager::setCurrentGraph(int graph_id) {
  if (graph_id == 1 || graph_id == 2) {
    current_graph_id = graph_id;
  }
}

bool GraphManager::nextRoom() {
  return currentGraph().moveToNextRoom();
}

bool GraphManager::previousRoom() {
  return currentGraph().moveToPreviousRoom();
}

bool GraphManager::setCurrentRoom(int room_id) {
  return currentGraph().setCurrentRoom(room_id);
}

int GraphManager::currentRoomId() const {
  return currentGraph().currentRoomId();
}

void GraphManager::deleteCurrentRoomBarriers() {
  currentGraph().deleteBarriersFromCurrentRoom();
}

void GraphManager::deleteCurrentRoomFormulas() {
  currentGraph().deleteFormulasFromCurrentRoom();
}

const std::map<std::pair<double, double>, std::string>&
GraphManager::mapRooms() const {
  return map_rooms;
}

void GraphManager::addFormulaGraph1(int room_id) {
  std::uniform_int_distribution<> a_c_e_distribution(
      0, a_c_e_values.size() - 1);
  std::uniform_int_distribution<> f_distribution(0, f_values.size() - 1);
  std::uniform_int_distribution<> b_d_distribution(0, b_d_values.size() - 1);

  if (graph_1.formulasSize() >= 2) {
    double e = a_c_e_values[a_c_e_distribution(generator)];
    double f = f_values[f_distribution(generator)];

    graph_1.setFormula(room_id, {1, 1, 0, 0, e, f, 0, 0, 0});
  }

  if (graph_1.formulasSize() < 2) {
    double c = a_c_e_values[a_c_e_distribution(generator)];
    double d = b_d_values[b_d_distribution(generator)];
    double e = a_c_e_values[a_c_e_distribution(generator)];
    double f = f_values[f_distribution(generator)];

    graph_1.setFormula(room_id, {1, 1, c, d, e, f, 0, 0, 0});
  }
}

void GraphManager::addFormulaGraph2(int room_id) {
  (void)room_id;
}

void GraphManager::addFormula(int room_id) {
  switch (current_graph_id) {
    case 1:
      addFormulaGraph1(room_id);
      break;
    case 2:
      addFormulaGraph2(room_id);
      break;
    default:
      break;
  }
}

}  // namespace graph_game
