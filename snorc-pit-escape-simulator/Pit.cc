#include "Pit.h"
#include "Position.h"
#include "Escape.h"

Pit::Pit(const char grid[MAX_ROW+1][MAX_COL+1])
{
  for (int i = 0; i < MAX_ROW + 1; ++i)
    for (int j = 0; j < MAX_COL + 1; ++j)
      layout[i][j] = grid[i][j];
}

bool Pit::withinBounds(int row, int col) const
{
  return Escape::withinBounds(row, col);
}

bool Pit::validPos(int row, int col) const
{
  if (!withinBounds(row, col))
    return false;

  return row == 0 || layout[row][col] != '-';
}

bool Pit::underLedge(Position* p) const
{
  if (p == nullptr || p->getRow() <= 1 || !withinBounds(p->getRow(), p->getCol()))
    return false;

  return layout[p->getRow() - 1][p->getCol()] == '-';
}

void Pit::print(Participant** arr, int size, Hero* h1, Hero* h2) const
{
  if (h1 == nullptr || h2 == nullptr)
    return;

  char grid[MAX_ROW][MAX_COL];

  for (int i = 0; i < MAX_ROW; ++i)
    for (int j = 0; j < MAX_COL; ++j)
      grid[i][j] = layout[i][j];

  for (int i = 0; arr != nullptr && i < size; ++i) {
    if (withinBounds(arr[i]->getRow(), arr[i]->getCol()))
      grid[arr[i]->getRow()][arr[i]->getCol()] = arr[i]->getAvatar();
  }

  Hero* heroes[2] = { h1, h2 };

  for (int i = 0; i < MAX_ROW; ++i) {
    for (int j = 0; j < MAX_COL; ++j)
      cout << grid[i][j];

    int h = i - (MAX_ROW - 2);
    if (h >= 0) {
      cout << "     " << left << setw(6) << heroes[h]->getName() << ":  "
           << setw(4) << heroes[h]->getHealth();

      if (heroes[h]->isDead())
        cout << "Deceased";
      else if (heroes[h]->isSafe() && heroes[h]->isRescued())
        cout << "Rescued";
      else if (heroes[h]->isSafe())
        cout << "Escaped";

      cout << right;
    }
    cout << endl;
  }
}
