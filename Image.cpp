#include <cassert>
#include "Image.hpp"

// REQUIRES: img points to an Image
//           0 < width && 0 < height
// MODIFIES: *img
// EFFECTS:  Initializes the Image with the given width and height, with
//           all pixels initialized to RGB values of 0.
void Image_init(Image* img, int width, int height) {
  assert(0 < width && 0 < height);
  img->width = width;
  img->height = height;
  Matrix_init(&img->red_channel, width, height);
  Matrix_init(&img->green_channel, width, height);
  Matrix_init(&img->blue_channel, width, height);
}

// REQUIRES: img points to an Image
//           is contains an image in PPM format without comments
//           (any kind of whitespace is ok)
// MODIFIES: *img, is
// EFFECTS:  Initializes the Image by reading in an image in PPM format
//           from the given input stream.
// NOTE:     See the project spec for a discussion of PPM format.
void Image_init(Image* img, std::istream& is) {
  // First line checks if it is a PPM file, asserts that it is
  std::string isPpm = "P3";
  std::string maybePpm;
  is >> maybePpm;
  assert(maybePpm == isPpm); 
  // Next two lines are width and height
  int &width = img->width;
  int &height = img->height; 
  is >> img->width;
  is >> img->height;
  Matrix_init(&img->red_channel, width, height);
  Matrix_init(&img->green_channel, width, height);
  Matrix_init(&img->blue_channel, width, height);
  int increment_row = 0;
  int increment_column = 0; 
  
  // Skip the maximum 255 above the actual data 
   
  int skip;
  is >> skip;
  
  // Do the rest of the data
  while(is)
  {
    is >> *Matrix_at(&img->red_channel, increment_row, increment_column);
    is >> *Matrix_at(&img->green_channel, increment_row, increment_column);
    is >> *Matrix_at(&img->blue_channel, increment_row, increment_column);
    increment_column++;
    
    if(increment_column == width)
    {
      increment_row++;
      increment_column = 0;
    }
    if(increment_row == height)
    {
      break;
    }
  }
}

// REQUIRES: img points to a valid Image
// MODIFIES: os
// EFFECTS:  Writes the image to the given output stream in PPM format.
//           You must use the kind of whitespace specified here.
//           First, prints out the header for the image like this:
//             P3 [newline]
//             WIDTH [space] HEIGHT [newline]
//             255 [newline]
//           Next, prints out the rows of the image, each followed by a
//           newline. Each pixel in a row is printed as three ints
//           for its red, green, and blue components, in that order. Each
//           int is followed by a space. This means that there will be an
//           "extra" space at the end of each line. See the project spec
//           for an example.
void Image_print(const Image* img, std::ostream& os) {
  os << "P3\n";
  os << Image_width(img) << " " << Image_height(img) << "\n";
  os << "255\n";
  for(int i = 0; i < Image_height(img); i++)
  {
    for(int j = 0; j < Image_width(img); j++)
    {
      // Ask about whether or not this is acceptable
      os << Image_get_pixel(img, i, j).r << " ";
      os << Image_get_pixel(img, i, j).g << " ";
      os << Image_get_pixel(img, i, j).b << " ";
    }
    os << "\n";
  }
}

// REQUIRES: img points to a valid Image
// EFFECTS:  Returns the width of the Image.
int Image_width(const Image* img) {
  return img->width;
}

// REQUIRES: img points to a valid Image
// EFFECTS:  Returns the height of the Image.
int Image_height(const Image* img) {
  return img->height;
}

// REQUIRES: img points to a valid Image
//           0 <= row && row < Image_height(img)
//           0 <= column && column < Image_width(img)
// EFFECTS:  Returns the pixel in the Image at the given row and column.
Pixel Image_get_pixel(const Image* img, int row, int column) {
  assert(0 <= row && row < Image_height(img)); 
  assert(0 <= column && column < Image_width(img));

  Pixel pix;
  pix.r = *Matrix_at(&img->red_channel, row, column);
  pix.g = *Matrix_at(&img->green_channel, row, column);
  pix.b = *Matrix_at(&img->blue_channel, row, column);
  return pix;
}

// REQUIRES: img points to a valid Image
//           0 <= row && row < Image_height(img)
//           0 <= column && column < Image_width(img)
// MODIFIES: *img
// EFFECTS:  Sets the pixel in the Image at the given row and column
//           to the given color.
void Image_set_pixel(Image* img, int row, int column, Pixel color) {
  assert(0 <= row && row < Image_height(img));
  assert(0 <= column && column < Image_width(img));

  *Matrix_at(&img -> red_channel, row, column) = color.r;
  *Matrix_at(&img -> green_channel, row, column) = color.g;
  *Matrix_at(&img -> blue_channel, row, column) = color.b;
}

// REQUIRES: img points to a valid Image
// MODIFIES: *img
// EFFECTS:  Sets each pixel in the image to the given color.
void Image_fill(Image* img, Pixel color) {
  for(int i = 0; i < Image_height(img); ++i)
  {
    for(int j = 0; j < Image_width(img); ++j)
    {
      Image_set_pixel(img, i, j, color);
    }
  }
}
