#ifndef HERO_H
#define HERO_H

#include "defs.h"
#include "Participant.h"

/*
  Hero represents Timmy or Harold, who start with escapee behaviour.
  name is the hero's name, health starts at MAX_HEALTH and drops when bitten,
  and rescued is true once a Ninja has rescued the hero.
  incurDamage() handles a rescue or a snorc bite, causeDamage() always returns 0,
  and isSafe() is true once the hero reaches the top row.
*/
class Hero : public Participant
{
  public:
    Hero(char, int, int, const string&);

    virtual void incurDamage(Participant*);
    virtual int  causeDamage() const;
    virtual bool isSafe() const;

    const string& getName() const;
    int  getHealth() const;
    bool isRescued() const;

  private:
    string name;
    int    health;
    bool   rescued;
};

#endif
