 #include <iostream>

 using namespace std;

 class Matrix {
 private:
     int** data;
     int rows;
     int cols;

     void allocateMemory() {
         data = new int* [rows];
         for (int i = 0; i < rows; ++i) {
             data[i] = new int[cols]();
         }
     }

     void deallocateMemory() {
         if (data) {
             for (int i = 0; i < rows; ++i) {
                 delete[] data[i];
             }
             delete[] data;
         }
     }

     void copyFrom(const Matrix& other) {
         rows = other.rows;
         cols = other.cols;
         allocateMemory();

         for (int i = 0; i < rows; ++i) {
             for (int j = 0; j < cols; ++j) {
                 data[i][j] = other.data[i][j];
             }
         }
     }

 public:
     Matrix(int rows, int cols) : rows(rows), cols(cols), data(nullptr) {
         if (rows <= 0 || cols <= 0) {
             cout << "Error: Matrix dimensions must be positive" << endl;
             return;
         }
         allocateMemory();
     }

     Matrix(int** arr, int rows, int cols) : rows(rows), cols(cols), data(nullptr) {
         if (rows <= 0 || cols <= 0) {
             cout << "Error: Matrix dimensions must be positive" << endl;
             return;
         }
         allocateMemory();
         for (int i = 0; i < rows; ++i) {
             for (int j = 0; j < cols; ++j) {
                 data[i][j] = arr[i][j];
             }
         }
     }

     Matrix(const Matrix& other) : data(nullptr) {
         copyFrom(other);
     }

     ~Matrix() {
         deallocateMemory();
     }

     Matrix& operator=(const Matrix& other) {
         if (this != &other) {
             deallocateMemory();
             copyFrom(other);
         }
         return *this;
     }

     Matrix operator+(const Matrix& other) const {
         if (rows != other.rows || cols != other.cols) {
             cout << "Error: Matrix dimensions must match for addition" << endl;
             return Matrix(1, 1);
         }

         Matrix result(rows, cols);

 for (int i = 0; i < rows; ++i) {
             for (int j = 0; j < cols; ++j) {
                 result.data[i][j] = data[i][j] + other.data[i][j];
             }
         }
         return result;
     }

     Matrix& operator+=(const Matrix& other) {
         *this = *this + other;
         return *this;
     }

     Matrix operator-(const Matrix& other) const {
         if (rows != other.rows || cols != other.cols) {
             cout << "Error: Matrix dimensions must match for subtraction" << endl;
             return Matrix(1, 1);
         }

         Matrix result(rows, cols);
         for (int i = 0; i < rows; ++i) {
             for (int j = 0; j < cols; ++j) {
                 result.data[i][j] = data[i][j] - other.data[i][j];
             }
         }
         return result;
     }

     Matrix& operator-=(const Matrix& other) {
         *this = *this - other;
         return *this;
     }

     Matrix operator*(const Matrix& other) const {
         if (cols != other.rows) {
             cout << "Error: Matrix dimensions mismatch for multiplication" << endl;
             return Matrix(1, 1);
         }

         Matrix result(rows, other.cols);
         for (int i = 0; i < rows; ++i) {
             for (int j = 0; j < other.cols; ++j) {
                 result.data[i][j] = 0;
                 for (int k = 0; k < cols; ++k) {
                     result.data[i][j] += data[i][k] * other.data[k][j];
                 }
             }
         }
         return result;
     }

     Matrix& operator*=(const Matrix& other) {
         *this = *this * other;
         return *this;
     }

     int& operator()(int row, int col) {
         if (row < 0 ||  row >= rows  || col < 0 || col >= cols) {
             cout << "Error: Matrix indices out of range" << endl;
             static int dummy = 0;
             return dummy;
         }
         return data[row][col];
     }

     const int& operator()(int row, int col) const {
         if (row < 0 || row >= rows || col < 0 || col >= cols) {
             cout << "Error: Matrix indices out of range" << endl;
             static int dummy = 0;
             return dummy;
         }
         return data[row][col];
     }

     friend ostream& operator<<(ostream& os, const Matrix& matrix) {
         for (int i = 0; i < matrix.rows; ++i) {
             for (int j = 0; j < matrix.cols; ++j) {
                 os << matrix.data[i][j] << " ";
             }
             os << endl;
         }
         return os;
     }

     friend istream& operator>>(istream& is, Matrix& matrix) {
         for (int i = 0; i < matrix.rows; ++i) {
             for (int j = 0; j < matrix.cols; ++j) {
                 is >> matrix.data[i][j];
             }
         }
         return is;
     }

     int getRowCount() const { return rows; }
     int getColumnCount() const { return cols; }

     Matrix power(int k) const {
         if (rows != cols) {
             cout << "Error: Matrix must be square for exponentiation" << endl;
             return Matrix(1, 1);
         }
         if (k < 0) {
             cout << "Error: Power must be non-negative" << endl;
             return Matrix(1, 1);
         }

         Matrix result(rows, cols);
         for (int i = 0; i < rows; ++i) {
             result(i, i) = 1;
         }

         if (k == 0) {
             return result;
         }

         Matrix base = *this;
         while (k > 0) {
             if (k % 2 == 1) {
                 result *= base;
             }
             base *= base;
             k /= 2;
         }

         return result;
     }
 };

 int main() {
      int n, m;

      cout << "Enter count of rows and columns (n m): ";
      cin >> n >> m;

      if (n <= 0 || m <= 0) {
          cout << "Error: Matrix dimensions must be positive" << endl;
          return 1;
      }

      cout << "Enter elements of first matrix (" << n << "x" << m << "):" << endl;
      Matrix A(n, m);
      cin >> A;

      cout << "Enter elements of second matrix (" << n << "x" << m << "):" << endl;
      Matrix B(n, m);
      cin >> B;

      cout << "\nTesting addition:" << endl;
      Matrix C = A + B;
      cout << "A + B =\n" << C;

      cout << "\nTesting subtraction:" << endl;
      Matrix D = A - B;
      cout << "A - B =\n" << D;

      cout << "\nTesting compound operations:" << endl;
      A += B;
      cout << "After A += B, A =\n" << A;
      A -= B;
      cout << "After A -= B, A =\n" << A;

     if (A.getColumnCount() == B.getRowCount()) {
          cout << "\nTesting multiplication:" << endl;
          Matrix E = A * B;
          cout << "A * B =\n" << E;

          cout << "\nTesting compound multiplication:" << endl;
          A *= B;
          cout << "After A *= B, A =\n" << A;
      } else {
          cout << "\nSkipping multiplication: column count of A (" << A.getColumnCount()
              << ") != row count of B (" << B.getRowCount() << ")" << endl;
      }

     cout << "\nTesting element access:" << endl;
     cout << "A(0,0) = " << A(0, 0) << endl;
     A(0, 0) = 42;
     cout << "After setting A(0,0) = 42, A(0,0) = " << A(0, 0) << endl;

     cout << "\nTesting copy operations:" << endl;
     Matrix F = A;
     cout << "Copied matrix F =\n" << F;

     Matrix G(1, 1);
     G = B;
     cout << "Assigned matrix G (from B) =\n" << G;

     //Task

     int p;
     cout<<"Enter your square matrix size: ";
     cin>>p;

     if (p <= 0) {
             cout << "Error: Matrix dimensions must be positive" << endl;
             return 1;
         }

         cout << "Enter elements of  matrix " << endl;
         Matrix Q(p, p);
         cin >> Q;
         int k;
         cout << "\nEnter power (k) for matrix exponentiation: ";
         cin >> k;
         if (k >= 0) {
             Matrix P = Q.power(k);
             cout << "Q ^ " << k << " =\n" << P;
         } else {
             cout << "Skipping power: must be non-negative" << endl;
         }

     return 0;
 }