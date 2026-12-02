#include "Snorc.h"

Snorc::Snorc(int r, int c, int s)
  : Participant('s', r, c, new SnorcBehaviour), strength(s) { }

void Snorc::incurDamage(Participant*) { }

int Snorc::causeDamage() const { return strength; }

bool Snorc::isSafe() const { return false; }
