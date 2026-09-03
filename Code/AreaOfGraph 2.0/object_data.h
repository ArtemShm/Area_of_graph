#ifndef GRAPH_GAME_OBJECT_DATA_H_
#define GRAPH_GAME_OBJECT_DATA_H_

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace graph_game {

using ObjectPosition = std::pair<int, int>;
using ObjectCells = std::map<ObjectPosition, std::vector<std::string>>;
using ObjectDefinitions = std::map<std::string, ObjectCells>;

extern const ObjectDefinitions kAllObjects;

}  // namespace graph_game

#endif  // GRAPH_GAME_OBJECT_DATA_H_
