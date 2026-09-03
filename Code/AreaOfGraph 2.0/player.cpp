#include "player.h"

namespace graph_game {

Player::Player(COORD position) : player_position(position) {}

COORD Player::position() const { return player_position; }

void Player::setPosition(COORD new_position) { player_position = new_position; }

void Player::moveUp() { --player_position.Y; }

void Player::moveDown() { ++player_position.Y; }

void Player::moveLeft() { --player_position.X; }

void Player::moveRight() { ++player_position.X; }

}  // namespace graph_game
