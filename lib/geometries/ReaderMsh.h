#ifndef _READERMSH_H_
#define _READERMSH_H_

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <utility>

#include "Reader.h"
#include "element.h"
#include "mesh.h"

using namespace std;

class ReaderMsh : public Reader
{
protected:
    string filePath;
    vector<double> splitLineDouble(const string &s, char delim);
    vector<string> splitLine(const string &s, char delim);
    vector<int> splitLineInt(const string &s, char delim);
    string findKeyFromBoundaries(int value_to_search, map<string, vector<int> > boundaries);

public:

    ReaderMsh();

    virtual void readFile(MESH *mesh, Parser *parser);

private:
    void readFileMsh2(MESH *mesh, ifstream &myfile, const string &elemType);
    void readFileMsh4(MESH *mesh, ifstream &myfile, const string &elemType);
};

#endif
