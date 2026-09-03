#include "console_renderer.h"

#include "object_data.h"

#include <cmath>
#include <format>
#include <iostream>

namespace graph_game {

void ConsoleRenderer::clearPlayZone() {
  HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);

  for (const auto& map_object : map_objects) {
    COORD position = {
        static_cast<short>((map_object.first.first - 1) * 2),
        static_cast<short>(map_object.first.second - 1)};
    SetConsoleCursorPosition(console_handle, position);
    std::cout << " ";
  }

  map_objects.clear();
}

void ConsoleRenderer::clearGameZone() {
  HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD position;

  for (int x = 1; x < 102; ++x) {
    for (int y = 1; y < 38; ++y) {
      position.X = static_cast<short>(x);
      position.Y = static_cast<short>(y);
      SetConsoleCursorPosition(console_handle, position);
      std::cout << " ";
    }
  }
}

void ConsoleRenderer::renderInterface() {
  HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD position = {0, 0};

  for (int y = 0; y <= 42; ++y) {
    position.Y = static_cast<short>(y);

    for (int x = 0; x < 103; ++x) {
      if ((y == 0 || y == 38 || y == 42) && x % 2 == 0) {
        position.X = static_cast<short>(x);
        SetConsoleCursorPosition(console_handle, position);
        std::cout << "*";
      } else if (x == 0 || x == 102) {
        position.X = static_cast<short>(x);
        SetConsoleCursorPosition(console_handle, position);
        std::cout << "*";
      }
    }
  }
}

void ConsoleRenderer::renderAxes() {
  for (double x = 1.5; x < 51; x += 0.5) {
    print("-", {static_cast<short>(x), 19});
  }

  for (double y = 3; y < 39; ++y) {
    print("|", {27, static_cast<short>(y)});
  }

  print("x", {52, 19});
  print("y", {27, 2});
  print(">", {51, 19});
  print("^", {27, 3});
}

void ConsoleRenderer::print(const std::string& symbol, COORD position) {
  HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);

  if (position.X > 0 && position.Y > 0 && position.X < 53 &&
      position.Y < 44) {
    COORD console_position = {
        static_cast<short>((position.X - 1) * 2),
        static_cast<short>(position.Y - 1)};
    SetConsoleCursorPosition(console_handle, console_position);
    std::cout << symbol;
  }
}

void ConsoleRenderer::printPointIfVisible(double x, double y, char symbol) {
  if (y < 17.0 && y > -19.0) {
    int screen_x = static_cast<int>(std::round(x)) + 27;
    int screen_y = 19 - static_cast<int>(std::round(y));

    if (screen_x >= 1 && screen_x <= 53 && screen_y >= 1 && screen_y <= 44) {
      print(std::string(1, symbol),
            {static_cast<short>(screen_x), static_cast<short>(screen_y)});
    }
  }
}

void ConsoleRenderer::renderGraph(const Formula& formula, char symbol) {
  constexpr double kXStart = -25.0;
  constexpr double kXEnd = 24.0;
  constexpr double kStep = 0.05;

  for (double x = kXStart; x <= kXEnd; x += kStep) {
    double numerator = formula.c * std::pow(x, formula.d) + formula.e * x +
                       formula.f;

    if (formula.b == 0 || formula.a == 0) {
      continue;
    }

    double y;

    if (std::fabs(formula.b - 2.0) < 1e-6 ||
        std::fabs(formula.b - 4.0) < 1e-6) {
      double root_value = std::fabs(numerator / formula.a);

      if (root_value >= 0) {
        y = std::pow(root_value, 1.0 / formula.b);
        printPointIfVisible(x, y, symbol);
        printPointIfVisible(x, -y, symbol);
        continue;
      }
    }

    if (numerator / formula.a < 0 && std::floor(formula.b) != formula.b) {
      continue;
    }

    y = std::pow(numerator / formula.a, 1.0 / formula.b);
    printPointIfVisible(x, y, symbol);
  }

  print("O", {27, 19});
}

void ConsoleRenderer::renderGraphMap(
    const std::map<std::pair<double, double>, std::string>& rooms) {
  renderAxes();

  for (const auto& room_data : rooms) {
    double x = 27 + room_data.first.first;
    double y = 19 - room_data.first.second;
    print(room_data.second,
          {static_cast<short>(x), static_cast<short>(y)});
  }
}

void ConsoleRenderer::renderRooms(const Graph& graph) {
  const Room* current_room = graph.currentRoom();
  if (!current_room) {
    return;
  }

  COORD current_position = current_room->position();

  for (const auto& [room_id, room] : graph.rooms()) {
    COORD room_position = room.position();
    COORD difference = {
        static_cast<short>((room_position.X - current_position.X) * 13),
        static_cast<short>((room_position.Y - current_position.Y) * 13)};

    if (std::abs(difference.Y) < 29 && std::abs(difference.X) < 29) {
      renderRoomObjects(room.objects(), difference);
    }
  }

  renderRoomObjects(current_room->objects(), {0, 0});
}

void ConsoleRenderer::renderRoomObjects(
    const std::vector<std::string>& structures,
    COORD difference_in_coordinates) {
  for (const std::string& structure_name : structures) {
    auto object_it = kAllObjects.find(structure_name);
    if (object_it == kAllObjects.end()) {
      continue;
    }

    for (const auto& [position, data] : object_it->second) {
      COORD element_position = {
          static_cast<short>(position.first + difference_in_coordinates.X),
          static_cast<short>(position.second - difference_in_coordinates.Y)};

      if (element_position.X < 52 && element_position.X > 1 &&
          element_position.Y < 39 && element_position.Y > 1) {
        print(data[0], element_position);
        map_objects[{element_position.X, element_position.Y}] = data;
      }
    }
  }
}

void ConsoleRenderer::printInformation(int y_offset,
                                       const std::string& text) {
  for (int x = 2; x < 51; ++x) {
    print(" ", {static_cast<short>(x),
                static_cast<short>(41 + y_offset)});
  }

  int pos_x = 2;
  constexpr int kPosY = 41;

  for (char character : text) {
    ++pos_x;
    print(std::string(1, character),
          {static_cast<short>(pos_x),
           static_cast<short>(kPosY + y_offset)});
  }
}

const std::vector<std::string>* ConsoleRenderer::objectAt(
    COORD position) const {
  auto it = map_objects.find({position.X, position.Y});
  if (it == map_objects.end()) {
    return nullptr;
  }
  return &it->second;
}

}  // namespace graph_game
