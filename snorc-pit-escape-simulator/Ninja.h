#ifndef NINJA_H
#define NINJA_H

#include "Participant.h"

/*
  Ninja represents a Ninja that rappels down the pit with rescuer behaviour.
  strength is 0 until the Ninja is bitten, and poisoned is true once it
  has turned into a giant snorc.
  incurDamage() rescues a hero or turns the Ninja into a giant snorc,
  causeDamage() returns RESCUE or the giant snorc's strength, and isSafe()
  is true once an unpoisoned Ninja's next move would take it out of the pit
  (out the top after a rescue, or past the bottom row).
*/
class Ninja : public Participant
{
  public:
    Ninja(int, int);

    virtual void incurDamage(Participant*);
    virtual int  causeDamage() const;
    virtual bool isSafe() const;

  private:
    int  strength;
    bool poisoned;
};

#endif
