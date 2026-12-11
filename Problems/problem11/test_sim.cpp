#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include <stdexcept>
#include <sstream>
#include <string>

#include "Agent.hpp"
#include "Acorn.hpp"
#include "Squirrel.hpp"
#include "Fox.hpp"
#include "Grid.hpp"
#include "Simulator.hpp"

// Returns the cell's text from export_trace: "." if empty, else A/S/F plus energy, e.g. "S35".
// steps = 0 prints the current state without advancing the simulation.
static std::string cell_text(Simulator &si, Location loc)
{
  std::ostringstream out;
  si.export_trace(out, 0);
  std::istringstream in(out.str());
  std::string line;
  while (std::getline(in, line))
  {
    std::istringstream fields(line);
    std::string tag, row;
    std::getline(fields, tag, '\t');
    if (tag != "ROW")
    {
      continue;
    }
    std::getline(fields, row, '\t');
    if (std::stoi(row) != loc.row)
    {
      continue;
    }
    std::string cell;
    for (int c = 0; c <= loc.col; c++)
    {
      std::getline(fields, cell, '\t');
    }
    return cell;
  }
  return "";
}

// Provided test cases, in the order of the milestones: each group passes once that step is done.

// Milestone 1: Grid template
TEST_CASE("Simulator: Test Grid with ints", "[simulator]")
{
  Grid<int> g;
  REQUIRE(g.get_size() == Grid<int>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<int>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<int>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  Location loc{5, 7};
  g.set_cell(loc, new int(5));
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(*g.get_cell(loc) == 5);
}

TEST_CASE("Simulator: Test Grid with Agents", "[simulator]")
{
  Grid<Agent> g;
  REQUIRE(g.get_size() == Grid<Agent>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<Agent>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<Agent>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test get out of bounds
  REQUIRE_THROWS_AS(g.get_cell(Location{Grid<Agent>::DEFAULT_SIZE, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.get_cell(Location{0, Grid<Agent>::DEFAULT_SIZE}), std::out_of_range);

  // test size constructor
  int size = 20;
  Grid<Agent> g2(size);
  REQUIRE(g2.get_size() == size);
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);
  // test get out of bounds
  REQUIRE_THROWS_AS(g2.get_cell(Location{size, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g2.get_cell(Location{0, size}), std::out_of_range);

  // test set_cell
  Acorn *f = new Acorn();
  Location loc{10, 15};
  g2.set_cell(loc, f);
  REQUIRE(g2.get_cell(loc) == f);

  // test set out of bounds
  REQUIRE_THROWS_AS(g2.set_cell(Location{size, 0}, f), std::out_of_range);
  REQUIRE_THROWS_AS(g2.set_cell(Location{0, size}, f), std::out_of_range);

  // test move
  Location mov{11, 15};
  REQUIRE(g2.move(loc, mov));
  REQUIRE(g2.get_cell(mov) == f);
  // place a new agent at the "from" location, test that it can't move onto f
  Acorn *f2 = new Acorn();
  g2.set_cell(loc, f2);
  REQUIRE_FALSE(g2.move(loc, mov));

  // test clear
  g2.clear();
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test resize
  int new_size = 30;
  g2.resize(new_size);
  for (int r = 0; r < new_size; r++)
  {
    for (int c = 0; c < new_size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // Agents are deleted by clear() and resize().
}

// Milestone 1: Simulator construction (needs only Grid<Agent> simgrid)
TEST_CASE("Simulator: Test Simulator construction", "[simulator]")
{
  // default construction
  Simulator si;
  REQUIRE(si.size() == Grid<Agent>::DEFAULT_SIZE);

  // invalid size should throw due to grid
  REQUIRE_THROWS_AS(Simulator(-1), std::invalid_argument);
}

// Milestone 2, Step 2a: Acorn class
TEST_CASE("Simulator: Test Acorn energy", "[simulator]")
{
  Acorn a;
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY);
  REQUIRE_FALSE(a.can_act());

  a.energize(0);
  REQUIRE(a.get_energy() == 2 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 3 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 4 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 5 * Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn energy constructor", "[simulator]")
{

  int start = 5 * Acorn::PHOTO_ENERGY;
  Acorn a(start);
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == start);
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.act());
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  a.energize(0);
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY + Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn actions", "[simulator]")
{
  Acorn a;
  a.energize(4 * Acorn::GROW_ENERGY);
  // test actions
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == LEFT);

  // test next_action
  REQUIRE(a.next_action() == UP);
  REQUIRE(a.action() == UP);
  REQUIRE(a.next_action() == RIGHT);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.next_action() == DOWN);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.next_action() == LEFT);
  REQUIRE(a.action() == LEFT);
}

// Milestone 2, Step 2b: Simulator with Acorns
TEST_CASE("Simulator: Test Simulator set Acorn", "[simulator]")
{
  Simulator si;
  // test done state, should be done if empty
  REQUIRE(si.done());

  // add acorn
  Location acorn_loc = Location{1, 1};
  REQUIRE(si.set(acorn_loc, ACORN));
  REQUIRE(si.get_type(acorn_loc) == ACORN);

  // cannot stack agents
  REQUIRE_FALSE(si.set(acorn_loc, ACORN));
  // cannot add invalid agent type
  REQUIRE_FALSE(si.set(Location{0, 0}, NONE));

  // test done - should be done if only acorn
  REQUIRE(si.done());

  // example of exporting an image of the simulation grid state
  si.export_image("output.bmp");
}

TEST_CASE("Simulator: Test Simulator Acorn actions", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{5, 5};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.export_image("acorn0.bmp"); // initial state
  // Test energize and update (growth), which should create an acorn in an adjacent cell.
  si.energize(acorn_loc, 4 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.export_image("acorn1.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  REQUIRE(si.get_type(left_cell) == ACORN); // new growth
  si.update();                              // grow up
  si.export_image("acorn2.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.get_type(up_cell) == ACORN); // new growth
  si.update();                            // grow right
  si.export_image("acorn3.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location right_cell{acorn_loc.row, acorn_loc.col + 1};
  REQUIRE(si.get_type(right_cell) == ACORN); // new growth
  si.update();                               // grow down
  si.export_image("acorn4.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location down_cell{acorn_loc.row + 1, acorn_loc.col};
  REQUIRE(si.get_type(down_cell) == ACORN); // new growth

  Simulator si_cp;
  Location acorn_loc_cp = Location{5, 5};
  REQUIRE(si_cp.set(acorn_loc_cp, ACORN));
  si_cp.energize(acorn_loc_cp, 4 * Acorn::GROW_ENERGY);
  si_cp.export_animation("acorn_animation", 5); // the same start, 5 steps, exported as a gif
  // after 7 updates: the fox is stuck in the top-left corner with 10 energy,
  // the squirrel was eaten, and the acorn has grown once to its left
  REQUIRE(si.get_type(Location{0, 0}) == FOX);
  REQUIRE(cell_text(si, Location{0, 0}) == "F10");
  REQUIRE(cell_text(si, Location{1, 2}) == "A15");
  REQUIRE(cell_text(si, Location{1, 1}) == "A20");
  REQUIRE_FALSE(si.done()); // the fox is still alive
  for (int r = 0; r < 5; r++)
  {
    for (int c = 0; c < 5; c++)
    {
      REQUIRE(si.get_type(Location{r, c}) != SQUL);
    }
  }
}

TEST_CASE("Simulator: Test Simulator Acorn set and remove", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{1, 1};
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.energize(acorn_loc, 2 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.update(); // grow up
  // test remove
  REQUIRE_FALSE(si.remove(Location{0, 0})); // no agent here
  REQUIRE(si.remove(acorn_loc));
  REQUIRE(si.get_type(acorn_loc) == NONE);
  REQUIRE(si.remove(left_cell));
  REQUIRE(si.get_type(left_cell) == NONE);
  REQUIRE(si.remove(up_cell));
  REQUIRE(si.get_type(up_cell) == NONE);
}

// Milestone 3, Step 3a: Squirrel class
TEST_CASE("Simulator: Test Squirrel actions", "[simulator]")
{
  Squirrel s;
  int start = 4 * Squirrel::MOVE_ENERGY;
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == start);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 3 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test next action
  REQUIRE(s.action() == UP);
  REQUIRE(s.next_action() == LEFT);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.next_action() == UP);
}

TEST_CASE("Simulator: Test more Squirrel actions", "[simulator]")
{
  // test energy constructor and movement below MOVE_ENERGY
  Squirrel s(Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test energize
  s.energize(2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
}

// Milestone 3, Step 3b: Simulator with Squirrels
TEST_CASE("Simulator: Test Simulator Squirrel movement", "[simulator]")
{
  // test update (squirrel movement)
  Simulator si;
  Location squirrel_start = Location{4, 5};
  REQUIRE(si.set(squirrel_start, SQUL));
  REQUIRE(si.get_type(squirrel_start) == SQUL);

  // simulation is not done because there is squirrel
  REQUIRE_FALSE(si.done());
  si.export_image("squl0.bmp"); // initial state

  // test that squirrel moves and previous cell is cleared on move
  si.update(); // squirrel moves up
  si.export_image("squl1.bmp");
  Location squirrel_move_1{squirrel_start.row - 1, squirrel_start.col};
  REQUIRE(si.get_type(squirrel_move_1) == SQUL);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl2.bmp");
  Location squirrel_move_2{squirrel_start.row - 1, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_2) == SQUL);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves up
  si.export_image("squl3.bmp");
  Location squirrel_move_3{squirrel_start.row - 2, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_3) == SQUL);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl4.bmp");
  Location squirrel_move_4{squirrel_start.row - 2, squirrel_start.col - 2};
  REQUIRE(si.get_type(squirrel_move_4) == SQUL);
  REQUIRE(si.get_type(squirrel_move_3) == NONE);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);
  si.update(); // squirrel "dies"
  si.export_image("squl5.bmp");

  Simulator si_cp;
  Location squirrel_start_cp = Location{4, 5};
  REQUIRE(si_cp.set(squirrel_start_cp, SQUL));
  si_cp.export_animation("squl_animation", 6); // the same start, 6 steps, exported as a gif
}

// Milestone 4: Fox
TEST_CASE("Simulator: Fox animation (add your own REQUIRE statements)", "[simulator]")
{
  // a fox catches a squirrel, then an acorn blocks it
  Simulator si(5);
  REQUIRE(si.set(Location{4, 2}, FOX));
  REQUIRE(si.set(Location{3, 3}, SQUL));
  REQUIRE(si.set(Location{1, 2}, ACORN));
  si.export_animation("fox_animation", 7, 90); // 7 steps, exported as a gif; compare with the statement
}

// The whole park from the top of the problem statement.
// Once Fox works, build/my_park.gif should match that animation tick for tick.
TEST_CASE("Simulator: the whole park", "[simulator]")
{
  Simulator si(9);
  Location acorns[6] = {{2, 6}, {5, 2}, {6, 6}, {3, 3}, {7, 4}, {1, 2}};
  int extra[6] = {10, 5, 10, 0, -5, 5};
  for (int i = 0; i < 6; i++)
  {
    REQUIRE(si.set(acorns[i], ACORN));
    // Acorn::energize adds PHOTO_ENERGY plus the argument, so -5 leaves the energy unchanged
    REQUIRE(si.energize(acorns[i], extra[i]));
  }
  REQUIRE(si.set(Location{8, 7}, SQUL));
  REQUIRE(si.set(Location{7, 3}, SQUL));
  REQUIRE(si.set(Location{4, 7}, SQUL));
  REQUIRE(si.set(Location{8, 5}, FOX));
  REQUIRE(si.set(Location{6, 8}, FOX));
  si.export_animation("my_park", 18, 45);
}

// TODO: Your test cases here (Section 5 of the problem statement)
// ---------- Grid ----------
TEST_CASE("Own: Grid move, bounds and exceptions", "[own]")
{
  Grid<int> g(3);
  g.set_cell(Location{0, 0}, new int(5));
  REQUIRE(g.move(Location{0, 0}, Location{0, 1}));
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(*g.get_cell(Location{0, 1}) == 5);

  g.set_cell(Location{1, 1}, new int(9));
  REQUIRE_FALSE(g.move(Location{0, 1}, Location{1, 1})); // destination occupied
  REQUIRE(*g.get_cell(Location{1, 1}) == 9);

  REQUIRE_THROWS_AS(g.get_cell(Location{-1, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.set_cell(Location{0, 3}, nullptr), std::out_of_range);
  REQUIRE_THROWS_AS(g.move(Location{0, 1}, Location{3, 3}), std::out_of_range);
  REQUIRE_THROWS_AS(g.resize(0), std::invalid_argument);
  REQUIRE_THROWS_AS(Grid<int>(0), std::invalid_argument);
}

TEST_CASE("Own: Grid set_cell with the same pointer keeps the element", "[own]")
{
  Grid<int> g(2);
  int *p = new int(3);
  g.set_cell(Location{0, 0}, p);
  g.set_cell(Location{0, 0}, p); // must not delete p
  REQUIRE(*g.get_cell(Location{0, 0}) == 3);
  g.set_cell(Location{0, 0}, new int(4)); // replaces and deletes the old one
  REQUIRE(*g.get_cell(Location{0, 0}) == 4);
}

// ---------- Agent classes ----------
TEST_CASE("Own: Acorn cannot act below GROW_ENERGY", "[own]")
{
  Acorn a(Acorn::GROW_ENERGY - 1);
  REQUIRE_FALSE(a.can_act());
  REQUIRE_FALSE(a.act());
  REQUIRE(a.get_energy() == Acorn::GROW_ENERGY - 1);
  REQUIRE(a.action() == LEFT); // direction unchanged

  Acorn b(Acorn::GROW_ENERGY);
  REQUIRE(b.act());
  REQUIRE(b.get_energy() == 0);
  REQUIRE_FALSE(b.can_act());
}

TEST_CASE("Own: Squirrel with 0 energy cannot act", "[own]")
{
  Squirrel s(0);
  REQUIRE_FALSE(s.can_act());
  REQUIRE_FALSE(s.act());
  REQUIRE(s.get_energy() == 0);
  REQUIRE(s.action() == UP); // direction unchanged
}

TEST_CASE("Own: Fox direction sequence UP, UP, UP, LEFT", "[own]")
{
  Fox f;
  REQUIRE(f.get_type() == FOX);
  REQUIRE(f.get_energy() == 7 * Fox::MOVE_ENERGY);
  REQUIRE(f.action() == UP);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == LEFT);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.MOVES == 4);
}

TEST_CASE("Own: Fox energy never drops below 0", "[own]")
{
  Fox f(3);
  REQUIRE(f.can_act());
  REQUIRE(f.act());
  REQUIRE(f.get_energy() == 0);
  REQUIRE_FALSE(f.can_act());
  REQUIRE_FALSE(f.act());
  f.energize(10);
  REQUIRE(f.get_energy() == 10);
}

// ---------- Simulator ----------
TEST_CASE("Own: Simulator done is false while a squirrel or fox exists", "[own]")
{
  Simulator si(3);
  REQUIRE(si.done());
  REQUIRE(si.set(Location{0, 0}, ACORN));
  REQUIRE(si.done());
  REQUIRE(si.set(Location{2, 2}, FOX));
  REQUIRE_FALSE(si.done());
  REQUIRE(si.remove(Location{2, 2}));
  REQUIRE(si.done());
}

// Predict first 1: acorn in the top-right corner grows DOWN
TEST_CASE("Own: Acorn in a corner grows DOWN", "[own]")
{
  Simulator si(3);
  si.set(Location{0, 1}, ACORN);
  si.set(Location{0, 2}, ACORN);
  si.energize(Location{0, 2}, 10); // 5 + 5 + 10 = 20
  si.update();
  REQUIRE(cell_text(si, Location{0, 1}) == "A10");
  REQUIRE(cell_text(si, Location{0, 2}) == "A0");
  // the new acorn is in a cell not visited yet, so it also gets sun this tick
  REQUIRE(cell_text(si, Location{1, 2}) == "A10");
}

// Predict first 2: acorn with 90 energy, three updates
TEST_CASE("Own: Acorn with 90 energy grows LEFT, UP, RIGHT", "[own]")
{
  Simulator si(3);
  si.set(Location{1, 1}, ACORN);
  si.energize(Location{1, 1}, 80); // 5 + 5 + 80 = 90
  si.update();
  si.update();
  si.update();
  REQUIRE(cell_text(si, Location{1, 1}) == "A30");
  REQUIRE(cell_text(si, Location{1, 0}) == "A15");
  REQUIRE(cell_text(si, Location{0, 1}) == "A10");
  REQUIRE(cell_text(si, Location{1, 2}) == "A10");
  REQUIRE(si.get_type(Location{2, 1}) == NONE); // DOWN not grown yet
}

// Predict first 3: squirrel eats the acorn above it
TEST_CASE("Own: Squirrel eats the acorn above it", "[own]")
{
  Simulator si(3);
  si.set(Location{2, 2}, SQUL);
  si.set(Location{1, 2}, ACORN);
  si.energize(Location{1, 2}, 5); // acorn at 15
  si.update();
  // the acorn (row 1) updates first: 15 -> 20; then 20 + 20 - 5 = 35
  REQUIRE(cell_text(si, Location{1, 2}) == "S35");
  REQUIRE(cell_text(si, Location{2, 2}) == ".");
}

// Predict first 4: two squirrels, one above the other
TEST_CASE("Own: Squirrels in a column on the top edge", "[own]")
{
  Simulator si(3);
  si.set(Location{0, 2}, SQUL);
  si.set(Location{1, 2}, SQUL);
  si.update();
  REQUIRE(cell_text(si, Location{0, 1}) == "S15"); // upper: UP is the edge, so LEFT
  REQUIRE(cell_text(si, Location{0, 2}) == "S15"); // lower: UP into the freed cell
  REQUIRE(cell_text(si, Location{1, 2}) == ".");
  si.update();
  REQUIRE(cell_text(si, Location{0, 0}) == "S10");
  REQUIRE(cell_text(si, Location{0, 1}) == "S10");
  REQUIRE(cell_text(si, Location{0, 2}) == ".");
}

// Predict first 5: acorn above the fox, squirrel on its left
TEST_CASE("Own: Fox is blocked by an acorn and gets no meal", "[own]")
{
  Simulator si(3);
  si.set(Location{1, 1}, FOX);
  si.set(Location{0, 1}, ACORN);
  si.set(Location{1, 0}, SQUL);
  si.update();
  // the squirrel moves UP first, so the fox finds LEFT empty and does not eat
  REQUIRE(cell_text(si, Location{0, 0}) == "S15");
  REQUIRE(cell_text(si, Location{1, 0}) == "F42");
  REQUIRE(cell_text(si, Location{1, 1}) == ".");
  REQUIRE(cell_text(si, Location{0, 1}) == "A10");
}

// Predict first 6: squirrel in the corner, fox in the center
TEST_CASE("Own: Fox eats a squirrel that steps in front of it", "[own]")
{
  Simulator si(3);
  si.set(Location{0, 2}, SQUL);
  si.set(Location{1, 1}, FOX);
  si.update();
  // squirrel goes LEFT to (0,1) with 15; the fox moves UP onto it: 49 + 15 - 7 = 57
  REQUIRE(cell_text(si, Location{0, 1}) == "F57");
  REQUIRE(cell_text(si, Location{0, 2}) == ".");
  REQUIRE_FALSE(si.done());
}

TEST_CASE("Own: Stuck squirrel pays, then is removed at 0 energy", "[own]")
{
  Simulator si(3);
  si.set(Location{0, 0}, SQUL);
  si.energize(Location{0, 0}, -15); // 20 - 15 = 5
  si.update();                      // cannot move, still pays 5
  REQUIRE(cell_text(si, Location{0, 0}) == "S0");
  si.update();                      // 0 energy: removed
  REQUIRE(cell_text(si, Location{0, 0}) == ".");
  REQUIRE(si.done());
}

TEST_CASE("Own: A squirrel never moves onto a fox, and a fox never moves down", "[own]")
{
  Simulator si(3);
  si.set(Location{0, 0}, FOX);
  si.set(Location{1, 0}, SQUL);
  si.update();
  REQUIRE(cell_text(si, Location{0, 0}) == "F42"); // stuck in the corner, pays 7
  REQUIRE(cell_text(si, Location{1, 0}) == "S15"); // blocked UP by the fox, LEFT is the edge
}