#include "Reader.h"

Reader::Reader()
{
    ;
}

Reader::~Reader()
{
    ;
}

void Reader::loadMesh(MESH *mesh, Parser *parser)
{
    readFile(mesh, parser);
    setConnectivity(mesh);
}

void Reader::setConnectivity(MESH *mesh)
{
    // connectivity: each node to which element it belongs to
    for(int inode=0;inode<mesh->nb_nodes();inode++) {
        NODE *nd = mesh->get_node(inode);
        int node_rk= nd->rank();
        for(int jelem=0;jelem<mesh->nb_elements();jelem++) {
            ELEMENT *elem=mesh->get_element(jelem);
            for(int knode=0;knode<elem->nb_nodes();knode++) {
                if(elem->get_node(knode)->rank()==node_rk) {
                    //Found a node belonging to an element ;
                    nd->add_elements_it_belongs(elem);
                }
            }
        }
    }
}
