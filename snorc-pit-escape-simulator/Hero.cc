#include "Hero.h"

Hero::Hero(char a, int r, int c, const string& n)
  : Participant(a, r, c, new EscapeeBehaviour), name(n), health(MAX_HEALTH), rescued(false) { }

void Hero::incurDamage(Participant* p)
{
  if (p == nullptr || dead)
    return;

  int damage = p->causeDamage();

  if (damage == RESCUE) {
    rescued = true;
    setBehaviour(new RescuedBehaviour);
    return;
  }

  health -= damage;

  if (health <= 0) {
    health = 0;
    dead = true;
    avatar = '+';
  }
}

int Hero::causeDamage() const { return 0; }

bool Hero::isSafe() const { return !dead && getRow() == 0; }

const string& Hero::getName() const { return name; }
int  Hero::getHealth() const { return health; }
bool Hero::isRescued() const { return rescued; }
