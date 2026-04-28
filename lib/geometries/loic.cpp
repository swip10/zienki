#include "loic.h"

//void loic::hello(MESH *mesh)
//{
//    cout<<"bonne soiree " <<endl;

//    int nbNode, dim;
//    nbNode=3; dim=2;
//    MATRIX<double> mat = MATRIX<double> (dim,nbNode);
//    mat(0,0)=0;mat(1,0)=0;
//    mat(0,1)=0;mat(1,1)=1;
//    mat(0,2)=0.5;mat(1,2)=0.5;

//    ELEMENT *elem = new ELEMENT(nbNode,dim);
//    elem->set_coord(&mat);
//    mesh->add_elem(elem);

//    mat(0,1)=1;mat(1,1)=0;
//    elem = new ELEMENT(nbNode,dim);
//    elem->set_coord(&mat);
//    mesh->add_elem(elem);

//    mat(0,0)=1;mat(1,0)=1;
//    elem = new ELEMENT(nbNode,dim);
//    elem->set_coord(&mat);
//    mesh->add_elem(elem);

//    mat(0,1)=0;mat(1,1)=1;
//    elem = new ELEMENT(nbNode,dim);
//    elem->set_coord(&mat);
//    mesh->add_elem(elem);
//}

void loic::make_mesh(MESH *mesh)
{

    //  3-------2
    //  |\  _  /|
    //  | \ 2 / |
    //  |_ \ / _|
    //  |3  4  1|
    //  |  / \  |
    //  | / _ \ |
    //  |/  0  \|
    //  0-------1

    int nbNode, dim;
    nbNode=3; dim=2;
    std::vector<double> vec; vec.resize(dim);

    vec[0]=0; vec[1]=0;
    NODE *node=new NODE(&vec);
    mesh->add_node(node);

//    vec[0]=1; vec[1]=0;
    vec[0]=2; vec[1]=-0.3;
    node=new NODE(&vec);
    mesh->add_node(node);

    vec[0]=1; vec[1]=1;
    node=new NODE(&vec);
    mesh->add_node(node);

    vec[0]=0; vec[1]=1;
    node=new NODE(&vec);
    mesh->add_node(node);

//    vec[0]=0.5; vec[1]=0.5;
    vec[0]=0.8; vec[1]=1.;
    node=new NODE(&vec);
    mesh->add_node(node);

    std::vector<NODE*> nds;
    std::vector<int> ids;

    ids.resize(nbNode); ids[0]=0; ids[1]=1; ids[2]=4;
    mesh->get_nodes(ids,nds);
    ELEMENT* elem = Create_Object(ELEMENT,"thermal");
    elem->set_nodes(&nds);
    //ELEMENT *elem=new ELEMENT(&nds);
    mesh->add_elem(elem);

    ids.resize(nbNode); ids[0]=1; ids[1]=2; ids[2]=4;
    mesh->get_nodes(ids,nds);
    elem = Create_Object(ELEMENT,"thermal");
    elem->set_nodes(&nds);
    mesh->add_elem(elem);

    ids.resize(nbNode); ids[0]=2; ids[1]=3; ids[2]=4;
    mesh->get_nodes(ids,nds);
    elem = Create_Object(ELEMENT,"thermal");
    elem->set_nodes(&nds);
    mesh->add_elem(elem);

    ids.resize(nbNode); ids[0]=3; ids[1]=4; ids[2]=0;
    mesh->get_nodes(ids,nds);
    elem = Create_Object(ELEMENT,"thermal");
    elem->set_nodes(&nds);
    //elem=new ELEMENT(&nds);
    mesh->add_elem(elem);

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
