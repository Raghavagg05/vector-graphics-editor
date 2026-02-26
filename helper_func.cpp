#include "helper_func.h"
#include "line.h"
#include "rect.h"
#include "circle.h"
#include "round_rect.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include <fstream>
#include <iostream>
#include <sstream>

std::shared_ptr<Shape> Helper_func::str_to_shape(std::string text){
    int i=0;
    while(i<text.size()&&text[i]!='<')i++;
    i++;
    std::string sh = "";
    while(i<text.size()&&(text[i]!='>' && text[i]!=' ')){
        sh+=text[i];
        i++;
    }
        
    std::shared_ptr<Shape> new_shape;

    if (sh == "rect") {
        if (text.find("rx=") != std::string::npos) new_shape = std::make_shared<Round_rect>(Point(0,0), Point(0,0));
        else new_shape = std::make_shared<Rect>(Point(0,0), Point(0,0));
    }
    else if (sh == "circle") {new_shape = std::make_shared<Circle>(Point(0,0), Point(0,0));}
    else if (sh == "line") {new_shape = std::make_shared<Line>(Point(0,0), Point(0,0));}
    else if (sh == "text") {new_shape = std::make_shared<Text>(Point(0,0), "");}
    else if (sh == "polyline") {new_shape = std::make_shared<Freehand>(Point(0,0)); }
    else if (sh == "polygon") {new_shape = std::make_shared<Hexagon>(Point(0,0), Point(0,0));}
    
    if (new_shape != nullptr) { new_shape->set_details(text, i);}
    return new_shape;
}

std::vector<std::shared_ptr<Shape>> Helper_func::load(std::string filename) {
    std::vector<std::shared_ptr<Shape>> res;
    std::ifstream file(filename);
    
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line.find("<svg") != std::string::npos || line.find("</svg>") != std::string::npos) continue;
            auto s = str_to_shape(line);
            if (s) res.push_back(s);
        }
        file.close();
    }
    return res;
}

void Helper_func::save(std::string filename, const std::vector<std::shared_ptr<Shape>>& shapes) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << "<svg width=\"800\" height=\"600\" xmlns=\"http://www.w3.org/2000/svg\">\n";
        for (const auto& shape : shapes) {
            file << shape->get_details() << "\n";
        }
        file << "</svg>";
        file.close();
    }
}