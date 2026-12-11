#ifndef FOX_HPP
#define FOX_HPP

#include "Agent.hpp"

class Fox : public Agent
{
private:
  int energy;
  int step; // position in the movement sequence UP, UP, UP, LEFT

public:
  static const int MOVES;
  static const int MOVE_ENERGY;
  Fox();
  Fox(int e);
  AgentType get_type() const;
  int get_energy() const;
  void energize(int e);
  Direction action() const;
  Direction next_action();
  bool can_act() const;
  bool act();
};

#endif