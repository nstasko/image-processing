#include <iostream>
#include <fstream>
#include <string>
#include "processing.hpp"
using namespace std;

int main(int argc, char** argv) {
  if((argc != 4 && argc != 5))
  {
    cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]\n"
    << "WIDTH and HEIGHT must be less than or equal to original" << endl;
    return 1;
  }
  string filename_in = argv[1];
  string filename_out = argv[2];
  Image image_to_edit;
  ifstream fin(filename_in);
  ofstream fout(filename_out);
  int width = stoi(argv[3]);
  int height = stoi(argv[4]);
  
  Image_init(&image_to_edit, fin);

  if((height > Image_height(&image_to_edit) || (width > Image_width(&image_to_edit))))
  {
    cout << "Usage: resize.exe IN_FILENAME OUT_FILENAME WIDTH [HEIGHT]\n"
    << "WIDTH and HEIGHT must be less than or equal to original" << endl;
    return 1;
  }
  if(!fin)
  {
    cout << "Error opening file: " << filename_in << endl;
    return -1; 
  }
  
  if(argc == 4)
  {
    seam_carve_width(&image_to_edit, width);
    Image_print(&image_to_edit, fout);
    return 0;
  }

  if(argc == 5)
  {
    seam_carve(&image_to_edit, width, height);
    Image_print(&image_to_edit, fout);
    return 0;
  }
}
