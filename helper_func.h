#ifndef HELPER_FUNC_H
#define HELPER_FUNC_H

#include <vector>
#include <memory>
#include <string> 
#include "shape.h" 

class Helper_func {
public:
    static std::vector<std::shared_ptr<Shape>> load(std::string filename); // helper function for parsing the selected file and getting vector containing the shapes
    
    static void save(std::string filename, const std::vector<std::shared_ptr<Shape>>& shapes); // converts the canvas state into svg string
    
    static std::shared_ptr<Shape> str_to_shape(std::string line); // converts the svg string for a shape into actual pointer with all those details
};

#endif