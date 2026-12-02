#include "defs.h"
#include "Participant.h"
#include "Position.h"
#include "Pit.h"

Participant::Participant(char a, int r, int c, MoveBehaviour* b)
  : avatar(a), dead(false), moveB(b)
{
  pos = new Position(r, c);
}

Participant::~Participant()
{
  delete pos;
  delete moveB;
}

bool Participant::isDead() const { return dead; }
char Participant::getAvatar() const { return avatar; }
int  Participant::getRow() const { return pos->getRow(); }
int  Participant::getCol() const { return pos->getCol(); }

bool Participant::collide(Participant* p) const
{
  if (p == nullptr || p == this)
    return false;

  return pos->equals(p->pos);
}

void Participant::setBehaviour(MoveBehaviour* b)
{
  if (b == nullptr)
    return;

  if (moveB != nullptr)
    delete moveB;

  moveB = b;
}

void Participant::move(Pit* pit)
{
  if (pit == nullptr || dead || isSafe() || moveB == nullptr)
    return;

  int newRow, newCol;
  moveB->move(pit, pos->getRow(), pos->getCol(), newRow, newCol);

  if (pit->withinBounds(newRow, newCol))
    pos->set(newRow, newCol);
}
