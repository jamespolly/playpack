#include <iostream>
#include <fstream>
#include "mtx_vec.h"

using namespace std;

std::vector<std::vector<double>> read_mm_mtx(char fname[]);
std::vector<double> flatten_mtx(std::vector<std::vector<double>>);

// dgemv_ is a symbol in the LAPACK library files
extern "C" {
extern int dgemv_(char*, int*, int*, double*, double*, int*, double*, int*, double*, double*, int*);
}

int main(int argc, char** argv){

  // check for an argument
  if (argc<3){
    cout << "Usage: " << argv[0] << " " << " matrix_filename" << " " << " vector_filename" << endl;
    return -1;
  }

  std::vector<std::vector<double>> a_mtx = read_mm_mtx(argv[1]);
  int m = a_mtx.size();
  int n = a_mtx[0].size();
  std::vector<double> x_vec = read_mm_vec(argv[2]);

  cout << "ROWS(M)=" << m << ", COLS(N)=" << n << endl;
  // check that matrix is square
  //if (n != m){
  //  cout << "Matrix is not square" <<endl;
  //  return -1;
  //}

  // flatten to row major ordered vector
  std::vector<double> a_flat = flatten_mtx(a_mtx);
  for (size_t i = 0; i < n*m; i++){
    cout << a_flat[i] << ',';
  }
  cout << endl;

  // point to elements of type double
  double* da_flat = &a_flat[0];
  double* dx_vec = &x_vec[0];

  // allocate data and define args to BLAS/LAPACK
  char Tchar='N';
  double alpha=1.0;
  double beta=0.0;
  double *y_vec=new double[m];
  for (size_t i = 0; i < m; i++) {
    y_vec[i] = 0;
  }
  int one=1;
  
  //https://www.netlib.org/lapack/explore-html/d7/dda/group__gemv
  dgemv_(&Tchar,&m,&n,&alpha,da_flat,&m,
        dx_vec,&one,&beta,y_vec,&one);

  // output y_vec to stdout
  cout << "--- Y vector (Y=alpha*A*x + beta*y)---" << endl;
  for (size_t i = 0; i < m; i++){
    cout << y_vec[i] << endl;
  }

  // deallocate
  delete [] y_vec;

  return 0;
}
