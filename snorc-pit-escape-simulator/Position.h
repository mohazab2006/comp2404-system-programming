#ifndef POSITION_H
#define POSITION_H

/*
  Position stores the row and column a participant occupies in the pit.
  set() validates the values and resets anything outside the grid to the
  inside edge, equals() compares both rows and columns, and the getters
  return the row and column.
*/
class Position
{
  public:
    Position(int, int);
    void set(int, int);
    bool equals(Position*) const;
    int  getRow() const;
    int  getCol() const;

  private:
    int row;
    int col;
};

#endif
