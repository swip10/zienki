#ifndef _MATERIAL_H_
#define _MATERIAL_H_

#include <vector>
#include <string>
#include <map>
#include "matrix.h"

using namespace std;

class MATERIAL
{
protected:
    int mat_id;
    string mat_name;
    map<string, double> properties;

public:
    MATERIAL();
    virtual ~MATERIAL();

    void set_id(int id) { mat_id = id; }
    int get_id() const { return mat_id; }

    void set_name(string name) { mat_name = name; }
    string get_name() const { return mat_name; }

    void set_property(string prop_name, double value) { 
        properties[prop_name] = value; 
    }

    double get_property(string prop_name) const {
        auto it = properties.find(prop_name);
        if (it != properties.end()) return it->second;
        return 0.0;
    }

    // Generic constitutive relation: stress = C * strain
    virtual void compute_stress(const vector<double>& strain, vector<double>& stress) const;
    
    // Tangent stiffness matrix
    virtual void get_stiffness_matrix(MATRIX<double>& C) const;

};

#endif
