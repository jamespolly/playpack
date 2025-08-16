// Tools for generating text files describing math functions
// All text files are intended to be read by numpy.loadtxt() (or similar).

#include <cstdio>
#include <fstream>
#include <vector>
#include <cmath>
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
// old stuff above
// verify contents idential to mtx_vec.h
// delete when new below is complete

// make a 1d domain
// np.linspace-like functionality
std::vector<double> make_1d_domain(double xmin, double xmax, size_t nx) {
  // TODO: add checks for nx > 0; xmax > xmin
  std::vector<double> domain(nx); // Defaults to zero initial value
  double dx = (xmax - xmin) / (nx - 1);
  for (size_t i = 0; i < nx; i++) {
    domain[i] = xmin + (i * dx);
  }
  return domain;
}

// evaluate a function on a domain
std::vector<double> make_1d_func(std::vector<double> &xdomain) {
  size_t ny = xdomain.size();
  std::vector<double> yfunc(ny);
  double pi=acos(-1.0);
  for (size_t i = 0; i < ny; i++) {
  	yfunc[i] = pow(sin(2*pi*xdomain[i]), 6.0);
  }
  return yfunc;
}

// write out
// write out a domain and a function compatible with np.loadtxt()
void write_func(char fname[], std::vector<double> &domain, std::vector<double> &func) {
  // TODO: check that domain and func are same size
  ofstream file{fname, ios::out};
  size_t nx = domain.size();
  for (size_t i = 0; i < nx; i++) {
    file << domain[i] << " " << func[i] << "\n";
  }
}

int main() {
	char fname[] = "test_func.txt";
	// define domain
	std::vector<double> x = make_1d_domain(0.0, 1.0, 100);
	// evaluate function
	std::vector<double> y = make_1d_func(x);
	// write out both vectors to a file
	write_func(fname, x, y);
}
