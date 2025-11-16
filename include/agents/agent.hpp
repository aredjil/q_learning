#pragma once 
#include "../enviornements/grid.hpp"
// Agnet
class Agent {
public:
  Grid env;
  int state;
  int grid_size;
  // Actions that the agent can perform
  // up, right, down, left
  std::vector<int> actions = {0, 1, 2, 3};
  Agent(int init_state = 0, int grid_size=10) : state(init_state), env(grid_size){};
  ~Agent(){};
  int move(int a) {
    if (std::find(this->actions.begin(), this->actions.end(), a) ==
        this->actions.end()) {
      throw std::runtime_error("Invalid action");
    }
    int N = env.size;
    int row = state / N;
    int col = state % N;

    int new_row = row;
    int new_col = col;

    switch (a) {
    case 0:
      new_row = row - 1;
      break; // up
    case 1:
      new_col = col + 1;
      break; // right
    case 2:
      new_row = row + 1;
      break; // down
    case 3:
      new_col = col - 1;
      break; // left
    }

    // Check bounds – if out of grid, ignore movement
    if (new_row < 0 || new_row >= N || new_col < 0 || new_col >= N) {
      return state;
    }
    int new_state = new_row * N + new_col;
    if (env.mesh[new_state] == -1.0f)
      return 0; // if stepped on a cliff restart 
    return new_state;
  }
};
