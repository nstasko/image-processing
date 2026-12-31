#include <cassert>
#include "Matrix.hpp"

// REQUIRES: mat points to a Matrix
//           0 < width && 0 < height
// MODIFIES: *mat
// EFFECTS:  Initializes *mat as a Matrix with the given width and height,
//           with all elements initialized to 0.
void Matrix_init(Matrix* mat, int width, int height) {
  assert(width > 0 && height > 0); 
  mat->width = width;
  mat->height = height;
  mat->data = std::vector<int>(width*height, 0);
}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: os
// EFFECTS:  First, prints the width and height for the Matrix to os:
//             WIDTH [space] HEIGHT [newline]
//           Then prints the rows of the Matrix to os with one row per line.
//           Each element is followed by a space and each row is followed
//           by a newline. This means there will be an "extra" space at
//           the end of each line.
void Matrix_print(const Matrix* mat, std::ostream& os) {
  os << Matrix_width(mat) << " " << Matrix_height(mat) << "\n";
  for(size_t i = 1; i <= mat->data.size(); ++i)
  {
    os << mat->data.at(i-1) << " ";
    if(i % Matrix_width(mat) == 0)
    {
      os << "\n";
    }
  }
}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the width of the Matrix.
int Matrix_width(const Matrix* mat) {
  return mat->width; 
}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the height of the Matrix.
int Matrix_height(const Matrix* mat) {
  return mat->height;
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column && column < Matrix_width(mat)
//
// MODIFIES: (The returned pointer may be used to modify an
//            element in the Matrix.)
// EFFECTS:  Returns a pointer to the element in the Matrix
//           at the given row and column.
int* Matrix_at(Matrix* mat, int row, int column) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column && column < Matrix_width(mat));
  int *at;
  // set index to the column of the first row
  int index = column;
  // if the desired value is not in the first column 
  // we add how many columns we have 
  // and the width of the array to the index
  if(row > 0)
  {
    index += ((row)*Matrix_width(mat));
  }
  at = &mat->data[(index)];
  return at;
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column && column < Matrix_width(mat)
//
// EFFECTS:  Returns a pointer-to-const to the element in
//           the Matrix at the given row and column.
const int* Matrix_at(const Matrix* mat, int row, int column) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column && column < Matrix_width(mat));
  
  int index = column;
  
  if(row > 0)
  {
    index += ((row)*Matrix_width(mat));
  }
  const int* at = &mat->data[(index)];
  return at;
}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: *mat
// EFFECTS:  Sets each element of the Matrix to the given value.
void Matrix_fill(Matrix* mat, int value) {
  for(size_t i = 0; i < mat->data.size(); i++)
  {
    mat->data[i] = value;
  }
}

// REQUIRES: mat points to a valid Matrix
// MODIFIES: *mat
// EFFECTS:  Sets each element on the border of the Matrix to
//           the given value. These are all elements in the first/last
//           row or the first/last column.
void Matrix_fill_border(Matrix* mat, int value) {
  for(int i = 0; i < Matrix_height(mat); ++i)
  {
    // Fill both left and right
    *Matrix_at(mat, i, 0) = value;
    *Matrix_at(mat, i, Matrix_width(mat)-1) = value;
  }
  for(int i = 0; i < Matrix_width(mat); ++i)
  {
    // Fill both top and bottom
    *Matrix_at(mat, 0, i) = value;
    *Matrix_at(mat, Matrix_height(mat)-1, i) = value;
  }
}

// REQUIRES: mat points to a valid Matrix
// EFFECTS:  Returns the value of the maximum element in the Matrix
int Matrix_max(const Matrix* mat) {
  int max = *Matrix_at(mat, 0, 0);
  for(int i = 0; i < Matrix_height(mat); ++i)
  {
    for(int j = 0; j < Matrix_width(mat); ++j)
    {
      if(max < *Matrix_at(mat, i, j))
      {
        max = *Matrix_at(mat, i, j);
      }
    }
  }
  return max;
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column_start && column_end <= Matrix_width(mat)
//           column_start < column_end
// EFFECTS:  Returns the column of the element with the minimal value
//           in a particular region. The region is defined as elements
//           in the given row and between column_start (inclusive) and
//           column_end (exclusive).
//           If multiple elements are minimal, returns the column of
//           the leftmost one.
int Matrix_column_of_min_value_in_row(const Matrix* mat, int row,
                                      int column_start, int column_end) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column_start && column_end <= Matrix_width(mat));
  assert(column_start < column_end);
  int min = *Matrix_at(mat, row, column_start);
  int column_return = column_start;

  for(int i = column_start; i < column_end; i++)
  {
    if(min > *Matrix_at(mat, row, i))
    {
      min = *Matrix_at(mat, row, i);
      column_return = column_start;
    }
    column_start++;
  } 

  return column_return;
}

// REQUIRES: mat points to a valid Matrix
//           0 <= row && row < Matrix_height(mat)
//           0 <= column_start && column_end <= Matrix_width(mat)
//           column_start < column_end
// EFFECTS:  Returns the minimal value in a particular region. The region
//           is defined as elements in the given row and between
//           column_start (inclusive) and column_end (exclusive).
int Matrix_min_value_in_row(const Matrix* mat, int row,
                            int column_start, int column_end) {
  assert(0 <= row && row < Matrix_height(mat));
  assert(0 <= column_start && column_end <= Matrix_width(mat));
  assert(column_start < column_end);
  int min = *Matrix_at(mat, row, column_start);
 
    for(int i = column_start; i < column_end; i++)
    { 
      if(min > *Matrix_at(mat, row, i))
      {
        min = *Matrix_at(mat, row, i);    
      }  
    }
  
  return min;
}
