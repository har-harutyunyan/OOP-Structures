 #include <iostream>
 #include <cmath>
 #include <algorithm>


 using namespace std;

class Polynomial {
  private:
     int* coeffs;
     int degree;
     static int objectCount;

     void normalize() {
         while (degree > 0 && coeffs[degree] == 0) {
             degree--;
         }
     }

  public:
     Polynomial() : coeffs(new int[1]{0}), degree(0) {
         objectCount++;
     }

     Polynomial(const int* c, int size) : degree(size - 1) {
         coeffs = new int[size];
         for (int i = 0; i < size; i++) {
             coeffs[i] = c[i];
         }
         normalize();
         objectCount++;
     }

     Polynomial(const Polynomial& other) : degree(other.degree) {
         coeffs = new int[degree + 1];
         for (int i = 0; i <= degree; i++) {
             coeffs[i] = other.coeffs[i];
         }
         objectCount++;
     }

     Polynomial& operator=(const Polynomial& other) {
         if (this != &other) {
             delete[] coeffs;
             degree = other.degree;
             coeffs = new int[degree + 1];
             for (int i = 0; i <= degree; i++) {
                 coeffs[i] = other.coeffs[i];
             }
         }
         return *this;
     }

     ~Polynomial() {
         delete[] coeffs;
         objectCount--;
     }

     Polynomial operator+(const Polynomial& other) const {
         int maxDeg = max(degree, other.degree);
         int* newCoeffs = new int[maxDeg + 1];
         for (int i = 0; i <= maxDeg; i++) {
             int a = (i <= degree) ? coeffs[i] : 0;
             int b = (i <= other.degree) ? other.coeffs[i] : 0;
             newCoeffs[i] = a + b;
         }

         Polynomial result(newCoeffs, maxDeg + 1);
         delete[] newCoeffs;
         return result;
     }

     Polynomial& operator+=(const Polynomial& other) {
         *this = *this + other;
         return *this;
     }

     bool operator==(const Polynomial& other) const {
         if (degree != other.degree) return false;
         for (int i = 0; i <= degree; i++) {
             if (coeffs[i] != other.coeffs[i]) return false;
         }
         return true;
     }

     bool operator!=(const Polynomial& other) const {
         return !(*this == other);
     }

     int operator()(int x) const {
         int result = 0;
         for (int i = degree; i >= 0; i--) {
             result = result * x + coeffs[i];
         }
         return result;
     }

     int& operator[](int index) {
         if (index > degree) {
             int* newCoeffs = new int[index + 1];
             for (int i = 0; i <= degree; i++) {
                 newCoeffs[i] = coeffs[i];
             }
             for (int i = degree + 1; i <= index; i++) {
                 newCoeffs[i] = 0;
             }
             delete[] coeffs;
             coeffs = newCoeffs;
             degree = index;
         }
         return coeffs[index];
     }

     const int& operator[](int index) const {
         static int zero = 0;
         if (index > degree) return zero;
         return coeffs[index];
     }

     static int getCount() {
         return objectCount;
     }

     int getDegree() const {
         return degree;
     }

     Polynomial derivative() const {
         if (degree == 0) {
             int zero = 0;
             return Polynomial(&zero, 1);
         }

         int* derivCoeffs = new int[degree];
         for (int i = 1; i <= degree; i++) {
             derivCoeffs[i - 1] = coeffs[i] * i;
         }

         Polynomial result(derivCoeffs, degree);
         delete[] derivCoeffs;
         return result;
     }

     friend istream& operator>>(istream& in, Polynomial& p) {
         int deg;
         cout << "Enter degree: ";
         in >> deg;

         delete[] p.coeffs;
         p.degree = deg;
         p.coeffs = new int[deg + 1];

         cout << "Enter coefficients from x^0 to x^" << deg << ": ";
         for (int i = 0; i <= deg; i++) {
             in >> p.coeffs[i];
         }
         p.normalize();
         return in;
     }

     friend ostream& operator<<(ostream& out, const Polynomial& p) {
         if (p.degree == 0) {
             out << p.coeffs[0];
             return out;
         }

         for (int i = p.degree; i >= 0; i--) {
             if (p.coeffs[i] == 0) continue;

             if (i != p.degree) {
                 out << (p.coeffs[i] > 0 ? " + " : " - ");
             }
             else if (p.coeffs[i] < 0) {
                 out << "-";
             }

             int absVal = abs(p.coeffs[i]);
             if (absVal != 1 || i == 0) {
                 out << absVal;
             }

             if (i > 0) out << "x";
             if (i > 1) out << "^" << i;
         }
         return out;
     }
 };

 int Polynomial::objectCount = 0;

 int main() {

 // Task
 int coeffs[] = { 1, 2, 3 };
 Polynomial p(coeffs, 3);
 Polynomial deriv = p.derivative();

 int point = 2;
 cout << "Polynomial: " << p << endl;
 cout << "Derivative: " << deriv << endl;
 cout << "Derivative at x=" << point << ": " << deriv(point) << endl << endl;

 // Create two polynomials:

 // p1 = 1 + 2x + 3x^2
 // p2 = 4 + 5x

 int c1[] = {1, 2, 3};
 int c2[] = {4, 5};
 Polynomial p1(c1, 3);
 Polynomial p2(c2, 2);

 Polynomial sum = p1 + p2;  // should be 5 + 7x + 3x^2
 cout << "p1 + p2 = " << sum << endl;

 p1 += p2;  // p1 becomes 5 + 7x + 3x^2
 cout << "After p1 += p2, p1 = " << p1 << endl;

 int x = 2;
 cout << "p1(" << x << ") = " << p1(x) << endl;

 cout << "p1[2] = " << p1[2] << endl;
 p1[2] = 10;
 cout << "After p1[2] = 10, p1 = " << p1 << endl;
 p1[5] = 1;
 cout << "After p1[5] = 1, p1 = " << p1 << endl;

 cout << "p1 degree = " << p1.getDegree() << endl;

 return 0;
 }
