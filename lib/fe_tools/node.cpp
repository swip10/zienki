#include "node.h"

NODE::NODE(): _rank(-1) {elements.resize(0);}

NODE::NODE(std::vector<double> *vec) {
    for(vector<double>::iterator it = vec->begin(); it != vec->end(); ++it) {
        coords.push_back(*it);
    }
    elements.resize(0);
}

void NODE::set_coord(std::vector<double> *vec) { coords=*vec; }
