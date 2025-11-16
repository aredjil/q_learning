#pragma once 
// The env of the agent
class Grid {
public:
  int size;
  std::vector<float> mesh;

  Grid(int n = 10) : size(n), mesh(n * n, -0.1f) {
    set_goal();
    // set_obstacles({12, 13, 14, 25});
  };
  ~Grid(){};
  float get_reward(int state) const { return this->mesh[state]; }

  bool is_terminal(int state) const { return this->mesh[state] == 1.0f; }
  // Function to print the mesh states
  void print_mesh() const {
    for (int i = 0; i < size; ++i) {
      for (int j = 0; j < size; ++j) {
        float val = mesh[i * size + j];
        if (val == -1.0f) {
          std::cout << "X "; // obstacle
        } else if(val == 1.0f){
          std::cout << val << " ";
        }else{
          std::cout << 0.0f << " ";

        }
      }
      std::cout << "\n";
    }
  }
  // Function to set the reward at the goal state
  void set_goal() {
    // Set the goal at the state (n,n)
    this->mesh[this->size * (this->size - 1) + (this->size - 1)] = 1.0f;
  }
  void set_obstacles(const std::vector<int> &obstacle_states) {
    for (int s : obstacle_states) {
      if (s >= 0 && s < size * size)
        this->mesh[s] = -1.0f; 
    }
  }
};