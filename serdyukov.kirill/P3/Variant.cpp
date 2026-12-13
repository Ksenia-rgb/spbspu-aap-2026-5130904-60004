#include "Variant.hpp"

namespace serdyukov
{
  void leftBottomSpiral(int *matrix, int rows, int columns)
  {
    int change = 1;
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = columns - 1;

    while (top <= bottom && left <= right)
    {
      for (int c = left; c <= right; ++c)
      {
        matrix[bottom * columns + c] += change;
        change++;
      }
      --bottom;
      for (int r = bottom; r >= top; --r)
      {
        matrix[r * columns + right] += change;
        change++;
      }
      --right;
      for (int c = right; c >= left; --c)
      {
        matrix[top * columns + c] += change;
        change++;
      }
      ++top;
      for (int r = top; r <= bottom; ++r)
      {
        matrix[r * columns + left] += change;
        change++;
      }
      ++left;
    }
  }

}
