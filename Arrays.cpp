 #include <iostream>
  using namespace std;

  class Array {
  private:
      int* data;
      int size;
      static int objectCount;

  public:
      // Constructor: creates an array
      explicit Array(int size) : size(size) {
          data = new int[size];
          for (int i = 0; i < size; ++i) {
              data[i] = 0;
          }
          objectCount++;
      }

      // Constructor: creates array from existing one
      Array(int* arr, int size) : size(size) {
          data = new int[size];
          for (int i = 0; i < size; ++i) {
              data[i] = arr[i];
          }
          objectCount++;
      }

      // Copy constructor
      Array(const Array& other) : size(other.size) {
          data = new int[size];
          for (int i = 0; i < size; ++i) {
              data[i] = other.data[i];
          }
          objectCount++;
      }

      // Destructor
      ~Array() {
          delete[] data;
          objectCount--;
      }

      friend istream& operator>>(istream& is, Array& arr) {
          cout << "Enter " << arr.size << " integers:\n";
          for (int i = 0; i < arr.size; ++i) {
              is >> arr.data[i];
          }
          return is;
      }

      friend ostream& operator<<(ostream& os, const Array& arr) {
          os << "[";
          for (int i = 0; i < arr.size; ++i) {
              os << arr.data[i];
              if (i != arr.size - 1) {
                  os << ", ";
              }
          }
          os << "]";
          return os;
      }

      int& operator[](int index) {
          if (index < 0 || index >= size) {
              cout << "Index out of range\n";
              static int dummy = 0;
              return dummy;
          }
          return data[index];
      }

      const int& operator[](int index) const {
          if (index < 0 || index >= size) {
              cout << "Index out of range\n";
              static int dummy = 0;
              return dummy;
          }
          return data[index];
      }

      int getLength() const {
          return size;
      }

      void push(int value) {
          int* newData = new int[size + 1];
          for (int i = 0; i < size; ++i) {
              newData[i] = data[i];
          }
          newData[size] = value;
          delete[] data;
          data = newData;
          size++;
      }

      void pop() {
          if (size == 0) {
              cout << "Cannot pop from empty array\n";
              return;
          }
          if (size == 1) {
              delete[] data;
              data = nullptr;
              size = 0;
              return;
          }
          int* newData = new int[size - 1];
          for (int i = 0; i < size - 1; ++i) {
              newData[i] = data[i];
          }
          delete[] data;
          data = newData;
          size--;
      }

      void sort() {
          for (int i = 0; i < size - 1; ++i) {
              for (int j = 0; j < size - i - 1; ++j) {
                  if (data[j] > data[j + 1]) {
                      int temp = data[j];
                      data[j] = data[j + 1];
                      data[j + 1] = temp;
                  }
              }
          }
      }

      static int getObjectCount() {
          return objectCount;
      }
  };

  int Array::objectCount = 0;

  int main() {
      cout << "Initial object count: " << Array::getObjectCount() << endl;

      Array arr1(5);
      cout << "arr1 (initialized with zeros): " << arr1 << endl;
      cout << "Object count after arr1: " << Array::getObjectCount() << endl;

      for (int i = 0; i < arr1.getLength(); ++i) {
          arr1[i] = i * 2;
      }
      cout << "arr1 after modification: " << arr1 << endl;

      cout << "Attempting to access arr1[10]: " << arr1[10] << endl;

      int temp[] = {5, 3, 7, 1, 9};
      Array arr2(temp, 5);
      cout << "arr2 (created from array): " << arr2 << endl;
      cout << "Object count after arr2: " << Array::getObjectCount() << endl;

      Array arr3 = arr2;
      cout << "arr3 (copy of arr2): " << arr3 << endl;
      cout << "Object count after arr3: " << Array::getObjectCount() << endl;

      arr3.push(11);
      cout << "arr3 after push(11): " << arr3 << endl;

      arr3.pop();
      cout << "arr3 after pop(): " << arr3 << endl;

      arr3.sort();
      cout << "arr3 after sorting: " << arr3 << endl;

      const int MAX_SIZE = 100;
      int tempInput[MAX_SIZE];
      int count = 0;
      int x;

      cout << "\nEnter integers (until 0), maximum 100 numbers.\n";
      while (cin >> x && x != 0 && count < MAX_SIZE) {
          tempInput[count++] = x;
      }

      Array arr4(tempInput, count);
      arr4.sort();
      cout << "Sorted array: " << arr4 << endl;
      cout<< "Final object count: " << Array::getObjectCount() << endl;

      return 0;
  }