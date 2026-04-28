#include <vtkNew.h>
#include <vtkPoints.h>
#include <vtkPointData.h>
#include <vtkDoubleArray.h>
#include <vtkUnstructuredGrid.h>
#include <vtkXMLUnstructuredGridWriter.h>
#include <vtkIdList.h>
#include <vtkCellType.h>

#include <map>
#include <set>
#include "outputsVtu.h"

Declare_Object(Outputs,OutputsVtu,VTU);

OutputsVtu::OutputsVtu() {;}

void OutputsVtu::write(MESH *mesh, const vector<double>* /*solution*/)
{
    if (!mesh) {
        cout << "ERROR: Mesh is NULL in OutputsVtu::write()" << endl;
        return;
    }

    string filename = (filePath != "") ? filePath : "the_file.vtu";

    // ---- Points ----
    vtkNew<vtkPoints> points;
    for (int iNode = 0; iNode < mesh->nb_nodes(); iNode++) {
        NODE* node = mesh->get_node(iNode);
        if (!node) continue;
        vector<double> coords = node->get_coords();
        if (coords.size() == 2)
            points->InsertNextPoint(coords[0], coords[1], 0.);
        else if (coords.size() == 3)
            points->InsertNextPoint(coords[0], coords[1], coords[2]);
        else {
            cout << "ERROR: Node " << iNode << " has coordinate vector of size "
                 << coords.size() << " (expected 2 or 3)" << endl;
            return;
        }
    }

    vtkNew<vtkUnstructuredGrid> unstructuredGrid;
    unstructuredGrid->SetPoints(points);

    // ---- Cells ----
    for (int iElem = 0; iElem < mesh->nb_elements(); iElem++) {
        ELEMENT* elem = mesh->get_element(iElem);
        if (!elem) continue;

        int nb = elem->nb_nodes();
        vtkIdList* ids = vtkIdList::New();
        bool valid = true;
        for (int iN = 0; iN < nb && valid; iN++) {
            NODE* n = elem->get_node(iN);
            if (n) ids->InsertNextId(n->rank());
            else    valid = false;
        }
        if (valid) {
            if      (nb == 3)  unstructuredGrid->InsertNextCell(VTK_TRIANGLE,            ids);
            else if (nb == 6)  unstructuredGrid->InsertNextCell(VTK_QUADRATIC_TRIANGLE,  ids);
            else if (nb == 4)  unstructuredGrid->InsertNextCell(VTK_TETRA,               ids);
            else if (nb == 10) unstructuredGrid->InsertNextCell(VTK_QUADRATIC_TETRA,     ids);
        }
        ids->Delete();
    }

    // ---- Build node → DOF-type → value map via dof_value() ----
    // Iterates elements → element DOFs → dof_value()
    map<int, map<string, double>> node_vals;  // node_rank → {type → value}

    for (int iElem = 0; iElem < mesh->nb_elements(); iElem++) {
        ELEMENT* elem = mesh->get_element(iElem);
        if (!elem) continue;
        for (uint iD = 0; iD < elem->dof.size(); iD++) {
            if (iD >= elem->dof_type.size() || iD >= elem->map_dof_to_node.size()) continue;
            DOF*  d    = elem->dof[iD];
            NODE* node = elem->map_dof_to_node[iD];
            if (!d || !node) continue;
            node_vals[node->rank()][elem->dof_type[iD]] = d->dof_value();
        }
    }

    // ---- Interpolate lower-order fields at mid-edge nodes of higher-order elements ----
    // For elements where a field is P1 on a P2 mesh (e.g. P2/P1 Taylor-Hood pressure),
    // mid-edge nodes have no DOF for that field. Interpolate from corner values.
    // TRI6:  corners {0,1,2},   mid-edge {3→(0,1), 4→(1,2), 5→(2,0)}
    // TET10: corners {0,1,2,3}, mid-edge {4→(0,1), 5→(1,2), 6→(0,2), 7→(0,3), 8→(1,3), 9→(2,3)}
    for (int iElem = 0; iElem < mesh->nb_elements(); iElem++) {
        ELEMENT* elem = mesh->get_element(iElem);
        if (!elem) continue;

        int nn = elem->nb_nodes();
        int n_corners, n_midedge;
        int edge_table[6][2];  // max 6 mid-edge nodes (TET10)
        if (nn == 6) {
            n_corners = 3; n_midedge = 3;
            edge_table[0][0]=0; edge_table[0][1]=1;  // node 3
            edge_table[1][0]=1; edge_table[1][1]=2;  // node 4
            edge_table[2][0]=2; edge_table[2][1]=0;  // node 5
        } else if (nn == 10) {
            n_corners = 4; n_midedge = 6;
            edge_table[0][0]=0; edge_table[0][1]=1;  // node 4
            edge_table[1][0]=1; edge_table[1][1]=2;  // node 5
            edge_table[2][0]=0; edge_table[2][1]=2;  // node 6
            edge_table[3][0]=0; edge_table[3][1]=3;  // node 7
            edge_table[4][0]=1; edge_table[4][1]=3;  // node 8
            edge_table[5][0]=2; edge_table[5][1]=3;  // node 9
        } else {
            continue;  // P1 elements — nothing to interpolate
        }

        // Check each DOF field type for lower-order interpolation
        set<string> checked;
        for (uint iD = 0; iD < elem->dof_type.size(); iD++) {
            const string& ft = elem->dof_type[iD];
            if (checked.count(ft)) continue;
            checked.insert(ft);
            if (elem->get_field_order(ft) >= 2) continue;  // P2 field — no interpolation needed

            // This field is P1 on a P2 element: interpolate at mid-edge nodes
            for (int e = 0; e < n_midedge; e++) {
                NODE* mid_node = elem->get_node(n_corners + e);
                NODE* c0 = elem->get_node(edge_table[e][0]);
                NODE* c1 = elem->get_node(edge_table[e][1]);
                if (!mid_node || !c0 || !c1) continue;
                int mr = mid_node->rank();
                if (node_vals.count(mr) && node_vals[mr].count(ft)) continue;
                double v0 = 0.0, v1 = 0.0;
                if (node_vals.count(c0->rank()) && node_vals[c0->rank()].count(ft))
                    v0 = node_vals[c0->rank()][ft];
                if (node_vals.count(c1->rank()) && node_vals[c1->rank()].count(ft))
                    v1 = node_vals[c1->rank()][ft];
                node_vals[mr][ft] = 0.5 * (v0 + v1);
            }
        }
    }

    // ---- Detect which field families are present ----
    bool has_velocity    = false;
    bool has_pressure    = false;
    bool has_displacement = false;
    bool has_temperature  = false;
    for (auto& [rk, dm] : node_vals) {
        if (!has_velocity    && (dm.count("VX") || dm.count("VY") || dm.count("VZ"))) has_velocity    = true;
        if (!has_pressure    &&  dm.count("P"))                                         has_pressure    = true;
        if (!has_displacement && (dm.count("UX") || dm.count("UY") || dm.count("UZ"))) has_displacement = true;
        if (!has_temperature  &&  dm.count("TP"))                                       has_temperature  = true;
    }

    int nb_nodes = mesh->nb_nodes();

    if (has_velocity) {
        vtkNew<vtkDoubleArray> vel;
        vel->SetName("Velocity");
        vel->SetNumberOfComponents(3);
        vel->SetNumberOfTuples(nb_nodes);
        for (int iN = 0; iN < nb_nodes; iN++) {
            auto it = node_vals.find(iN);
            if (it != node_vals.end()) {
                auto& dm = it->second;
                vel->SetTuple3(iN,
                    dm.count("VX") ? dm.at("VX") : 0.0,
                    dm.count("VY") ? dm.at("VY") : 0.0,
                    dm.count("VZ") ? dm.at("VZ") : 0.0);
            } else {
                vel->SetTuple3(iN, 0.0, 0.0, 0.0);
            }
        }
        unstructuredGrid->GetPointData()->AddArray(vel);
    }

    if (has_pressure) {
        vtkNew<vtkDoubleArray> pres;
        pres->SetName("Pressure");
        pres->SetNumberOfComponents(1);
        pres->SetNumberOfTuples(nb_nodes);
        for (int iN = 0; iN < nb_nodes; iN++) {
            auto it = node_vals.find(iN);
            double p = (it != node_vals.end() && it->second.count("P")) ? it->second.at("P") : 0.0;
            pres->SetValue(iN, p);
        }
        unstructuredGrid->GetPointData()->AddArray(pres);
    }

    if (has_displacement) {
        vtkNew<vtkDoubleArray> disp;
        disp->SetName("Displacement");
        disp->SetNumberOfComponents(3);
        disp->SetNumberOfTuples(nb_nodes);
        for (int iN = 0; iN < nb_nodes; iN++) {
            auto it = node_vals.find(iN);
            if (it != node_vals.end()) {
                auto& dm = it->second;
                disp->SetTuple3(iN,
                    dm.count("UX") ? dm.at("UX") : 0.0,
                    dm.count("UY") ? dm.at("UY") : 0.0,
                    dm.count("UZ") ? dm.at("UZ") : 0.0);
            } else {
                disp->SetTuple3(iN, 0.0, 0.0, 0.0);
            }
        }
        unstructuredGrid->GetPointData()->AddArray(disp);
    }

    if (has_temperature) {
        vtkNew<vtkDoubleArray> temp;
        temp->SetName("Temperature");
        temp->SetNumberOfComponents(1);
        temp->SetNumberOfTuples(nb_nodes);
        for (int iN = 0; iN < nb_nodes; iN++) {
            auto it = node_vals.find(iN);
            double t = (it != node_vals.end() && it->second.count("TP")) ? it->second.at("TP") : 0.0;
            temp->SetValue(iN, t);
        }
        unstructuredGrid->GetPointData()->AddArray(temp);
    }

    // ---- Write ----
    vtkNew<vtkXMLUnstructuredGridWriter> writer;
    writer->SetFileName(filename.c_str());
    writer->SetInputData(unstructuredGrid);
    if (!writer->Write())
        cout << "ERROR: Failed to write VTU file: " << filename << endl;
    else
        cout << "VTU file written: " << filename << endl;
}

