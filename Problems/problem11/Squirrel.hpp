#ifndef SQUIRREL_HPP
#define SQUIRREL_HPP

#include "Agent.hpp"

class Squirrel : public Agent
{
private:
  int energy;
  int step; // position in the movement sequence UP, LEFT

public:
  static const int MOVES;
  static const int MOVE_ENERGY;

  Squirrel();
  Squirrel(int e);
  AgentType get_type() const;
  int get_energy() const;
  void energize(int e);
  Direction action() const;
  Direction next_action();
  bool can_act() const;
  bool act();
};

#endif