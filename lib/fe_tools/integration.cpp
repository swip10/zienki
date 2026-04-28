#include "integration.h"

INTEGRATION::INTEGRATION() {}

INTEGRATION::~INTEGRATION()
{
    for (std::vector< GAUSS_POINT* >::iterator it = gp.begin() ; it != gp.end(); ++it)
        delete (*it);
    gp.clear();
}

void INTEGRATION::set_ref_element(REF_ELEMENT *ref_el) {
    ref_elem=ref_el;
    int nb_GaussPts = ref_elem->number_ref_gauss();
    gp.resize(nb_GaussPts);
    for(int iGp=0;iGp<nb_GaussPts;iGp++) {
        if(gp[iGp])
            delete gp[iGp];
        gp[iGp]= new GAUSS_POINT;
    }
}

void INTEGRATION::start(MATRIX<double> &coords) {
    current_ip=0;
    cgp=gp[current_ip];
    compute_jacob(coords);
}

void INTEGRATION::start_boundary(MATRIX<double> &coords, int phys_dim) {
    current_ip=0;
    cgp=gp[current_ip];
    compute_jacob_boundary(coords, phys_dim);
}

void INTEGRATION::next(MATRIX<double> &coords) {
    current_ip ++;
    if((unsigned) current_ip>gp.size()-1){
        return;
    }
    cgp=gp[current_ip];
    compute_jacob(coords);
}

void INTEGRATION::next_boundary(MATRIX<double> &coords, int phys_dim) {
    current_ip ++;
    if((unsigned) current_ip>gp.size()-1){
        return;
    }
    cgp=gp[current_ip];
    compute_jacob_boundary(coords, phys_dim);
}

void INTEGRATION::start() {
    current_ip=0;
    cgp=gp[current_ip];
//    cout<<"je suis dans start "<< gp.size() << "current ip "<< current_ip <<endl;
}

void INTEGRATION::next() {
    current_ip ++;
    if ((unsigned) current_ip < gp.size())
        cgp=gp[current_ip];
//    cout<<"je suis dans next "<< current_ip<<endl;
}

int INTEGRATION::ok() {
//    cout<<"je suis dans ok "<< current_ip<< " out of " << gp.size() <<endl;
    if((unsigned) current_ip>gp.size()-1)
        return 0;
    else
        return 1;
}

void INTEGRATION::compute_jacob(MATRIX<double> &coords)
{
    //coords.print();
    double detJacob; int d=dim(); int nb_sh=nb_shapes();
    eigen::CMatrix jacob = eigen::CMatrix(d,d);
//cout <<"current ip "<<current_ip<<endl;
    MATRIX<double> dS =  MATRIX<double>(d,nb_sh);
    dS=ref_elem->get_ref_gp(current_ip)->dS();
//dS.print();
//cout<<"rien a montrer "<<endl;
    for(int i=0;i<d;i++) {
        for(int j=0; j<d; j++) {
            jacob(i,j)=0;
            for(int k=0;k<nb_sh;k++) {
                jacob(i,j)+=dS(i,k)*coords(j,k);
            }
        }
    }
    eigen::CMatrix inv = eigen::InverseAndTransposeMatrix(jacob);
    detJacob = eigen::determinant(jacob);

//    cout<<"jacob matrix "<<endl;
//    for(int i=0;i<d;i++) {
//        for(int j=0; j<d; j++) {
//            cout<<jacob(i,j);
//        }
//        cout<<endl;
//    }
//    cout <<endl << " inv matrix "<<endl;
//    for(int i=0;i<d;i++) {
//        for(int j=0; j<d; j++) {
//            cout<<inv(j,i);
//        }
//        cout<<endl;
//    }

    //compute dshape function for the real element
    MATRIX<double> gDS = MATRIX<double>(d,nb_sh);
    for(int i=0;i<d;i++) {
        for(int j=0;j<nb_sh; j++) {
            gDS(i,j)=0;
            for(int k=0;k<d;k++){
                gDS(i,j)+=inv(k,i)*dS(k,j);
            }
        }
    }
    //gDS.print();

    //compute volume
    double vol=ref_elem->get_ref_gp(current_ip)->weight()*fabs(detJacob);

    cgp->set_detJacob(detJacob);
    cgp->set_dshape(gDS);
    cgp->set_volume(vol);
}

void INTEGRATION::compute_jacob_boundary(MATRIX<double> &coords, int phys_dim)
{
    // Boundary element: ref_dim < phys_dim.
    // ref_dim=1 in 2D/3D (curves): detJ = ||dx/dxi||
    // ref_dim=2 in 3D (surfaces):  detJ = ||dx/dxi1 x dx/dxi2||
    int ref_dim = dim();
    int nb_sh = nb_shapes();
    MATRIX<double> dS = ref_elem->get_ref_gp(current_ip)->dS(); // ref_dim x nb_sh

    // Compute tangent vectors: t_a[i] = sum_k dN_k/dxi_a * x_i_k
    // tangents is phys_dim x ref_dim
    double tangents[3][2] = {};
    for (int a = 0; a < ref_dim; a++) {
        for (int i = 0; i < phys_dim; i++) {
            for (int k = 0; k < nb_sh; k++)
                tangents[i][a] += dS(a, k) * coords(i, k);
        }
    }

    double detJacob;
    if (ref_dim == 1) {
        // Curve in 2D or 3D: detJ = ||t||
        double norm2 = 0.0;
        for (int i = 0; i < phys_dim; i++)
            norm2 += tangents[i][0] * tangents[i][0];
        detJacob = sqrt(norm2);
    }
    else if (ref_dim == 2 && phys_dim == 3) {
        // Surface in 3D: detJ = ||t1 x t2||
        double cx = tangents[1][0] * tangents[2][1] - tangents[2][0] * tangents[1][1];
        double cy = tangents[2][0] * tangents[0][1] - tangents[0][0] * tangents[2][1];
        double cz = tangents[0][0] * tangents[1][1] - tangents[1][0] * tangents[0][1];
        detJacob = sqrt(cx * cx + cy * cy + cz * cz);
    }
    else {
        // Fallback (should not happen)
        detJacob = 1.0;
    }

    double vol = ref_elem->get_ref_gp(current_ip)->weight() * detJacob;
    cgp->set_detJacob(detJacob);
    cgp->set_volume(vol);
}

