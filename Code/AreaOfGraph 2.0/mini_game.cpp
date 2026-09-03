#include "mini_game.h"

#include <conio.h>

#include "console_renderer.h"

#include <chrono>
#include <cmath>
#include <format>

namespace graph_game {

MiniGame::MiniGame(ConsoleRenderer& renderer)
    : renderer(renderer), generator(std::random_device{}()) {}

std::string MiniGame::formatFormula(const Formula& formula, int graph_id) const {
  if (graph_id == 1) {
    return "y = " + std::format("{:.2f}", formula.c) + " * x ^ " +
           std::format("{:.2f}", formula.d) + " + " +
           std::format("{:.2f}", formula.e) + " * x + " +
           std::format("{:.2f}", formula.f);
  }

  return std::format("{:.2f}", formula.a) + " * y^" +
         std::format("{:.2f}", formula.b) + " = " +
         std::format("{:.2f}", formula.c) + " * x ^ " +
         std::format("{:.2f}", formula.d) + " + " +
         std::format("{:.2f}", formula.e) + " * x + " +
         std::format("{:.2f}", formula.f);
}

void MiniGame::changeCurrentValue(int direction, int column,
                                   std::vector<double>& values,
                                   std::vector<int>& positions,
                                   int graph_id) {
  const std::vector<double> a_c_e_values = {
      -4.0, -3.0, -2.0, -1.0, -0.5, -0.333333, -0.25, 0,
      0.25, 0.333333, 0.5, 1.0, 2.0, 3.0, 4.0};
  const std::vector<double> b_d_values = {
      -3, -2, -1, -0.5, 0, 0.5, 1, 2, 3};
  const std::vector<double> f_values = {
      -4, -3, -2, -1, 0, 1, 2, 3, 4};

  if (column == 0 or column == 2 or column == 4) {
    positions[column] += direction;
    if (positions[column] < 0) {
      positions[column] = static_cast<int>(a_c_e_values.size()) - 1;
    }
    if (positions[column] >= static_cast<int>(a_c_e_values.size())) {
      positions[column] = 0;
    }
    values[column] = a_c_e_values[positions[column]];
  } else if (column == 1 or column == 3) {
    positions[column] += direction;
    if (positions[column] < 0) {
      positions[column] = static_cast<int>(b_d_values.size()) - 1;
    }
    if (positions[column] >= static_cast<int>(b_d_values.size())) {
      positions[column] = 0;
    }
    values[column] = b_d_values[positions[column]];
  } else {
    positions[column] += direction;
    if (positions[column] < 0) {
      positions[column] = static_cast<int>(f_values.size()) - 1;
    }
    if (positions[column] >= static_cast<int>(f_values.size())) {
      positions[column] = 0;
    }
    values[column] = f_values[positions[column]];
  }

  if (graph_id == 1) {
    values[0] = 1;
    values[1] = 1;
  }
}

MiniGame::Result MiniGame::start(const Formula& target, int graph_id) {
    using Clock = std::chrono::steady_clock;
    const auto start_time = Clock::now();

    Formula player_formula;
    std::vector<double> target_values = {
        target.a, target.b, target.c, target.d, target.e, target.f };
    std::vector<double> player_values = { 1, 1, 0, 0, 0, 0 };
    std::vector<double> last_player_values = player_values;
    std::vector<int> positions = { 7, 4, 7, 4, 7, 4 };

    int current_column = graph_id == 1 ? 2 : 0;
    int iteration_counter = 0;

    renderer.clearPlayZone();
    renderer.renderAxes();
    renderer.renderGraph(target, '@');

    while (target_values != player_values) {
        if (iteration_counter > 20) {
            renderer.printInformation(1, "You can press '1' to pass.");
        }

        player_formula.a = player_values[0];
        player_formula.b = player_values[1];
        player_formula.c = player_values[2];
        player_formula.d = player_values[3];
        player_formula.e = player_values[4];
        player_formula.f = player_values[5];

        renderer.printInformation(0, formatFormula(player_formula, graph_id));

        std::string position_hint;
        if (current_column == 2) {
          position_hint = "    ";
        } else if (current_column == 3) {
          position_hint = "               ";
        } else if (current_column == 4) {
          position_hint = "                      ";
        } else {
          position_hint = "                                 ";
        }

        for (int i = 2; i < current_column + 1; ++i) {
          if (player_values[i] < 0) {
            position_hint += " ";
          }
        }
        position_hint += "____";

        renderer.printInformation(-1, "");
        renderer.printInformation(-1, position_hint);

        char key = _getch();

        if (key == 'd') {
          ++current_column;
          if (current_column > 5) {
            current_column = graph_id == 1 ? 2 : 0;
          }
        } else if (key == 'a') {
          if (graph_id == 1) {
            if (current_column > 2) {
              --current_column;
            } else {
              current_column = 5;
            }
          } else {
            --current_column;
            if (current_column < 0) {
              current_column = 5;
            }
          }
        } else if (key == 'w') {
          ++iteration_counter;
          changeCurrentValue(1, current_column, player_values, positions, graph_id);
          renderer.renderGraph(Formula{last_player_values[0], last_player_values[1],
                                       last_player_values[2], last_player_values[3],
                                       last_player_values[4], last_player_values[5]}, ' ');
          renderer.renderAxes();
          renderer.renderGraph(target, '@');
          renderer.renderGraph(Formula{player_values[0], player_values[1],
                                       player_values[2], player_values[3],
                                       player_values[4], player_values[5]}, '1');
          last_player_values = player_values;
        } else if (key == 's') {
          ++iteration_counter;
          changeCurrentValue(-1, current_column, player_values, positions, graph_id);
          renderer.renderGraph(Formula{last_player_values[0], last_player_values[1],
                                       last_player_values[2], last_player_values[3],
                                       last_player_values[4], last_player_values[5]}, ' ');
          renderer.renderAxes();
          renderer.renderGraph(target, '@');
          renderer.renderGraph(Formula{player_values[0], player_values[1],
                                       player_values[2], player_values[3],
                                       player_values[4], player_values[5]}, '1');
          last_player_values = player_values;
        } else if (key == '1') {
          score_for_last_game = 0;
          renderer.printInformation(0, "");
          renderer.printInformation(-1, "");
          renderer.printInformation(1, "");
          renderer.clearGameZone();
          return Result::kSkipped;
        }
      }

        player_formula.a = player_values[0];
        player_formula.b = player_values[1];
        player_formula.c = player_values[2];
        player_formula.d = player_values[3];
        player_formula.e = player_values[4];
        player_formula.f = player_values[5];

        const auto elapsed = Clock::now() - start_time;
        if (elapsed <= std::chrono::seconds(20)) {
            score_for_last_game = 50;
        }
        else if (elapsed <= std::chrono::seconds(50)) {
            score_for_last_game = 30;
        }
        else {
            score_for_last_game = 10;
        }

        renderer.printInformation(0, formatFormula(player_formula, graph_id));
        renderer.printInformation(1, "Right!");
        _getch();

        renderer.printInformation(0, "");
        renderer.printInformation(-1, "");
        renderer.printInformation(1, "");
        renderer.clearGameZone();

        return Result::kSolved;
    }
    int MiniGame::scoreForLastGame() const { return score_for_last_game; }
}  // namespace graph_game
