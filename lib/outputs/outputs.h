#ifndef _Outputs_H_
#define _Outputs_H_

#include <iostream>
#include <vector>
#include "factory.h"
#include "mesh.h"

using namespace  std;


class Outputs
{
protected:
    string filePath;
public:
    Outputs ();
    virtual ~Outputs();

    virtual void write(MESH *mesh, const vector<double>* solution = nullptr) = 0;
    void setFilePath(string fPath) {filePath = fPath;}
};

#endif
