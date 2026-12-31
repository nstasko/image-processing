#include "Matrix.hpp"
#include "Image_test_helpers.hpp"
#include "unit_test_framework.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <cassert>

using namespace std;

// Here's a free test for you! Model yours after this one.
// Test functions have no interface and thus no RMEs, but
// add a comment like the one here to say what it is testing.
// -----
// Sets various pixels in a 2x2 Image and checks
// that Image_print produces the correct output.
TEST(test_print_basic) {
  Image img;
  const Pixel red = {255, 0, 0};
  const Pixel green = {0, 255, 0};
  const Pixel blue = {0, 0, 255};
  const Pixel white = {255, 255, 255};

  Image_init(&img, 2, 2);
  Image_set_pixel(&img, 0, 0, red);
  Image_set_pixel(&img, 0, 1, green);
  Image_set_pixel(&img, 1, 0, blue);
  Image_set_pixel(&img, 1, 1, white);

  // Capture our output
  ostringstream s;
  Image_print(&img, s);

  // Correct output
  ostringstream correct;
  correct << "P3\n2 2\n255\n";
  correct << "255 0 0 0 255 0 \n";
  correct << "0 0 255 255 255 255 \n";
  ASSERT_EQUAL(s.str(), correct.str());
}

// IMPLEMENT YOUR TEST FUNCTIONS HERE
// You are encouraged to use any functions from Image_test_helpers.hpp as needed.
TEST(Image_1x1)
{
  Image img;
  Pixel red = {255, 0, 0};
  Image_init(&img, 1, 1);
  Image_set_pixel(&img, 0, 0, red);

  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 0), red));
}

TEST(Image_one_dimensional_print_horizontal)
{
  Image img;
  //Pixel red = {255, 0, 0};
  // We do need the space and newline for the test to pass
  string input = "P3\n2 1\n255\n0 0 255 0 255 0 \n";
  istringstream ss_input(input);
  Image_init(&img, ss_input);
  
  ostringstream ss_output; 
  Image_print(&img, ss_output);
  Image_print(&img, cout);
  ASSERT_EQUAL(ss_output.str(), input);
}
TEST(Image_one_dimensional_print_vertical)
{
  Image img;
  // We do need the space and newline for the test to pass
  string input = "P3\n1 2\n255\n0 0 255 \n0 255 0 \n";
  istringstream ss_input(input);
  Image_init(&img, ss_input);
  
  ostringstream ss_output; 
  Image_print(&img, ss_output);
  ASSERT_EQUAL(ss_output.str(), input);
}
TEST(Image_one_dimensional_edit_horizontal)
{
  Image img;
  Pixel red = {255, 0, 0};
  string expected = "P3\n2 1\n255\n12 234 233 255 0 0 \n";

  Image_init(&img, 2, 1);
  Image_fill(&img, {12, 234, 233});
  Image_set_pixel(&img, 0, 1, red);
  ostringstream ss_output;
  Image_print(&img, ss_output);
  ASSERT_EQUAL(ss_output.str(), expected);
}
TEST(Image_one_dimensional_edit_vertical)
{
  Image img;
  Pixel red = {255, 0, 0};
  string expected = "P3\n1 2\n255\n12 234 233 \n255 0 0 \n";

  Image_init(&img, 1, 2);
  Image_fill(&img, {12, 234, 233});
  Image_set_pixel(&img, 1, 0, red);
  ostringstream ss_output;
  Image_print(&img, ss_output);
  ASSERT_EQUAL(ss_output.str(), expected);
}
TEST(Image_height_basic)
{
  Image img;
  string input = "P3\n1 2\n255\n0 0 255 \n0 255 0 \n";
  istringstream in(input);
  Image_init(&img, in);
  ASSERT_EQUAL(Image_height(&img), 2);
}
TEST(Image_width_basic)
{
  Image img;
  string input = "P3\n2 1\n255\n0 0 255 \n0 255 0 \n";
  istringstream in(input);
  Image_init(&img, in);
  ASSERT_EQUAL(Image_width(&img), 2);
}
TEST(Image_print_malformed)
{
  Image img;
  string input = "P3\n2 1\n255\n0 0 255 \n0 255 0 \n";
  string expected = "P3\n2 1\n255\n0 0 255 0 255 0 \n";
  istringstream in(input);
  ostringstream out;
  Image_init(&img, in);
  Image_print(&img, out);
  ASSERT_EQUAL(out.str(), expected);
}
TEST(Image_get_malformed)
{
  Image img;
  string input = "P3\n2 1\n255\n0 0 255 \n0 255 0 \n";
  Pixel expected = {0, 255, 0};
  istringstream in(input);
  Image_init(&img, in);
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0, 1), expected));
}
TEST(Image_set_malformed)
{
  Image img;
  string input = "P3\n2 1\n255\n0 0 255 \n0 255 0 \n";
  Pixel expected = {253, 0, 0};
  istringstream in(input);
  Image_init(&img, in);
  Image_set_pixel(&img, 0, 1, {253, 0, 0});
  ASSERT_TRUE(Pixel_equal(Image_get_pixel(&img, 0 , 1), expected));
}
TEST(Image_fill_test_basic)
{
  Image img;
  string input = "P3\n2 1\n255\n0 0 255 \n0 255 0 \n";
  string expected = "P3\n2 1\n255\n255 0 0 255 0 0 \n";
  istringstream in(input);
  ostringstream out;
  Image_init(&img, in);
  Image_fill(&img, {255, 0, 0});
  Image_print(&img, out);
  ASSERT_EQUAL(out.str(), expected);
}
TEST_MAIN() // Do NOT put a semicolon here
