#include "homemade_interface.h"

Declare_Object(GLOBAL_MATRIX,HOMEMADE_INTERFACE,default);

int HOMEMADE_INTERFACE::position_sparse(int col,int begin,int end,int* not_null)
{
    //  Position of column "col" in line "row" after pos="begin"
    //  and before pos="end"
    //  Returns position in global sparse profile
    //  Returns -1 if not found
    //  Returns -2 row is exhausted

    if(not_null[end]<col) return -2;
    else if(not_null[end]==col) return end;

    if(not_null[begin]>col) return -1;
    else if(not_null[begin]==col) return begin;

    int pointer=begin+(end-begin)/2;
    while(pointer>begin) {
        if(not_null[pointer]==col) return pointer;
        else if(not_null[pointer]<col) begin=pointer;
        else end=pointer;
        pointer=begin+(end-begin)/2;
    }
    return -1;
}

bool HOMEMADE_INTERFACE::factorize_sparse(int nsym,int dim,int* column_pointers,
                                          int* not_null,int* begin_search,double* upper_triangle,
                                          double* lower_triangle, int* inverse_dof_order, INFO *info)
{
    /*
      j       i
  j : x   x           x x    x


  i:          x     x   x    x
*/

    int i,j,k,pos,id,ip,jp,ibeg,iend,jend;
    int inum=0,jnum=0;
    double u,uu,v;v=1.;

    if (info) {
        info->diagnostic="";
        info->piv_min=DBL_MAX;
        info->piv_max=-DBL_MAX;
        info->apiv_min=DBL_MAX;
        info->apiv_max=0.;
    }

    ibeg=0;
    for(i=0;i<dim;i++) {
        iend=column_pointers[i+1];
        if((iend-ibeg)==1) begin_search[i]=-2;
        begin_search[i]=ibeg+1;
        ibeg=iend;
    }

    //
    // Non-symmetric case
    //
    if (nsym) {
        for(i=0;i<dim;i++) {
            id=column_pointers[i];
            iend=column_pointers[i+1]-1;
            for(j=0;j<i;j++) {

                //      FIX ME : begin with first non exhausted j line
                if(begin_search[j]==-2) continue;
                jend=column_pointers[j+1]-1;
                pos=position_sparse(i,begin_search[j],jend,not_null);
                if(pos<0) {
                    if(pos==-2) begin_search[j]=-2;
                    continue;
                }
                if(begin_search[j]<jend) begin_search[j]+=1;
                else begin_search[j]=-2;

                u=lower_triangle[pos];
                uu=upper_triangle[pos];
                v=upper_triangle[id]-u*uu;

                upper_triangle[id]=v;
                if(id==iend) continue;
                ip=id+1;
                if(pos==jend) continue;
                jp=pos+1;
                inum=not_null[ip]; jnum=not_null[jp];
                for(;;) {
                    if(inum==jnum) {
                        upper_triangle[ip]-=u*upper_triangle[jp];
                        lower_triangle[ip]-=uu*lower_triangle[jp];
                        if(ip==iend||jp==jend) break;
                        inum=not_null[++ip];
                        jnum=not_null[++jp];
                    }
                    else if(inum>jnum) {
                        if(jp==jend) break;
                        jnum=not_null[++jp];
                    }
                    else {
                        if(ip==iend) break;
                        inum=not_null[++ip];
                    }
                }
            }
            v=upper_triangle[id];
            if (info) {
                if (v>info->piv_max) info->piv_max=v;
                if (v<info->piv_min) info->piv_min=v;
                if (fabs(v)<info->apiv_min) info->apiv_min=fabs(v);
                if (fabs(v)>info->apiv_max) info->apiv_max=fabs(v);
            }
            if(fabs(v)<1.e-15) {
                cout<<"Null pivot during sparse factorization: ";
                cout<<i<<"  "<<inverse_dof_order<<endl;
                return (false);
            }
            for(k=id+1;k<=iend;k++) lower_triangle[k]/=v;
        }
    }
    else {
        //  Symmetric case
        for(i=1;i<dim;i++) {
            id=column_pointers[i];
            iend=column_pointers[i+1]-1;
            for(j=0;j<i;j++) {

                //      FIX ME : begin with first non exhausted j line
                if(begin_search[j]==-2) continue;
                jend=column_pointers[j+1]-1;
                pos=position_sparse(i,begin_search[j],jend,not_null);
                if(pos<0) {
                    if(pos==-2) begin_search[j]=-2;
                    continue;
                }
                if(begin_search[j]<jend) begin_search[j]+=1;
                else begin_search[j]=-2;

                u=-upper_triangle[pos]/upper_triangle[column_pointers[j]];
                v=upper_triangle[id]+u*upper_triangle[pos];
                upper_triangle[id]=v;
                if(id==iend) continue;
                ip=id+1;
                if(pos==jend) continue;
                jp=pos+1;
                inum=not_null[ip]; jnum=not_null[jp];
                for(;;) {
                    if(inum==jnum) {
                        upper_triangle[ip]+=u*upper_triangle[jp];
                        if(ip==iend||jp==jend) break;
                        inum=not_null[++ip]; jnum=not_null[++jp];
                    }
                    else if(inum>jnum) {
                        if(jp==jend) break;
                        jnum=not_null[++jp];
                    }
                    else {
                        if(ip==iend) break;
                        inum=not_null[++ip];
                    }
                }
            }
            if (info) {
                if (v>info->piv_max) info->piv_max=v;
                if (v<info->piv_min) info->piv_min=v;
                if (fabs(v)<info->apiv_min) info->apiv_min=fabs(v);
                if (fabs(v)>info->apiv_max) info->apiv_max=fabs(v);
            }
            if(fabs(upper_triangle[id])<1.e-15) {
                cout<<"Null pivot during sparse factorization: ";
                cout<<i<<"  "<<inverse_dof_order<<endl;
                return (false);
            }
        }
        //   Normalize lines by pivots (faster for triangular resolution)
        ibeg=0;
        for(i=0;i<dim;i++) {
            iend=column_pointers[i+1];
            u=1./upper_triangle[ibeg];
            for(j=ibeg+1;j<iend;j++) upper_triangle[j]*=u;
            ibeg=iend;
        }
    }
    return(true);
}

bool HOMEMADE_INTERFACE::solve_sparse(int nsym,int dim,const int* column_pointers,const int* not_null,
                                      const double* upper_triangle,const double* lower_triangle,double* res)
{
    int i,j,ibeg,iend,pos;

    //  Lower triangle
    ibeg=0;
    for(i=0;i<dim;i++) {
        iend=column_pointers[i+1];
        for(j=ibeg+1;j<iend;j++) {
            pos=not_null[j];
            res[pos]-=res[i]*lower_triangle[j];
        }
        ibeg=iend;
    }
    //  Upper triangle
    ibeg=column_pointers[dim];
    if(nsym) {
        for(i=dim-1;i>=0;i--) {
            iend=column_pointers[i];
            for(j=ibeg-1;j>iend;j--) {
                pos=not_null[j];
                res[i]-=res[pos]*upper_triangle[j];
            }
            res[i]/=upper_triangle[iend];
            ibeg=iend;
        }
    }
    else {
        for(i=dim-1;i>=0;i--) {
            iend=column_pointers[i];
            res[i]/=upper_triangle[iend];
            for(j=ibeg-1;j>iend;j--) {
                pos=not_null[j];
                res[i]-=res[pos]*upper_triangle[j];
            }
            ibeg=iend;
        }
    }
    return(true);
}

void HOMEMADE_INTERFACE::prepare_kernel_sparse(int dim,int ker,int* column_pointers,
                                               int* not_null,double* triangle)
{
    int i,j,pos,id,ip,jp,iend,jbeg,jend;
    int inum,jnum;
    double u,v;

    int first_dof=dim-ker;
    for(i=first_dof;i<dim;i++) {
        id=column_pointers[i];
        iend=column_pointers[i+1]-1;
        for(j=0;j<first_dof;j++) {

            jbeg=column_pointers[j]+1;
            jend=column_pointers[j+1]-1;
            pos=position_sparse(i,jbeg,jend,not_null);
            if(pos<0) continue;

            u=-triangle[pos]*triangle[column_pointers[j]];
            v=triangle[id]+u*triangle[pos];
            if(fabs(v)<1.e-15) cout<<"Null pivot during sparse factorization: "<<v<<endl;
            triangle[id]=v;
            if(id==iend) continue;
            ip=id+1;
            if(pos==jend) continue;
            jp=pos+1;
            inum=not_null[ip]; jnum=not_null[jp];
            for(;;) {
                if(inum==jnum) {
                    triangle[ip]+=u*triangle[jp];
                    if(ip==iend||jp==jend) break;
                    inum=not_null[++ip];
                    jnum=not_null[++jp];
                }
                else if(inum>jnum) {
                    if(jp==jend) break;
                    jnum=not_null[++jp];
                }
                else {
                    if(ip==iend) break;
                    inum=not_null[++ip];
                }
            }
        }
    }
}

void HOMEMADE_INTERFACE::solve_kernel_sparse(int dim,int ker,int* column_pointers,
                                             int* not_null,double* triangle,double* res)
{
    int ibeg,iend,i,j,pos;

    int first_dof=dim-ker;
    ibeg=column_pointers[first_dof];
    for(i=first_dof-1;i>=0;i--) {
        iend=column_pointers[i];
        //   res[i]/=triangle[iend];
        for(j=ibeg-1;j>iend;j--) {
            pos=not_null[j];
            res[i]-=res[pos]*triangle[j];
        }
        ibeg=iend;
    }
}

void HOMEMADE_INTERFACE::end_kernel_sparse(int dim,int ker,int* column_pointers,
                                           int* not_null,double* triangle)
{
    int i,j,pos,id,ip,jp,ibeg,jbeg,iend,jend;
    int inum,jnum;
    double u,v;

    int first_dof=dim-ker;
    for(i=first_dof+1;i<dim;i++) {
        id=column_pointers[i];
        iend=column_pointers[i+1]-1;
        for(j=first_dof;j<i;j++) {

            jbeg=column_pointers[j]+1;
            jend=column_pointers[j+1]-1;
            pos=position_sparse(i,jbeg,jend,not_null);
            if(pos<0) continue;

            u=-triangle[pos]/triangle[column_pointers[j]];
            v=triangle[id]+u*triangle[pos];
            if(fabs(v)<1.e-15) cout<<"Null pivot during sparse factorization"<<v<<endl;
            triangle[id]=v;
            if(id==iend) continue;
            ip=id+1;
            if(pos==jend) continue;
            jp=pos+1;
            inum=not_null[ip]; jnum=not_null[jp];
            for(;;) {
                if(inum==jnum) {
                    triangle[ip]+=u*triangle[jp];
                    if(ip==iend||jp==jend) break;
                    inum=not_null[++ip];
                    jnum=not_null[++jp];
                }
                else if(inum>jnum) {
                    if(jp==jend) break;
                    jnum=not_null[++jp];
                }
                else {
                    if(ip==iend) break;
                    inum=not_null[++ip];
                }
            }
        }
    }
    // Normalize lines by pivots (faster for triangular resolution)
    ibeg=column_pointers[first_dof];
    for(i=first_dof;i<dim;i++) {
        iend=column_pointers[i+1];
        u=1./triangle[ibeg];
        for(j=ibeg+1;j<iend;j++) triangle[j]*=u;
        ibeg=iend;
    }
}

bool HOMEMADE_INTERFACE::solve_sparse_from(int nsym,int from,int dim,int* column_pointers,
                                           int* not_null,double* upper_triangle,double* lower_triangle,double* res)
{
    int i,j,ibeg,iend,pos;

    //  Lower upper_triangle
    ibeg=column_pointers[from];
    for(i=from;i<dim;i++) {
        iend=column_pointers[i+1];
        for(j=ibeg+1;j<iend;j++) {
            pos=not_null[j];
            res[pos]-=res[i]*lower_triangle[j];
        }
        ibeg=iend;
    }
    //  Upper upper_triangle
    ibeg=column_pointers[dim];
    if(nsym) {
        for(i=dim-1;i>=from;i--) {
            iend=column_pointers[i];
            for(j=ibeg-1;j>iend;j--) {
                pos=not_null[j];
                res[i]-=res[pos]*upper_triangle[j];
            }
            res[i]/=upper_triangle[iend];
            ibeg=iend;
        }
    }
    else {
        for(i=dim-1;i>=from;i--) {
            iend=column_pointers[i];
            res[i]/=upper_triangle[iend];
            for(j=ibeg-1;j>iend;j--) {
                pos=not_null[j];
                res[i]-=res[pos]*upper_triangle[j];
            }
            ibeg=iend;
        }
    }
    return true;
}
