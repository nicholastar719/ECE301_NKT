#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

// Movement order: UP, LEFT (repeating)
static const Direction SEQUENCE[2] = {UP, LEFT};

Squirrel::Squirrel() : energy(4 * MOVE_ENERGY), step(0)
{
}

Squirrel::Squirrel(int e) : energy(e), step(0)
{
}

AgentType Squirrel::get_type() const
{
  return SQUL;
}

int Squirrel::get_energy() const
{
  return energy;
}

void Squirrel::energize(int e)
{
  energy += e; // unlike Acorn, no sun bonus
}

Direction Squirrel::action() const
{
  return SEQUENCE[step];
}

Direction Squirrel::next_action()
{
  step = (step + 1) % MOVES;
  return SEQUENCE[step];
}

bool Squirrel::can_act() const
{
  return energy > 0;
}

bool Squirrel::act()
{
  if (!can_act())
  {
    return false;
  }
  energy -= MOVE_ENERGY;
  if (energy < 0)
  {
    energy = 0; // never below 0 (e.g. 3 energy left)
  }
  next_action(); // advance the direction
  return true;
}