#ifndef _PARSER_H_
#define _PARSER_H_

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <sstream>

using namespace std;

// parser could be done in python and create objects in C++ with high level entry functions

class Parser
{
protected:
    string filePath;
    map<string, string> data;
    map<string, string> phyElemParams;  // *rho, *mu, etc. from **phyElem line
    vector<pair<string, vector<string>>> bcs; // ordered list; duplicate types allowed

    vector<string> split(const string &s, char delim);

public:
    Parser(string fPath);
    virtual ~ Parser();

    void virtual readInpFile();
    string get_info(const string &s) const;
    const map<string, string>& get_phyelem_params() const { return phyElemParams; }
    vector<pair<string, vector<string>>>* get_bcs() {return &bcs;}
    string getMeshSuffix() const;
};

#endif
