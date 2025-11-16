#pragma once 
#include "./rl_algorithm.hpp"
class SARSA: public RLAlgorithm {
public:
    float alpha = 0.1f;
    float gamma = 0.99f;
    float epsilon = 0.1f;
    std::vector<float> Q;
    int n_actions;

    SARSA(int n_states, int n_actions_)
        : Q(n_states * n_actions_, 0.0f), n_actions(n_actions_) {}

    int choose_action(int state) override{
        float r = static_cast<float>(rand()) / RAND_MAX;
        if (r < epsilon) {
            return rand() % n_actions; // explore
        }

        int best_a = 0;
        float best_q = Q[state * n_actions + 0];
        for (int a = 1; a < n_actions; a++) {
            float q_val = Q[state * n_actions + a];
            if (q_val > best_q) {
                best_q = q_val;
                best_a = a;
            }
        }
        return best_a;
    }

    void update(int s, int a, int s2, int a2, float r) override{
        int idx = s * n_actions + a;
        Q[idx] += alpha * (r + gamma * Q[s2 * n_actions + a2] - Q[idx]);
    }
};