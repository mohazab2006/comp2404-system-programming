#include "defs.h"
#include "Ninja.h"
#include "Escape.h"

Ninja::Ninja(int r, int c)
  : Participant('N', r, c, new RescuerBehaviour), strength(0), poisoned(false) { }

void Ninja::incurDamage(Participant* p)
{
  if (p == nullptr || poisoned)
    return;

  int damage = p->causeDamage();

  if (damage == RESCUE)
    return;

  if (damage == 0) {
    setBehaviour(new RescuedBehaviour);
    return;
  }

  avatar = 'S';
  strength = random(3) + 6;
  poisoned = true;
  setBehaviour(new SnorcBehaviour);
}

int Ninja::causeDamage() const
{
  return poisoned ? strength : RESCUE;
}

bool Ninja::isSafe() const
{
  if (poisoned || moveB == nullptr)
    return false;

  int newRow, newCol;
  moveB->move(nullptr, getRow(), getCol(), newRow, newCol);
  return !Escape::withinBounds(newRow, newCol);
}
