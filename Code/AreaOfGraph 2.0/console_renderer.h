#ifndef GRAPH_GAME_CONSOLE_RENDERER_H_
#define GRAPH_GAME_CONSOLE_RENDERER_H_

#include "formula.h"
#include "graph.h"

#include <windows.h>

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace graph_game {

class ConsoleRenderer {
 public:
  void clearPlayZone();
  void clearGameZone();
  void renderInterface();
  void renderAxes();
  void renderGraph(const Formula& formula, char symbol);
  void renderGraphMap(const std::map<std::pair<double, double>, std::string>&
                          rooms);
  void renderRooms(const Graph& graph);
  void printInformation(int y_offset, const std::string& text);
  void print(const std::string& symbol, COORD position);

  const std::vector<std::string>* objectAt(COORD position) const;
  void renderRoomObjects(const std::vector<std::string>& structures,
                         COORD difference_in_coordinates);

 private:
  void printPointIfVisible(double x, double y, char symbol);
  std::map<std::pair<short, short>, std::vector<std::string>> map_objects;
};

}  // namespace graph_game

#endif  // GRAPH_GAME_CONSOLE_RENDERER_H_
