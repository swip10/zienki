#ifndef _MATRIX_H_
#define _MATRIX_H_

#include "factory.h"
#include "vector"

// Local matrix class for small dense matrices (e.g. element stiffness matrices)
// Uses row-major storage for better cache performance in typical FEM operations    
// Only for training purposes - consider using Eigen or blas/lapack for production code

template <typename T>
class MATRIX {
    vector<T> data;
    unsigned int sizeX, sizeY;
public:
    MATRIX() {sizeX=0;sizeY=0;data.resize(0);}
    MATRIX (int x, int y)  //unsigned int
        : sizeX (x), sizeY (y) {
        data.resize (sizeX*sizeY);
    }

    unsigned int m() {return sizeX;}
    unsigned int n() {return sizeY;}

    T& operator()(unsigned int x, unsigned int y) { //unsigned int
        if (x >= sizeX || y>= sizeY)
            throw out_of_range("OOB access"); // Throw something more appropriate
        return data[sizeX*y + x]; // Stride-aware access
    }

    const T& operator()(unsigned int x, unsigned int y) const { //const version for const matrices
        if (x >= sizeX || y>= sizeY)
            throw out_of_range("OOB access");
        return data[sizeX*y + x];
    }

    int operator !() const {return sizeX*sizeY; }
    int      size()  const {return sizeX*sizeY; }

    void operator *(double val) {
        for(unsigned int i=0; i<sizeX; i++)
            for(unsigned int j=0; j<sizeY; j++)
                data[sizeX*j + i]*=val;
    }

    void operator *=(double val) {
        for(unsigned int i=0; i<sizeX; i++)
            for(unsigned int j=0; j<sizeY; j++)
                data[sizeX*j + i]*=val;
    }

    MATRIX<T> operator*(const MATRIX<T>& B) const {
        if (sizeY != B.sizeX)
            throw std::out_of_range("Matrix dimensions mismatch for *");

        MATRIX<T> result(sizeX, B.sizeY);

        unsigned int M = sizeX;
        unsigned int N = sizeY;
        unsigned int P = B.sizeY;

        // Initialiser à 0
        for (unsigned int i = 0; i < M * P; ++i)
            result.data[i] = 0;

        // multiplication optimisée (column-major friendly)
        for (unsigned int j = 0; j < P; ++j) {
            for (unsigned int k = 0; k < N; ++k) {

                T bkj = B.data[B.sizeX * j + k]; // B(k,j)

                for (unsigned int i = 0; i < M; ++i) {
                    result.data[M * j + i] += data[M * k + i] * bkj;
                }
            }
        }

        return result;
    }

    MATRIX<T>& operator*=(const MATRIX<T>& B) {
        *this = (*this) * B;
        return *this;
    }

    vector<T> operator*(const std::vector<T>& V) const {
        if (V.size() != sizeY)
            throw std::out_of_range("Matrix/vector size mismatch");

        std::vector<T> res(sizeX, 0);

        for (unsigned int j = 0; j < sizeY; ++j) {
            T vj = V[j];
            for (unsigned int i = 0; i < sizeX; ++i) {
                res[i] += data[sizeX * j + i] * vj;
            }
        }

        return res;
    }

    // vector<T> operator *(vector<T> V) {
    //     if(V.size()==sizeY){
    //         vector<T> res;
    //         for(unsigned int i=0; i<m(); i++) {
    //             double sum = 0.;
    //             for(unsigned int j=0; j<n(); j++)
    //                 sum += data[sizeX*j + i]*V[j];
    //             res.push_back(sum);
    //         }
    //         return res;
    //     }
    //     else{ cerr<<"ERROR IN MATRIX = operator "<<endl;
    //         throw out_of_range("OOB access");
    //     }
    // }

    MATRIX<T> operator+(const MATRIX<T>& B) const {
        if (sizeX != B.sizeX || sizeY != B.sizeY)
            throw std::out_of_range("Matrix dimensions mismatch for +");

        MATRIX<T> result(sizeX, sizeY);

        unsigned int total = sizeX * sizeY;
        for (unsigned int k = 0; k < total; ++k) {
            result.data[k] = data[k] + B.data[k];
        }

        return result;
    }

    MATRIX<T>& operator+=(const MATRIX<T>& B) {
        if (sizeX != B.sizeX || sizeY != B.sizeY)
            throw std::out_of_range("Matrix dimensions mismatch for +=");

        unsigned int total = sizeX * sizeY;
        for (unsigned int k = 0; k < total; ++k) {
            data[k] += B.data[k];
        }

        return *this;
    }

    // void operator +=(MATRIX<T> V) {
    //     if(V.m()==sizeX && V.n()==sizeY){
    //         for(unsigned int i=0; i<V.m(); i++)
    //             for(unsigned int j=0; j<V.n(); j++)
    //                 data[sizeX*j + i]+=V(i,j);
    //     }
    //     else{ cout<<"ERROR IN MATRIX += operator "<<endl;
    //         ; //LC: TODO error
    //     }
    // }

    MATRIX<T>& operator=(const MATRIX<T>& V) {
        if (this != &V) {
            sizeX = V.sizeX;
            sizeY = V.sizeY;
            data = V.data;
        }
        return *this;
    }
    // void operator =(MATRIX<T> V) {
    //     if(V.m()==sizeX && V.n()==sizeY){
    //         for(unsigned int i=0; i<V.m(); i++)
    //             for(unsigned int j=0; j<V.n(); j++)
    //                 data[sizeX*j + i]=V(i,j);
    //     }
    //     else{ cout<<"ERROR IN MATRIX = operator "<<endl;
    //         ; //LC: TODO error
    //     }
    // }

    void resize(int i, int j) { sizeX=(unsigned int)i;sizeY=(unsigned int)j; data.resize(sizeX*sizeY); }

    void clean() {
        for(unsigned int i=0; i<sizeX; i++)
            for(unsigned int j=0; j<sizeY; j++)
                data[sizeX*j + i]=0;
    }

    void zeros() {
        // Alias for clean() - set all elements to 0
        for(unsigned int i=0; i<sizeX; i++)
            for(unsigned int j=0; j<sizeY; j++)
                data[sizeX*j + i]=0;
    }

    void identity() {
        // Create identity matrix (1 on diagonal, 0 elsewhere)
        // Note: assumes square matrix
        if(sizeX == sizeY) {
            for(unsigned int i=0; i<sizeX; i++)
                for(unsigned int j=0; j<sizeY; j++)
                    data[sizeX*j + i] = (i == j) ? 1.0 : 0.0;
        } else {
            cerr << "WARNING: identity() called on non-square matrix (" 
                 << sizeX << "x" << sizeY << ")" << endl;
            zeros();  // Fallback to zeros
        }
    }

    MATRIX<T> transpose() const {
        MATRIX<T> result(sizeY, sizeX);

        const unsigned int M = sizeX;
        const unsigned int N = sizeY;
        const unsigned int block = 32; // taille de bloc (à ajuster)

        for (unsigned int jj = 0; jj < N; jj += block) {
            for (unsigned int ii = 0; ii < M; ii += block) {

                for (unsigned int j = jj; j < std::min(jj + block, N); ++j) {
                    for (unsigned int i = ii; i < std::min(ii + block, M); ++i) {
                        result.data[N * i + j] = data[M * j + i];
                    }
                }

            }
        }

        return result;
    }

    void print() {
        for(unsigned int i=0; i<sizeX; i++){
            for(unsigned int j=0; j<sizeY; j++) {
                cout<<data[sizeX*j + i] << " ";
            }
            cout<<endl;
        }
    }
};

#endif
