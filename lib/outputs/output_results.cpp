#include "output_results.h"
#include <iostream>
#include <fstream>

OUTPUT_RESULTS::OUTPUT_RESULTS() : mesh(nullptr), output_file("results.vtu")
{
}

OUTPUT_RESULTS::~OUTPUT_RESULTS()
{
}

void OUTPUT_RESULTS::add_nodal_scalar(string name, const vector<double>& values)
{
    nodal_results[name] = values;
}

void OUTPUT_RESULTS::add_nodal_vector(string name, const vector<vector<double>>& values)
{
    vector_results[name] = values;
}

void OUTPUT_RESULTS::add_element_scalar(string name, const vector<double>& values)
{
    element_results[name] = values;
}

void OUTPUT_RESULTS::compute_stresses()
{
    if (!mesh) {
        cerr << "Error: Mesh not set for output results" << endl;
        return;
    }

    cout << "Computing stresses..." << endl;

    int n_elements = mesh->nb_elements();
    vector<double> stress_xx(n_elements, 0.0);
    vector<double> stress_yy(n_elements, 0.0);
    vector<double> stress_zz(n_elements, 0.0);

    // Compute stresses for each element
    for (int e = 0; e < n_elements; e++) {
        ELEMENT *elem = mesh->get_element(e);
        if (!elem) continue;

        // Get element strain and compute stress via constitutive law
        // This would use the material properties
        stress_xx[e] = 0.0;  // Placeholder
        stress_yy[e] = 0.0;
        stress_zz[e] = 0.0;
    }

    add_element_scalar("stress_xx", stress_xx);
    add_element_scalar("stress_yy", stress_yy);
    add_element_scalar("stress_zz", stress_zz);
}

void OUTPUT_RESULTS::compute_strain_energy()
{
    cout << "Computing strain energy..." << endl;

    int n_elements = mesh->nb_elements();
    vector<double> strain_energy(n_elements, 0.0);

    for (int e = 0; e < n_elements; e++) {
        ELEMENT *elem = mesh->get_element(e);
        if (!elem) continue;

        // Compute strain energy for this element
        // U = 0.5 * u^T * K * u
        strain_energy[e] = 0.0;  // Placeholder
    }

    add_element_scalar("strain_energy", strain_energy);
}

void OUTPUT_RESULTS::smooth_results()
{
    if (!mesh) return;

    cout << "Smoothing results from elements to nodes..." << endl;

    int n_nodes = mesh->nb_nodes();

    for (auto& [result_name, element_vals] : element_results) {
        vector<double> nodal_vals(n_nodes, 0.0);
        vector<int> node_count(n_nodes, 0);

        // Average element values to nodes
        for (int e = 0; e < mesh->nb_elements(); e++) {
            ELEMENT *elem = mesh->get_element(e);
            if (!elem) continue;

            double avg_value = element_vals[e];
            for (int n = 0; n < elem->nb_nodes(); n++) {
                NODE *node = elem->get_node(n);
                // Use node index to accumulate and count
                nodal_vals[n] += avg_value;
                node_count[n]++;
            }
        }

        // Divide by count to get average
        for (int n = 0; n < n_nodes; n++) {
            if (node_count[n] > 0) {
                nodal_vals[n] /= node_count[n];
            }
        }

        add_nodal_scalar(result_name + "_smoothed", nodal_vals);
    }
}

void OUTPUT_RESULTS::write_results(string filename)
{
    if (!mesh) {
        cerr << "Error: Mesh not set" << endl;
        return;
    }

    cout << "Writing results to file: " << filename << endl;

    ofstream outfile(filename);
    if (!outfile.is_open()) {
        cerr << "Error: Could not open output file" << endl;
        return;
    }

    // Write header
    outfile << "# FEM Results Output" << endl;
    outfile << "# Nodal Results:" << endl;
    for (auto& [name, values] : nodal_results) {
        outfile << "# " << name << ": " << values.size() << " values" << endl;
    }

    outfile << "# Element Results:" << endl;
    for (auto& [name, values] : element_results) {
        outfile << "# " << name << ": " << values.size() << " values" << endl;
    }

    outfile.close();
    cout << "Results written successfully" << endl;
}

const vector<double>& OUTPUT_RESULTS::get_nodal_result(string name) const
{
    static vector<double> empty;
    auto it = nodal_results.find(name);
    if (it != nodal_results.end()) {
        return it->second;
    }
    return empty;
}
