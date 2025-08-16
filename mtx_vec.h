// Mtx and Vec classes with i/o functions
// All file I/O is Matrix Market format
#ifndef __MTX_VEC_H_INCLUDED__
#define __MTX_VEC_H_INCLUDED__

#include <cstdio>
#include <fstream>
#include <vector>
using namespace std;

std::vector<double> flatten_mtx(std::vector<std::vector<double>> matrix) {
  // row major order flattening of 2-D matrices
  size_t nrows = matrix.size();
  size_t ncols = matrix[0].size();
  size_t nentries = nrows * ncols;
  std::vector<double> vec(nrows * ncols);
  for (size_t i = 0; i < nrows; i++) {
    for (size_t j = 0; j < ncols; j++) {
      vec[j*nrows+i] = matrix[i][j];
    }
  }
  return vec;
}

std::vector<std::vector<double>> read_mm_mtx(char fname[]) {
  ifstream file{fname};
  size_t nrow, ncol, nentry;
  while (file.peek() == '%')
    file.ignore(2048, '\n');
  file >> nrow >> ncol >> nentry;
  printf("%zu %zu %zu\n", nrow, ncol, nentry);
  std::vector<std::vector<double>> matrix(
      nrow,
      std::vector<double>(ncol)); // Defaults to zero initial value
  printf("i j value\n");
  size_t row, col;
  double val;
  for (size_t entry = 0; entry < nentry; entry++) {
    file >> row >> col >> val;
    // Matrix Market indices begin at 1 (thus access indices as n-1 below).
    matrix[row - 1][col - 1] = val;
    printf("%zu %zu %le\n", row, col, val);
  }
  printf("Read matrix as:\n");
  for (size_t i = 0; i < nrow; i++) {
    for (size_t j = 0; j < ncol; j++) {
      printf("%le ", matrix[i][j]);
    }
    printf("\n");
  }
  file.close();
  return matrix;
}

void write_mtx(char fname[], std::vector<std::vector<double>> matrix) {
  ofstream file{fname, ios::out};
  size_t nrows = matrix.size();
  size_t ncols = matrix[0].size();
  size_t nentries = nrows * ncols;
  file << nrows << " " << ncols << " " << nentries << "\n";
  for (size_t i = 0; i < nrows; i++) {
    for (size_t j = 0; j < ncols; j++) {
      file << i + 1 << " " << j + 1 << " " << matrix[i][j] << "\n";
    }
  }
}

std::vector<double> read_mm_vec(char fname[]) {
  ifstream file{fname};
  size_t nrow, ncol, nentry;
  while (file.peek() == '%')
    file.ignore(2048, '\n');
  file >> nrow >> ncol >> nentry;
  // TODO: Enforce some test for ncol must equal 1.
  printf("%zu %zu %zu\n", nrow, ncol, nentry);
  std::vector<double> vec(nrow); // Defaults to zero initial value
  printf("i j value\n");
  size_t row, col;
  double val;
  for (size_t entry = 0; entry < nentry; entry++) {
    file >> row >> col >> val;
    // Matrix Market indices begin at 1 (thus access indices as n-1 below).
    vec[row - 1] = val;
    printf("%zu %zu %le\n", row, col, val);
  }
  printf("Read vector as:\n");
  for (size_t i = 0; i < nrow; i++) {
    printf("%le\n", vec[i]);
  }
  file.close();
  return vec;
}

void write_vec(char fname[], std::vector<double> vec) {
  ofstream file{fname, ios::out};
  size_t nrows = vec.size();
  size_t ncols = 1;
  file << nrows << " " << ncols << " " << nrows << "\n";
  for (size_t i = 0; i < nrows; i++) {
    file << i + 1 << " " << 1 << " " << vec[i] << "\n";
  }
}

#endif // __MTX_VEC_H_INCLUDED__
