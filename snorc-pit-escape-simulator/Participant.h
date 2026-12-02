#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include "MoveBehaviour.h"

class Position;
class Pit;

/*
  Participant is the abstract base class for heroes, snorcs and Ninjas.
  avatar is the character shown in the pit, dead is true once the participant
  dies, pos is its dynamically allocated Position, and moveB is the behaviour
  used to compute its moves.
  move() asks the behaviour for a new position and keeps it only if it is
  inside the pit walls. collide() checks if two participants share a position.
  incurDamage(), causeDamage() and isSafe() are pure virtual and handle
  collisions and leaving the pit in each derived class.
*/
class Participant
{
  public:
    Participant(char, int, int, MoveBehaviour*);
    virtual ~Participant();

    virtual void incurDamage(Participant*) = 0;
    virtual int  causeDamage() const = 0;
    virtual bool isSafe() const = 0;

    void move(Pit*);
    bool collide(Participant*) const;
    bool isDead() const;
    char getAvatar() const;
    int  getRow() const;
    int  getCol() const;
    void setBehaviour(MoveBehaviour*);

  protected:
    char avatar;
    bool dead;
    Position* pos;
    MoveBehaviour* moveB;
};

#endif
