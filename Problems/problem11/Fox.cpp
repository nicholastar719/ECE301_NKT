#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

// Movement order: UP, UP, UP, LEFT (repeating)
static const Direction SEQUENCE[4] = {UP, UP, UP, LEFT};

Fox::Fox() : energy(7 * MOVE_ENERGY), step(0)
{
}

Fox::Fox(int e) : energy(e), step(0)
{
}

AgentType Fox::get_type() const
{
  return FOX;
}

int Fox::get_energy() const
{
  return energy;
}

void Fox::energize(int e)
{
  energy += e;
}

Direction Fox::action() const
{
  return SEQUENCE[step];
}

Direction Fox::next_action()
{
  step = (step + 1) % MOVES;
  return SEQUENCE[step];
}

bool Fox::can_act() const
{
  return energy > 0;
}

bool Fox::act()
{
  if (!can_act())
  {
    return false;
  }
  energy -= MOVE_ENERGY;
  if (energy < 0)
  {
    energy = 0; // after a meal the energy is not a multiple of 7
  }
  next_action();
  return true;
}