#include "Matrix.hpp"
#include "Matrix_test_helpers.hpp"
#include "unit_test_framework.hpp"
#include <iostream>
using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Fills a 3x5 Matrix with a value and checks
// that Matrix_at returns that value for each element.
TEST(test_fill_basic) {
  Matrix mat;
  const int width = 3;
  const int height = 5;
  const int value = 42;
  Matrix_init(&mat, 3, 5);
  Matrix_fill(&mat, value);

  for(int r = 0; r < height; ++r){
    for(int c = 0; c < width; ++c){
      ASSERT_EQUAL(*Matrix_at(&mat, r, c), value);
    }
  }
}

// ADD YOUR TESTS HERE
// You are encouraged to use any functions from Matrix_test_helpers.hpp as needed.
TEST(test_at_basic){
  Matrix mat;
  ostringstream out;
  const int value = 42;
  Matrix_init(&mat, 3, 5);
  Matrix_fill_border(&mat, value);
  *Matrix_at(&mat, 1, 1) = 3;
  Matrix_print(&mat, out);
  cout << out.str() << "\n";
}
// Initializes a default 3x3 matrix with
// 0s and then fills the border with 1s
TEST(test_fill_border_basic)
{
  Matrix mat;
  ostringstream expected;
  ostringstream actual; 
  expected << "3 4\n"
           << "1 1 1 \n"
           << "1 0 1 \n"
           << "1 0 1 \n"
           << "1 1 1 \n";
  Matrix_init(&mat, 3, 4);
  Matrix_fill_border(&mat, 1);
  Matrix_print(&mat, actual);
  ASSERT_EQUAL(expected.str(), actual.str());
}
// Pretty much same as border_basic but with the width's and height's the same
TEST(test_fill_border_same)
{
  Matrix mat;
  ostringstream expected;
  ostringstream actual; 
  expected << "3 3\n"
           << "1 1 1 \n"
           << "1 0 1 \n"
           << "1 1 1 \n";
  Matrix_init(&mat, 3, 3);
  Matrix_fill_border(&mat, 1);
  Matrix_print(&mat, actual);
  ASSERT_EQUAL(expected.str(), actual.str());
}
// Initialize a 1x1 Matrix and fill its border
TEST(test_fill_border_single)
{
  Matrix mat;
  ostringstream expected;
  ostringstream actual; 
  expected << "1 1\n"
           << "5 \n";
  Matrix_init(&mat, 1, 1);
  Matrix_fill_border(&mat, 5);
  Matrix_print(&mat, actual);
  ASSERT_EQUAL(expected.str(), actual.str());
}
// Fills a 1x1 matrix with the number 2 and 
// checks that Matrix_fill and Matrix_fill_border
// functions correctly
TEST(test_matrix_single_fill){
  Matrix mat;
  Matrix_init(&mat, 1, 1);
  Matrix_fill(&mat, 2);
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 2);
  Matrix_fill_border(&mat, 100);
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 100);
}

TEST(test_column_of_min_value_in_row)
{
  Matrix mat;
  Matrix_init(&mat, 10, 9);
  Matrix_fill(&mat, 18);
  *Matrix_at(&mat, 5, 5) = 5;
  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 5, 2, 6), 5);
}
TEST(test_column_of_min_value_in_row_minimum)
{
  Matrix mat;
  Matrix_init(&mat, 2, 1);
  Matrix_fill(&mat, 18);
  *Matrix_at(&mat, 0, 0) = 5;
  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 0, 0, 1), 0);
}
TEST(test_column_of_min_value_in_row_exclusive)
{
  Matrix mat;
  Matrix_init(&mat, 3, 3);
  Matrix_fill(&mat, 18);
  *Matrix_at(&mat, 0, 1) = 2;
  *Matrix_at(&mat, 0, 2) = -1;
  *Matrix_at(&mat, 0, 0) = 0;
  ASSERT_EQUAL(Matrix_column_of_min_value_in_row(&mat, 0, 1, 2), 1);
}
TEST(test_min_value_in_row)
{
  Matrix mat;
  Matrix_init(&mat, 4, 5);
  Matrix_fill(&mat, 55);
  *Matrix_at(&mat, 4, 3) = 3; 
  *Matrix_at(&mat, 4, 1) = 1;
  ASSERT_EQUAL(Matrix_min_value_in_row(&mat, 4, 1, 3), 1);
}
TEST(test_min_value_in_row_same)
{
  Matrix mat;
  Matrix_init(&mat, 4, 5);
  Matrix_fill(&mat, 55);
  *Matrix_at(&mat, 4, 3) = 1; 
  *Matrix_at(&mat, 4, 1) = 1;
  ASSERT_EQUAL(Matrix_min_value_in_row(&mat, 4, 1, 3), 1);
}
TEST(test_min_value_in_row_exclusive)
{
  Matrix mat;
  Matrix_init(&mat, 4, 5);
  Matrix_fill(&mat, 55);
  *Matrix_at(&mat, 1, 3) = -1; 
  *Matrix_at(&mat, 1, 1) = 1;
  *Matrix_at(&mat, 1, 2) = 0;
  ASSERT_EQUAL(Matrix_min_value_in_row(&mat, 1, 1, 3), 0);
}
TEST(test_max)
{
  Matrix mat;
  Matrix_init(&mat, 10, 10);
  Matrix_fill(&mat, 5);
  *Matrix_at(&mat, 0, 0) = 6;
  *Matrix_at(&mat, 9, 9) = 7;
  ASSERT_EQUAL(Matrix_max(&mat), 7);
}
TEST(test_max_negative)
{
  Matrix mat;
  Matrix_init(&mat, 3, 3);
  Matrix_fill(&mat, -7);
  *Matrix_at(&mat, 2, 2) = -4;
  ASSERT_EQUAL(Matrix_max(&mat), -4);
}
TEST(test_width)
{
  Matrix mat;
  Matrix_init(&mat, 5, 4);
  ASSERT_EQUAL(Matrix_width(&mat), 5);  
}
TEST(test_height)
{
  Matrix mat;
  Matrix_init(&mat, 3, 5);
  ASSERT_EQUAL(Matrix_height(&mat), 5);  
}
TEST(test_at_last_value)
{
  Matrix mat;
  Matrix_init(&mat, 3, 4);
  *Matrix_at(&mat, 3, 2) = 0;
  Matrix_fill(&mat, 3);
  *Matrix_at(&mat, 3, 2) = 4;
  ASSERT_EQUAL(*Matrix_at(&mat, 3, 2), 4);
}
TEST(test_at_first_value)
{
  Matrix mat;
  Matrix_init(&mat, 2, 3);
  *Matrix_at(&mat, 0, 0) = 123;
  Matrix_fill(&mat, 5);
  Matrix_fill_border(&mat, 4);
  *Matrix_at(&mat, 0, 0) = 3;
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 3);
}
TEST(test_single_row_accessed)
{
  Matrix mat;
  Matrix_init(&mat, 4, 1);
  Matrix_fill(&mat, 4);
  Matrix_fill_border(&mat, 5);
  *Matrix_at(&mat, 0, 3) = 8;
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 3), 8);
}
TEST(test_single_column_accessed)
{
  Matrix mat;
  Matrix_init(&mat, 1, 4);
  Matrix_fill(&mat, 4);
  Matrix_fill_border(&mat, 5);
  *Matrix_at(&mat, 3, 0) = 8;
  ASSERT_EQUAL(*Matrix_at(&mat, 3, 0), 8);
}
TEST(test_fill_border_single_column)
{
  Matrix mat;
  Matrix_init(&mat, 1, 4);
  Matrix_fill_border(&mat, 3);
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 0), 3);
}
TEST(test_fill_border_first)
{
  Matrix mat;
  Matrix_init(&mat, 3, 4);
  Matrix_fill_border(&mat, 5);
  ASSERT_EQUAL(*Matrix_at(&mat, 1, 1), 0);
  ASSERT_EQUAL(*Matrix_at(&mat, 0, 2), 5);
}
TEST_MAIN() // Do NOT put a semicolon here
