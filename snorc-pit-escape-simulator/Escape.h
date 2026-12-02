#ifndef ESCAPE_H
#define ESCAPE_H

#include "defs.h"
#include "List.h"
#include "Participant.h"
#include "Hero.h"
#include "Pit.h"

/*
  Escape is the control object that runs the whole simulation.
  numSnorcs counts the snorcs spawned so far, participants holds every hero,
  snorc and Ninja, pit is the Snorc Pit with its layout, and timmy and harold
  point to the two heroes in the participants list.
  runEscape() runs the escape loop and prints the outcome.
  withinBounds() checks if a row and column are inside the pit walls, from
  the top rim down to the row above the floor.
  The private functions spawn snorcs and Ninjas, move everyone, check
  collisions, check if the escape is over, and print the pit and outcome.
*/
class Escape
{
  public:
    Escape();
    ~Escape();
    void runEscape();
    static bool withinBounds(int, int);

  private:
    int numSnorcs;
    List<Participant*> participants;
    Pit*  pit;
    Hero* timmy;
    Hero* harold;

    void spawnSnorc();
    void spawnNinja();
    void moveParticipants();
    Participant* checkForCollision(Participant*);
    bool isOver() const;
    void printPit();
    void printOutcome(Hero*) const;
};

#endif
