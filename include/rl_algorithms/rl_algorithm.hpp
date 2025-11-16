#pragma once 
class RLAlgorithm {
public:
    virtual int choose_action(int state) = 0;                     // choose next action
    virtual void update(int s, int a, int s2, int a2, float r) {} // update (a2 optional)
    virtual ~RLAlgorithm() {}
};