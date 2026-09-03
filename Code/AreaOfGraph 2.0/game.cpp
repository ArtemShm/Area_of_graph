#include "game.h"

#include "console_renderer.h"

#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <string>

namespace graph_game {

namespace {

const COORD kCentralPosition = {26, 21};

}  // namespace

Game::Game()
    : graph_manager(), renderer(), player({26, 20}), mini_game(renderer) {}

void Game::waitForStart() {
  std::cout << "Press -1- to start" << std::endl;

  while (true) {
    char key = _getch();
    if (key == '1') {
      break;
    }
    std::cout << "You press: " << key << std::endl;
  }
}

void Game::initialize() {
  system("cls");

  graph_manager.generateGraph1();

  renderer.renderGraphMap(graph_manager.mapRooms());

  _getch();
  system("cls");

  graph_manager.setCurrentRoom(1);
  renderCurrentRoom();
  renderer.renderInterface();
}

void Game::run() {
  waitForStart();
  initialize();
  gameLoop();
}

void Game::gameLoop() {
    renderer.print("0", player.position());
  while (!game_finished) {
    char key = _getch();
    processInput(key);
  }
}

void Game::processInput(char key) {
  COORD next_position = player.position();

  switch (key) {
    case 'w':
      --next_position.Y;
      break;
    case 'a':
      --next_position.X;
      break;
    case 's':
      ++next_position.Y;
      break;
    case 'd':
      ++next_position.X;
      break;
    default:
      return;
  }

  handleObject(next_position);
}

void Game::handleObject(COORD next_position) {
  const std::vector<std::string>* object_data = renderer.objectAt(next_position);

  if (object_data == nullptr) {
    renderer.print(" ", player.position());
    renderer.print("0", next_position);
    player.setPosition(next_position);
    return;
  }

  if (object_data->empty()) {
    return;
  }

  if ((*object_data)[0] == "#") {
    handleGate(next_position, *object_data);
  } else if ((*object_data)[0] == "!") {
    handleBarrier();
  } else if ((*object_data)[0] == "?") {
    handleFormula();
  } else if ((*object_data)[0] == "F") {
    handleFinish();
  }
}

COORD Game::calculateGateExitPosition(COORD character_position) const {
  COORD result = character_position;
  if (character_position.X == 26 or character_position.X == 27) {
    result.Y = static_cast<short>(kCentralPosition.Y - (character_position.Y - kCentralPosition.Y) - 1);
  } else if (character_position.Y == 21 or character_position.Y == 20) {
    result.X = static_cast<short>(kCentralPosition.X - (character_position.X - kCentralPosition.X) + 1);
  } else {
    result.X = static_cast<short>(
        kCentralPosition.X + kCentralPosition.X + 1 - character_position.X);
    result.Y = static_cast<short>(
        kCentralPosition.Y + kCentralPosition.Y - 1 - character_position.Y);
  }
  return result;
}

void Game::handleGate(COORD next_position,
                      const std::vector<std::string>& object_data) {
  renderer.print(" ", player.position());

  COORD exit_position = calculateGateExitPosition(player.position());
  player.setPosition(exit_position);
  renderer.print("0", exit_position);
  if (object_data.size() > 1 and object_data[1] == "Gate_Next") {
    if (graph_manager.nextRoom()) {
      renderer.clearPlayZone();
      renderCurrentRoom();
      renderer.print("0", player.position());
    }
  } else if (graph_manager.previousRoom()) {
    renderer.clearPlayZone();
    renderCurrentRoom();
    renderer.print("0", player.position());
  }
}

void Game::handleBarrier() {
  renderer.print(" ", player.position());

  const Formula* formula = graph_manager.currentGraph().currentFormula();
  if (!formula) {
    return;
  }

  MiniGame::Result result =
      mini_game.start(*formula, graph_manager.currentGraphId());

  if (result == MiniGame::Result::kSolved) {
    player_score += mini_game.scoreForLastGame();
    graph_manager.deleteCurrentRoomBarriers();
  }

  renderCurrentRoom();
  renderer.print("0", player.position());
}

void Game::handleFormula() {
  renderer.printInformation(
      -1, "Your score is " + std::to_string(player_score) + ".");
  graph_manager.deleteCurrentRoomFormulas();
  renderer.clearPlayZone();
  renderCurrentRoom();
}

void Game::handleFinish() {
  const std::string score_output =
      "Your final score is " + std::to_string(player_score) + ".";

  renderer.clearPlayZone();

  if (player_score > 50) {
    renderer.print(
        "0     0    00000    0     0      0     0   0   00    0", {12, 12});
    renderer.print(
        " 0   0    0     0   0     0      0     0   _   0 0   0", {12, 13});
    renderer.print(
        "   0      0     0   0     0      0  0  0   0   0  0  0", {12, 14});
    renderer.print(
        "   0      0     0   0     0       0 0 0    0   0   0 0", {12, 15});
    renderer.print(
        "   0       00000     00000         0 0     0   0    00", {12, 16});
    renderer.printInformation(-1, score_output);
  } else {
    renderer.print(
        "0     0    00000    0     0      0         00000    00000   000000 ",
        {10, 12});
    renderer.print(
        " 0   0    0     0   0     0      0        0     0  0        0      ",
        {10, 13});
    renderer.print(
        "   0      0     0   0     0      0        0     0   00000   000000 ",
        {10, 14});
    renderer.print(
        "   0      0     0   0     0      0        0     0        0  0      ",
        {10, 15});
    renderer.print(
        "   0       00000     00000       000000    00000   000000   000000 ",
        {10, 16});
    renderer.printInformation(-1, score_output);
    renderer.printInformation(0, "Too bad...");
  }

  renderer.printInformation(1, "(press any button to end the game)");
  _getch();
  game_finished = true;
}

void Game::renderCurrentRoom() {
  renderer.renderRooms(graph_manager.currentGraph());
}

}  // namespace graph_game
