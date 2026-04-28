#include "mesh.h"

MESH::MESH()
{
    ;
}

MESH::~MESH()
{
    for (vector< NODE* >::iterator it = nodes.begin() ; it != nodes.end(); ++it)
        delete (*it);
    nodes.clear();

    for (std::vector< ELEMENT* >::iterator it = elements.begin() ; it != elements.end(); ++it)
        delete (*it);
    elements.clear();

    for (std::vector< DOF* >::iterator it = dof.begin() ; it != dof.end(); ++it)
        delete (*it);
    dof.clear();

    map<string, vector<ELEMENT*>>::iterator boundary;
    for (boundary = boundaries.begin(); boundary != boundaries.end(); boundary++)
    {
        for(vector<ELEMENT*>::iterator it = boundary->second.begin(); it != boundary->second.end(); ++it) {
            delete(*it);
        }
    }

}

void MESH::get_nodes(std::vector<int> ids, std::vector<NODE*> &nds)
{
    nds.resize(ids.size());
    for(uint i=0; i<ids.size();i++)
    {
        if(ids[i] < nb_nodes())
            nds[i]=nodes[ids[i]];
        else {
            cout<<"ERROR should stop here ! total nodes "<< nb_nodes() << ", looking for node " << ids[i] << endl;
            //TODO out of range vector (look up docu std::errc:out_range
        }
    }
}

vector<ELEMENT*> * MESH::getBoundaryByName(string name)
{
    map<string, vector<ELEMENT*>>::iterator boundary;
    for (boundary = boundaries.begin(); boundary != boundaries.end(); boundary++)
    {
        if (name == boundary->first)
        {
            return &boundary->second;
        }
    }
    throw invalid_argument("UNABLE to find boundary name in the mesh: " + name);
}

void MESH::assign_boundary_ref_elements(REF_ELEMENT* ref_1d_P1, REF_ELEMENT* ref_1d_P2,
                                        REF_ELEMENT* ref_2d_P1, REF_ELEMENT* ref_2d_P2)
{
    // ref_1d_P1/P2: linear/quadratic in (sdim-1)  (may be 1D or 2D depending on problem)
    // ref_2d_P1/P2: used as fallback for higher-order boundaries
    // Detect spatial dim from first node and assign accordingly
    int sdim = (nb_nodes() > 0) ? get_node(0)->dim() : 2;

    for (auto& kv : boundaries) {
        for (ELEMENT* belem : kv.second) {
            int nn = belem->nb_nodes();
            if (sdim == 2) {
                // 2D problem: boundaries are 1D (SEG2=2, SEG3=3)
                if (nn == 2)      belem->set_ref_element(ref_1d_P1);  // SEG2
                else if (nn == 3) belem->set_ref_element(ref_1d_P2);  // SEG3
            } else {
                // 3D problem: boundaries are 2D (TRI3=3, TRI6=6)
                if (nn == 3)      belem->set_ref_element(ref_2d_P1);  // TRI3
                else if (nn == 6) belem->set_ref_element(ref_2d_P2);  // TRI6
                else if (nn == 4) belem->set_ref_element(ref_2d_P1);  // QUAD4 fallback
            }
        }
    }
}

void MESH::build_elements()
{
    for(uint i=0; i<elements.size(); i++)
        get_element(i)->setup_dofs();
}

void MESH::create_dofs()
{
    if(!dof.empty())
        cerr<<"error list dof not empty something wrong"<<endl;

    map<string,DOF*> tmp;
    map<string,DOF*>::iterator it;
    for(int inode=0;inode<nb_nodes();inode++) {
        NODE *node=get_node(inode);
        tmp.clear();
        vector<ELEMENT*> * elems; elems=node->get_elements_it_belongs();
        for(uint jelem=0;jelem<elems->size();jelem++) {
            ELEMENT *el=(*elems)[jelem];
            for(uint knode=0;knode<el->map_dof_to_node.size();knode++) {
                if(el->map_dof_to_node[knode]->rank()==node->rank()) {
                    string type=el->dof_type[knode];
                    //if(find(tmp.begin(), tmp.end(), type) != tmp.end()) {
                    it = tmp.find(type);
                    if (it != tmp.end()) {
                        /* tmp contains x */
                        DOF *dd=tmp.at(type);
                        el->dof[knode]=dd;
                    } else {
                        /* tmp does not contain x */
                        DOF* d = new DOF(dof.size());
                        dof.push_back(d);
                        tmp.insert( pair<string,DOF*>(type,d) );
                        el->dof[knode]=d;
                    }
                }
            }
        }
    }

    set<int> node_rk; node_rk.clear();
    map<int,vector<string>> types;
    for(int ielem=0;ielem<nb_elements();ielem++) {
        vector<string> dof_type;
        dof_type=get_element(ielem)->dof_type;
        vector<NODE*> map_node;
        map_node=get_element(ielem)->map_dof_to_node;
        for(uint jnode=0;jnode<map_node.size();jnode++) {
            const bool is_in = node_rk.find( map_node[jnode]->rank() ) != node_rk.end();
            if(is_in) {
                //check if associate dof
                vector<string> ty;
                ty=types[map_node[jnode]->rank()];
                vector<string>::iterator it =  ty.begin();
                while(it!=ty.end())
                {
//                    if(it.value_type==dof_type[jnode]){
//                        //dof exist deja il faut le ranger
//                    }
                }
            }

        }
    }
}

void MESH::build_volumes()
{
    for(uint i=0; i<elements.size(); i++)
        get_element(i)->build_volume();
}

void MESH::initializeBoundaries()
{
    // Boundary elements are used for node lookup only (BC application).
    // They have no ref_element and must not be integrated.
}

void MESH::compute_internal_reaction(GLOBAL_MATRIX* K)
{
    for(int ielem=0;ielem<nb_elements();ielem++) {
        ELEMENT *elem=get_element(ielem);
        MATRIX<double> stiff_elem; vector<double> internal_reac;
        stiff_elem.resize(elem->nb_dofs(),elem->nb_dofs());
        stiff_elem.clean();
        internal_reac.resize(elem->nb_dofs());
        elem->compute_internal_reac(stiff_elem, internal_reac);

        // add internal reaction to DOF (K*U)
        vector<double> dof_values = elem->get_dof_values();
        internal_reac = stiff_elem*dof_values;
        elem->set_dof_internal_reaction(internal_reac);

        // store in global rigidity matrix
        K->store(*elem,stiff_elem);
    }
}
