#ifndef MOVEBEHAVIOUR_H
#define MOVEBEHAVIOUR_H

class Pit;

/*
  MoveBehaviour is the abstract base class for the Strategy pattern.
  move() takes the pit and the old row and column, and returns the new
  ones in newRow and newCol.

  EscapeeBehaviour: under a ledge the hero moves 1 column left or right;
                    otherwise 50% 1 row up, 10% 2 rows up, 40% 1 row down,
                    and 0-2 columns left or right; a ledge or wall means
                    the hero stays where they are
  SnorcBehaviour:   snorc moves 1 row up or down (never above the bottom
                    7 rows) and 0-1 column left or right, over ledges too
  RescuerBehaviour: Ninja moves straight down one row
  RescuedBehaviour: rescued hero or Ninja moves straight up one row
*/
class MoveBehaviour
{
  public:
    virtual ~MoveBehaviour();
    virtual void move(Pit*, int, int, int&, int&) = 0;
};

class EscapeeBehaviour : public MoveBehaviour
{
  public:
    virtual void move(Pit*, int, int, int&, int&);
};

class SnorcBehaviour : public MoveBehaviour
{
  public:
    virtual void move(Pit*, int, int, int&, int&);
};

class RescuerBehaviour : public MoveBehaviour
{
  public:
    virtual void move(Pit*, int, int, int&, int&);
};

class RescuedBehaviour : public MoveBehaviour
{
  public:
    virtual void move(Pit*, int, int, int&, int&);
};

#endif
