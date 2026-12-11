#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

// The growth order is not the enum order (LEFT, RIGHT, UP, DOWN),
// so the sequence is stored separately.
static const Direction SEQUENCE[4] = {LEFT, UP, RIGHT, DOWN};

Acorn::Acorn() : energy(PHOTO_ENERGY), step(0)
{
}

Acorn::Acorn(int e) : energy(e), step(0)
{
}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return energy;
}

void Acorn::energize(int e)
{
    energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    return SEQUENCE[step];
}

Direction Acorn::next_action()
{
    step = (step + 1) % MOVES;
    return SEQUENCE[step];
}

bool Acorn::can_act() const
{
    return energy >= GROW_ENERGY;
}

bool Acorn::act()
{
    if (!can_act())
    {
        return false;
    }
    energy -= GROW_ENERGY;
    next_action(); // reuse: advances the growth direction
    return true;
}