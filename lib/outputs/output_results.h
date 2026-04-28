#ifndef _OUTPUT_RESULTS_H_
#define _OUTPUT_RESULTS_H_

#include <string>
#include <vector>
#include <map>
#include "mesh.h"
#include "matrix.h"

using namespace std;

class OUTPUT_RESULTS
{
protected:
    MESH *mesh;
    map<string, vector<double>> nodal_results;    // Nodal scalar results
    map<string, vector<vector<double>>> vector_results; // Nodal vector results
    map<string, vector<double>> element_results;  // Element scalar results
    string output_file;

public:
    OUTPUT_RESULTS();
    virtual ~OUTPUT_RESULTS();

    void set_mesh(MESH *m) { mesh = m; }
    void set_output_file(string fname) { output_file = fname; }

    // Add nodal scalar results (e.g., temperature, pressure)
    void add_nodal_scalar(string name, const vector<double>& values);

    // Add nodal vector results (e.g., displacement, velocity)
    void add_nodal_vector(string name, const vector<vector<double>>& values);

    // Add element scalar results (e.g., strain energy)
    void add_element_scalar(string name, const vector<double>& values);

    // Compute stresses from displacements
    virtual void compute_stresses();

    // Compute strain energy
    virtual void compute_strain_energy();

    // Smooth results from element centers to nodes
    virtual void smooth_results();

    // Write results to file
    virtual void write_results(string filename);

    // Get results
    const vector<double>& get_nodal_result(string name) const;
};

#endif
