#include "Escape.h"
#include "Snorc.h"
#include "Ninja.h"

Escape::Escape()
  : numSnorcs(0)
{
  srand( (unsigned)time( NULL ) );

  const char templateGrid[MAX_ROW+1][MAX_COL+1]={
      "-------------------------",
      "-             --        -",
      "-                      --",
      "-       --              -",
      "                  --    -",
      "--       -              -",
      "---                    --",
      "---       --          ---",
      "--                     --",
      "-            --        --",
      "---               --     ",
      "--        --    ---    --",
      "--  --                  -",
      "--        --       -     ",
      "--                  -    ",
      "--     --         --    -",
      "---                    --",
      "--       ---    --      -",
      "--                     --",
      "-------------------------"
  };

  pit = new Pit(templateGrid);

  int timmyCol  = random(10) + 7;
  int haroldCol = random(10) + 7;
  while (haroldCol == timmyCol)
    haroldCol = random(10) + 7;

  timmy  = new Hero('T', MAX_ROW - 2, timmyCol, "Timmy");
  harold = new Hero('H', MAX_ROW - 2, haroldCol, "Harold");

  participants += timmy;
  participants += harold;
}

Escape::~Escape()
{
  delete pit;
}

bool Escape::withinBounds(int row, int col)
{
  return row >= 0 && row <= MAX_ROW - 2 && col >= 1 && col <= MAX_COL - 2;
}

void Escape::runEscape()
{
  while (!isOver()) {
    if (numSnorcs < MAX_SNORCS && random(100) < SNORC_SPAWN)
      spawnSnorc();

    if (random(100) < NINJA_SPAWN)
      spawnNinja();

    moveParticipants();
    printPit();
    usleep(100000);
  }

  printPit();
  printOutcome(timmy);
  printOutcome(harold);
}

void Escape::spawnSnorc()
{
  if (numSnorcs >= MAX_SNORCS)
    return;

  Participant* arr[MAX_ARR];
  int size;
  participants.convertToArray(arr, size);
  if (size >= MAX_ARR)
    return;

  int row = MAX_ROW - 2 - random(5);
  int col = random(MAX_COL - 2) + 1;
  while (!pit->validPos(row, col))
    col = random(MAX_COL - 2) + 1;

  int strength = random(3) + 2;

  participants += new Snorc(row, col, strength);
  ++numSnorcs;
}

void Escape::spawnNinja()
{
  Participant* arr[MAX_ARR];
  int size;
  participants.convertToArray(arr, size);
  if (size >= MAX_ARR)
    return;

  participants += new Ninja(0, random(MAX_COL - 2) + 1);
}

Participant* Escape::checkForCollision(Participant* p)
{
  if (p == nullptr)
    return nullptr;

  Participant* arr[MAX_ARR];
  int size;
  participants.convertToArray(arr, size);

  for (int i = 0; i < size; ++i) {
    if (p->collide(arr[i]))
      return arr[i];
  }

  return nullptr;
}

void Escape::moveParticipants()
{
  Participant* arr[MAX_ARR];
  int size;
  participants.convertToArray(arr, size);

  for (int i = 0; i < size; ++i) {
    arr[i]->move(pit);

    if (arr[i]->isDead() || arr[i]->isSafe())
      continue;

    Participant* other = checkForCollision(arr[i]);

    if (other != nullptr && !other->isDead() && !other->isSafe()) {
      arr[i]->incurDamage(other);
      other->incurDamage(arr[i]);
    }
  }
}

bool Escape::isOver() const
{
  return (timmy->isDead() || timmy->isSafe()) &&
         (harold->isDead() || harold->isSafe());
}

void Escape::printPit()
{
  Participant* arr[MAX_ARR];
  int size;
  participants.convertToArray(arr, size);

  cout << "\033[2J\033[H";
  pit->print(arr, size, timmy, harold);
}

void Escape::printOutcome(Hero* h) const
{
  if (h == nullptr)
    return;

  cout << left << setw(6) << h->getName() << right;

  if (h->isDead())
    cout << " died..." << endl;
  else if (h->isRescued())
    cout << " was safely rescued!" << endl;
  else
    cout << " escaped on their own!" << endl;
}
