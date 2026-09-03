#ifndef GRAPH_GAME_GRAPH_MANAGER_H_
#define GRAPH_GAME_GRAPH_MANAGER_H_

#include "graph.h"

#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace graph_game {

class ConsoleRenderer;

class GraphManager {
 public:
  GraphManager();

  void generateGraph1();
  void generateGraph2();

  Graph& currentGraph();
  const Graph& currentGraph() const;

  int currentGraphId() const;
  void setCurrentGraph(int graph_id);

  bool nextRoom();
  bool previousRoom();
  bool setCurrentRoom(int room_id);
  int currentRoomId() const;

  void deleteCurrentRoomBarriers();
  void deleteCurrentRoomFormulas();

  const std::map<std::pair<double, double>, std::string>& mapRooms() const;

 private:
  void addFormula(int room_id);
  void addFormulaGraph1(int room_id);
  void addFormulaGraph2(int room_id);

  Graph graph_1;
  Graph graph_2;
  int current_graph_id = 1;

  std::map<std::pair<double, double>, std::string> map_rooms;

  std::mt19937 generator;

  const std::vector<double> b_d_values = {
      -3, -2, -1, -0.5, 0.5, 1, 2, 3};
  const std::vector<double> a_c_e_values = {
      0.25, 0.333333, 0.5, 1.0, 2.0, 3.0, 4.0,
      -0.25, -0.333333, -0.5, -1.0, -2.0, -3.0, -4.0};
  const std::vector<double> f_values = {
      4, 3, 2, 1, 0, -1, -2, -3, -4};
};

}  // namespace graph_game

#endif  // GRAPH_GAME_GRAPH_MANAGER_H_
