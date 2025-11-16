#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

#include "./include/headers.hpp"
#include "./include/nlohmann/json.hpp"


// The code needs allot of cleaning and refactoring 

std::string get_current_datetime() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_c), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

struct episode_state {
  float reward;
  int episode;
  int steps;
  bool reached;
};

struct hyperparamets {
  float alpha;
  float gamma;
  float epsilon;
  int episodes;
  int grid_size;
};

using json = nlohmann::json;

int main() {
  float alpha = 0.1f;
  float gamma = 0.99f;
  float epsilon = 0.1f;

  const int grid_size = 100;
  const int n_states = grid_size * grid_size;
  const int n_actions = 4;
  const int episodes = 1000;
  Grid env(grid_size);

  for (int i = 0; i < env.size * env.size; i++) {
    env.mesh[i] = -0.5f;
  }
  std::vector<int> obstacles;
  std::mt19937 rng(42); // seed for reproducibility
  std::uniform_int_distribution<int> dist(0, env.size * env.size - 2);

  while (obstacles.size() < 100) { // add 20 obstacles
    int s = dist(rng);

    // skip start and goal
    if (s == 0 || s == env.size * env.size - 1)
      continue;

    // skip duplicates
    if (std::find(obstacles.begin(), obstacles.end(), s) != obstacles.end())
      continue;

    obstacles.push_back(s);
    env.mesh[s] = -1.0f; // mark obstacle
  }
  env.set_obstacles(obstacles);

  env.set_goal();

  Agent agent(0, grid_size);
  agent.env = env;

  Q_learning q(n_states, n_actions, alpha, gamma, epsilon);
  q.n_actions = n_actions;

  std::vector<episode_state> ql_stats;
  std::vector<int> last_episode_actions;
  for (int ep = 0; ep < episodes; ep++) {
    agent.state = 0;        // reset agent to start
    float total_reward = 0; // accumulated reward
    int steps = 0;
    episode_state ql_episode;

    while (!agent.env.is_terminal(agent.state)) {
      int s = agent.state;
      int a = q.choose_action(s);
      int s2 = agent.move(a);
      float r = agent.env.get_reward(s2);
      q.update(s, a, s2, r);
      agent.state = s2;
      //   std::cout << agent.state << " ";

      total_reward += r; // accumulate reward
      steps++;

      if (ep == episodes - 1) { // last episode
        last_episode_actions.push_back(a);
      }

      if (steps > 5000)
        break; // prevent infinite loops
    }
    ql_episode.episode = ep + 1;
    ql_episode.reward = total_reward;
    ql_episode.steps = steps;
    ql_episode.reached = agent.env.is_terminal(agent.state);
    ql_stats.push_back(ql_episode);
    std::cout << "Episode " << ep + 1 << " - Goal "
              << (agent.env.is_terminal(agent.state) ? "reached"
                                                     : "NOT reached")
              << ", Reward: " << total_reward << ", Steps: " << steps << "\n";
  }
  json j;

  // Add hyperparameters once

  // Add Q-learning stats
  for (auto &e : ql_stats) {
    j["Q_learning"].push_back({{"episode", e.episode},
                               {"reward", e.reward},
                               {"steps", e.steps},
                               {"reached", e.reached}});
  }
  j["mesh"] = env.mesh;
  j["experiment_datetime"] = get_current_datetime();
  j["last_episode_actions"] = last_episode_actions;
  j["hyperparameters"]["alpha"] = alpha;
  j["hyperparameters"]["gamma"] = gamma;
  j["hyperparameters"]["epsilon"] = epsilon;
  j["hyperparameters"]["episodes"] = episodes;
  j["hyperparameters"]["grid_size"] = grid_size;

  std::ofstream file("results.json");
  file << j.dump(4); // pretty print
  file.close();
  std::cout << "Q Learning complete.\n";

  SARSA sarsa(n_states, n_actions);
  sarsa.n_actions = n_actions;
  sarsa.alpha = alpha;
  sarsa.gamma = gamma;
  sarsa.epsilon = epsilon;

  std::vector<episode_state> sarsa_stats;
  std::vector<int> last_episode_actions_;
  for (int ep = 0; ep < episodes; ep++) {
    agent.state = 0;
    float total_reward = 0;
    int steps = 0;
    episode_state ep_state;

    int s = agent.state;
    int a = sarsa.choose_action(s);

    while (!agent.env.is_terminal(agent.state)) {
      int s2 = agent.move(a);
      float r = agent.env.get_reward(s2);
      int a2 = sarsa.choose_action(s2);

      // SARSA update
      sarsa.update(s, a, s2, a2, r);

      agent.state = s2;
      total_reward += r;
      steps++;

      if (ep == episodes - 1)
        last_episode_actions_.push_back(a);

      if (steps > 5000)
        break;

      // move to next state-action
      s = s2;
      a = a2;
    }

    ep_state.episode = ep + 1;
    ep_state.reward = total_reward;
    ep_state.steps = steps;
    ep_state.reached = agent.env.is_terminal(agent.state);
    sarsa_stats.push_back(ep_state);

    std::cout << "Episode " << ep + 1 << " - Goal "
              << (ep_state.reached ? "reached" : "NOT reached")
              << ", Reward: " << total_reward << ", Steps: " << steps << "\n";
  }

  // Save results to JSON
  json j_;
  for (auto &e : sarsa_stats) {
    j_["SARSA"].push_back({{"episode", e.episode},
                          {"reward", e.reward},
                          {"steps", e.steps},
                          {"reached", e.reached}});
  }
  j_["experiment_datetime"] = get_current_datetime();
  j_["last_episode_actions"] = last_episode_actions_;
  j_["mesh"] = env.mesh;
  j_["hyperparameters"]["alpha"] = alpha;
  j_["hyperparameters"]["gamma"] = gamma;
  j_["hyperparameters"]["epsilon"] = epsilon;
  j_["hyperparameters"]["episodes"] = episodes;
  j_["hyperparameters"]["grid_size"] = grid_size;

  std::ofstream file_("results_sarsa.json");
  file_ << j_.dump(4);
  file_.close();

  std::cout << "SARSA training complete.\n";
  return 0;
}
