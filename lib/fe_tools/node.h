#ifndef _NODE_H_
#define _NODE_H_

#include "factory.h"
#include "matrix.h"
#include "element.h"

class ELEMENT;

class NODE
{
protected:
    vector<double> coords;
    int _rank; //id in mesh vector
    vector<ELEMENT*> elements; //list of elements the node belongs to
    vector<string> physicalNames;
public:
    NODE ();
    NODE (vector<double> *vec);
    virtual ~NODE() {elements.resize(0);}

    void set_rank(int rk) {_rank=rk;}
    int rank() {return _rank;}
    virtual void set_coord(vector<double> *vec);
    vector<double> get_coords() {return coords;} //copie du vecteur pour eviter des pbs

    int dim() {return coords.size();}
    void print() {
        for(unsigned int i=0; i<coords.size(); i++)
            cout<<coords[i]<<" ";
        cout<<endl;
    }

    void add_elements_it_belongs(ELEMENT* elem) {elements.push_back(elem);}
    vector<ELEMENT*> * get_elements_it_belongs() {return &elements;}

};

#endif
