 #include <iostream>
 #include <cmath>

 using namespace std;

 class Vector {
 private:
     int* coordinates;
     int dimensions;

     void allocateMemory(int dim) {
         dimensions = dim;
         coordinates = new int[dimensions]();
     }

     void copyFrom(const Vector& other) {
         allocateMemory(other.dimensions);
         for (int i = 0; i < dimensions; i++) {
             coordinates[i] = other.coordinates[i];
         }
     }

 public:
     explicit Vector(int dim) {
         if (dim < 2) throw "Vector must have at least 2 dimensions";
         allocateMemory(dim);
     }

     Vector(const int* coords, int dim) {
         if (dim < 2) throw "Vector must have at least 2 dimensions";
         allocateMemory(dim);
         for (int i = 0; i < dim; i++) {
             coordinates[i] = coords[i];
         }
     }

     Vector(const Vector& other) {
         copyFrom(other);
     }

     Vector& operator=(const Vector& other) {
         if (this != &other) {
             delete[] coordinates;
             copyFrom(other);
         }
         return *this;
     }

     ~Vector() {
         delete[] coordinates;
     }

     int& operator[](int index) {
         if (index < 0 || index >= dimensions) throw "Index out of bounds";
         return coordinates[index];
     }

     const int& operator[](int index) const {
         if (index < 0 || index >= dimensions) throw "Index out of bounds";
         return coordinates[index];
     }

     Vector operator+(const Vector& other) const {
         if (dimensions != other.dimensions) {
             throw "Vectors must have same dimensions";
         }

         Vector result(dimensions);
         for (int i = 0; i < dimensions; i++) {
             result.coordinates[i] = coordinates[i] + other.coordinates[i];
         }
         return result;
     }

     Vector& operator+=(const Vector& other) {
         *this = *this + other;
         return *this;
     }

     Vector operator-(const Vector& other) const {
         if (dimensions != other.dimensions) {
            throw "Vectors must have same dimensions";
         }

         Vector result(dimensions);
         for (int i = 0; i < dimensions; i++) {
             result.coordinates[i] = coordinates[i] - other.coordinates[i];
         }
         return result;
     }

     Vector& operator-=(const Vector& other) {
         *this = *this - other;
         return *this;
     }

     bool operator==(const Vector& other) const {
         if (dimensions != other.dimensions) return false;

         for (int i = 0; i < dimensions; i++) {
             if (coordinates[i] != other.coordinates[i]) {
                 return false;
             }
         }
         return true;
     }

     bool operator!=(const Vector& other) const {
         return !(*this == other);
     }

     int operator*(const Vector& other) const {
         if (dimensions != other.dimensions) {
             throw "Vectors must have same dimensions";
         }

         int result = 0;
         for (int i = 0; i < dimensions; i++) {
             result += coordinates[i] * other.coordinates[i];
         }
         return result;
     }

     static double distance(const Vector& v1, const Vector& v2) {
         if (v1.dimensions != v2.dimensions) {
             throw "Vectors must have same dimensions";
         }

         double sum = 0;
         for (int i = 0; i < v1.dimensions; i++) {
             int diff = v1.coordinates[i] - v2.coordinates[i];
             sum += diff * diff;
         }
         return sqrt(sum);
     }

     friend ostream& operator<<(ostream& os, const Vector& vec) {
         os << "(";
         for (int i = 0; i < vec.dimensions; i++) {
             os << vec.coordinates[i];
             if (i != vec.dimensions - 1) os << ", ";
         }
         os << ")";
         return os;
     }

     friend istream& operator>>(istream& is, Vector& vec) {
         for (int i = 0; i < vec.dimensions; i++) {
             is >> vec.coordinates[i];
         }
         return is;
     }
 };

 static void findClosestPair(Vector* vectors, int count) {
     if (count < 2) {
         cout << "Need at least 2 vectors to compare" << endl;
         return;
     }

     double min_distance = 1e308;
     int idx1 = 0, idx2 = 1;

     for (int i = 0; i < count; i++) {
         for (int j = i + 1; j < count; j++) {
             double dist = Vector::distance(vectors[i], vectors[j]);
             if (dist < min_distance) {
                 min_distance = dist;
                 idx1 = i;
                 idx2 = j;
             }
         }
     }

     cout << "Closest vectors are at indexes " << idx1 << " and " << idx2 << ":" << endl;
     cout << "Vector " << idx1 << ": " << vectors[idx1] << endl;
     cout << "Vector " << idx2 << ": " << vectors[idx2] << endl;
     cout << "Distance between them: " << min_distance << endl;
 }

 int main() {
     const int vectorCount = 5;

     int a[3] = {1, 0, 0};
     int b[3] = {4, 5, 6};
     int c[3] = {1, 1, 1};
     int d[3] = {0, 0, 0};

     Vector* vectors = new Vector[vectorCount]{
         Vector(a, 3),
         Vector(b, 3),
         Vector(3),
         Vector(c, 3),
         Vector(d, 3)
     };

     vectors[2][0] = 1;
     vectors[2][1] = 2;
     vectors[2][2] = 2;

     cout << "Vector collection:" << endl;
     for (int i = 0; i < vectorCount; i++) {
         cout << "Vector " << i << ": " << vectors[i] << endl;
     }
     cout << endl;

     findClosestPair(vectors, vectorCount);

     Vector copyVec = vectors[0];
     cout << "Original: " << vectors[0] << endl;
     cout << "Copy:     " << copyVec << endl;

     cout << "Before: " << vectors[1] << endl;
     vectors[1][0] = 99;
     cout << "After modifying index 0: " << vectors[1] << endl;

     double dist = Vector::distance(vectors[0], vectors[1]);
     cout << "Distance between Vector 0 and Vector 1: " << dist << endl;

     int dot = vectors[2] * vectors[1];
     cout << "Dot product of Vector 2 and Vector 1: " << dot << endl;
     delete[] vectors;

     return 0;
 }
