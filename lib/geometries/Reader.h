#ifndef _READER_H_
#define _READER_H_

#include <iostream>

#include "mesh.h"
#include "element.h"
#include "node.h"
#include "Parser.h"

using namespace std;


class Reader
{
protected:
    string filePath;
public:

    Reader();
    virtual ~ Reader();

    //void hello(MESH *mesh);
    void loadMesh(MESH *mesh, Parser *parser);
    virtual void readFile(MESH *mesh, Parser *parser) = 0;
    virtual void setConnectivity(MESH *mesh);
};

#endif
