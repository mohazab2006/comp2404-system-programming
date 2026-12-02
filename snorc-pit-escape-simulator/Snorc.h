#ifndef SNORC_H
#define SNORC_H

#include "Participant.h"

/*
  Snorc represents a regular snorc that always has snorc behaviour.
  strength is the amount of damage it does to the participant it collides with.
  incurDamage() does nothing, causeDamage() returns strength,
  and isSafe() is always false since a snorc never leaves the pit.
*/
class Snorc : public Participant
{
  public:
    Snorc(int, int, int);

    virtual void incurDamage(Participant*);
    virtual int  causeDamage() const;
    virtual bool isSafe() const;

  private:
    int strength;
};

#endif
