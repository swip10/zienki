#include <iostream>
#include "element.h"
#include "mesh.h"

using namespace std;


class loic
{
public:

	loic() {;}
	virtual ~ loic() {;}
	
    //void hello(MESH *mesh);
    void make_mesh(MESH *mesh);
};
