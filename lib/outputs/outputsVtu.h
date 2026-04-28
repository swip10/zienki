#ifndef _OutputsVtu_H_
#define _OutputsVtu_H_

#include <vector>
#include "outputs.h"

using namespace std;

class OutputsVtu : public Outputs
{
protected:

public:
    OutputsVtu ();
    // virtual ~OutputsVtu();

    virtual void write(MESH *mesh, const vector<double>* solution = nullptr) override;
};

#endif
