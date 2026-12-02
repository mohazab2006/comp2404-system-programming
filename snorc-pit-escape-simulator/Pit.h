#ifndef PIT_H
#define PIT_H

#include "defs.h"

class Position;
class Participant;
class Hero;

/*
  Pit stores the empty Snorc Pit layout, with its walls and rocky ledges.
  layout is never changed and never holds participant avatars.
  withinBounds() checks that a position is inside the walls (ledges allowed),
  validPos() also rules out ledges, and underLedge() checks if there is a
  ledge directly above a position (the top rim does not count as a ledge).
  print() copies the layout into a temporary grid, adds the participant
  avatars, and prints it with each hero's name, health and status beside
  the bottom two rows.
*/
class Pit
{
  public:
    Pit(const char[MAX_ROW+1][MAX_COL+1]);
    bool withinBounds(int, int) const;
    bool validPos(int, int) const;
    bool underLedge(Position*) const;
    void print(Participant**, int, Hero*, Hero*) const;

  private:
    char layout[MAX_ROW+1][MAX_COL+1];
};

#endif
