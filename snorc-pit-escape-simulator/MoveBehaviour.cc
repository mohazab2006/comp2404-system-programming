#include "defs.h"
#include "MoveBehaviour.h"
#include "Pit.h"
#include "Position.h"

MoveBehaviour::~MoveBehaviour() { }

void EscapeeBehaviour::move(Pit* pit, int oldRow, int oldCol, int& newRow, int& newCol)
{
  newRow = oldRow;
  newCol = oldCol;

  if (pit == nullptr)
    return;

  Position curr(oldRow, oldCol);
  int row = oldRow;
  int col = oldCol;

  if (pit->underLedge(&curr)) {
    col += (random(2) == 0) ? -1 : 1;
  }
  else {
    int climb = random(10);
    if (climb < 5)
      row -= 1;
    else if (climb == 5)
      row -= 2;
    else
      row += 1;

    col += random(5) - 2;
  }

  if (pit->validPos(row, col)) {
    newRow = row;
    newCol = col;
  }
}

void SnorcBehaviour::move(Pit*, int oldRow, int oldCol, int& newRow, int& newCol)
{
  newRow = (random(2) == 0) ? oldRow - 1 : oldRow + 1;

  if (newRow < MAX_ROW - 8)
    newRow = oldRow;

  newCol = oldCol + random(3) - 1;
}

void RescuerBehaviour::move(Pit*, int oldRow, int oldCol, int& newRow, int& newCol)
{
  newRow = oldRow + 1;
  newCol = oldCol;
}

void RescuedBehaviour::move(Pit*, int oldRow, int oldCol, int& newRow, int& newCol)
{
  newRow = oldRow - 1;
  newCol = oldCol;
}
