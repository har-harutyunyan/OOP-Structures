 #include <iostream>
 #include <algorithm>

using namespace std;

 class Set {
 private:
     int* elements;
     int capacity;
     int size;

     void resize() {
         capacity = (capacity == 0) ? 1 : capacity * 2;
         int* newElements = new int[capacity];
         for (int i = 0; i < size; ++i) {
             newElements[i] = elements[i];
         }
         delete[] elements;
         elements = newElements;
     }

 public:
     // Constructor: Creates a set from a given array of integers
     Set(const int* arr, int arrSize) : capacity(arrSize > 0 ? arrSize : 1), size(0) {
         elements = new int[capacity];
         // Temporarily add all elements that are within the valid range
         for (int i = 0; i < arrSize; ++i) {
             if (arr[i] >= 0 && arr[i] <= 10000) {
                 if (size >= capacity) {
                     resize(); // Ensure enough capacity before adding
                 }
                 elements[size++] = arr[i];
             }
         }
         // After adding all potential elements, sort and remove duplicates once
         if (size > 0) {
             sort(elements, elements + size);
             size = unique(elements, elements + size) - elements;
         }
     }

     // Default constructor: Creates an empty set
     Set() : elements(nullptr), capacity(0), size(0) {}

     // Copy constructor: Creates a new set as a copy of another
     Set(const Set& other) : capacity(other.capacity), size(other.size) {
         elements = new int[capacity];
         for (int i = 0; i < size; ++i) {
             elements[i] = other.elements[i];
         }
     }

     // Assignment operator: Assigns one set's contents to another
     Set& operator=(const Set& other) {
         if (this != &other) { // Handle self-assignment
             delete[] elements; // Free existing resources
             capacity = other.capacity;
             size = other.size;
             elements = new int[capacity]; // Allocate new resources
             for (int i = 0; i < size; ++i) {
                 elements[i] = other.elements[i];
             }
         }
         return *this;
     }

     // Destructor: Frees dynamically allocated memory
     ~Set() {
         delete[] elements;
     }

     // Private helper to add an element, maintaining sorted order and uniqueness
     // This is now called by public add() and set operations
     void add(int x) {
         // Enforce range [0, 10000]
         if (x < 0 || x > 10000) return;

         // Check if element already exists using binary search (efficient for sorted arrays)
         if (binary_search(elements, elements + size, x)) {
             return; // Element already in set, do nothing
         }

         // If not found, resize if current capacity is full
         if (size >= capacity) {
             resize();
         }

         // Find the correct insertion point to maintain sorted order
         // std::upper_bound returns an iterator to the first element greater than x
         int* insertPos = upper_bound(elements, elements + size, x);
         int index = insertPos - elements; // Convert iterator to index

         // Shift elements to the right to make space for the new element
         // (from the end down to the insertion point)
         for (int i = size; i > index; --i) {
             elements[i] = elements[i - 1];
         }

         // Insert the new element at the found index
         elements[index] = x;
         size++; // Increment the size of the set
     }


     // Set union: Returns a new set containing all elements from both sets
     Set operator|(const Set& other) const {
         Set result; // Start with an empty set
         // Add all elements from *this set
         for (int i = 0; i < size; ++i) {
             result.add(elements[i]);
         }
         // Add all elements from 'other' set (add() handles duplicates)
         for (int i = 0; i < other.size; ++i) {
             result.add(other.elements[i]);
         }
         return result;
     }

     // Set union-assignment: Adds elements from 'other' to *this set
     Set& operator|=(const Set& other) {
         // More efficient than *this = *this | other; as it avoids temporary object creation
         for (int i = 0; i < other.size; ++i) {
             this->add(other.elements[i]); // Use the efficient add method
         }
         return *this;
     }

     // Set intersection: Returns a new set with common elements
     Set operator&(const Set& other) const {
         Set result;
         // Iterate through the current set's elements
         for (int i = 0; i < size; ++i) {
             // If an element exists in 'other' set, add it to result
             if (other.contains(elements[i])) {
                 result.add(elements[i]);
             }
         }
         return result;
     }

     // Set intersection-assignment: Keeps only common elements in *this set
     Set& operator&=(const Set& other) {
         *this = *this & other; // Uses the operator& and operator=
         return *this;
     }

     // Set difference - Task: Returns a new set with elements in *this but not in 'other'
     Set operator-(const Set& other) const {
         Set result;
         for (int i = 0; i < size; ++i) {
             // If an element is in *this but NOT in 'other', add it to result
             if (!other.contains(elements[i])) {
                 result.add(elements[i]);
             }
         }
         return result;
     }

     // Set difference-assignment: Removes elements from 'other' from *this set
     Set& operator-=(const Set& other) {
         *this = *this - other; // Uses the operator- and operator=
         return *this;
     }

     // Checks if an integer is present in the set
     bool contains(int x) const {
         // Uses std::binary_search, which is efficient for sorted arrays
         return binary_search(elements, elements + size, x);
     }

     // isSubSet  - Task: Checks if *this set is a subset of 'other' set
     bool isSubSet(const Set& other) const {
         // An empty set is a subset of any set, including an empty set.
         if (size == 0) {
             return true;
         }
         // If this set has more elements than 'other', it cannot be a subset.
         if (size > other.size) {
             return false;
         }

         // Iterate through each element of *this set
         for (int i = 0; i < size; ++i) {
             // If any element of *this set is not found in 'other', it's not a subset
             if (!other.contains(elements[i])) {
                 return false;
             }
         }
         return true;
     }

     // Equality comparison: Checks if two sets contain the same elements
     bool operator==(const Set& other) const {
         if (size != other.size) return false; // Different sizes -> not equal
         // Since both sets are maintained in sorted order, direct element comparison is efficient
         for (int i = 0; i < size; ++i) {
             if (elements[i] != other.elements[i]) return false; // Mismatch found
         }
         return true; // All elements match and sizes are equal
     }

     // Inequality comparison
     bool operator!=(const Set& other) const {
         return !(*this == other); // Simply negate the equality check
     }

     // Output operator: Enables printing a Set object to an ostream
     friend ostream& operator<<(ostream& os, const Set& set) {
         os << "{";
         for (int i = 0; i < set.size; ++i) {
             os << set.elements[i];
             if (i != set.size - 1) { // Add comma and space for all but the last element
                 os << ", ";
             }
         }
         os << "}";
         return os;
     }

     // Input operator: Enables reading elements into a Set object from an istream
     friend istream& operator>>(istream& is, Set& set) {
         // Clear any existing elements in the set before populating it
         delete[] set.elements;
         set.capacity = 10; // Start with a reasonable default capacity
         set.size = 0;
         set.elements = new int[set.capacity];

         int x;
         // Read integers until 0 is encountered (as per problem description)
         while (is >> x && x != 0) {
             set.add(x); // Use the efficient add method to populate the set
         }
         return is;
     }

     // Helper function for Task : Prints elements in descending order
     void printDescending() const {
         // Elements are stored in ascending order, so iterate backwards
         for (int i = size - 1; i >= 0; --i) {
             cout << elements[i];
             if (i > 0) { // Add space between numbers
                 cout << " ";
             }
         }
         cout << endl; // Newline at the end
     }
 };

 int main() {

     int arr1[] = { 1, 2, 3, 2, 1, 10001, -5 };
     Set s1(arr1, 7);
     cout << "s1: " << s1 << endl;
     int arr2[] = { 2, 3, 4, 5 };
     Set s2(arr2, 4);
     cout << "s2: " << s2 << endl;
     Set s5 = s1 - s2;
     cout << "Difference (s1 - s2): " << s5 << endl;

     Set sUnion = s1 | s2;
     cout << "sUnion (s1 | s2): " << sUnion << endl;
     Set sIntersect = s1 & s2;
     cout << "sIntersect (s1 & s2): " << sIntersect << endl;

     cout << "s1 is subset of sUnion? " << (s1.isSubSet(sUnion) ? "Yes" : "No") << endl;
     cout << "sIntersect is subset of s1? " << (sIntersect.isSubSet(s1) ? "Yes" : "No") << endl;
     cout << "s1 is subset of s2? " << (s1.isSubSet(s2) ? "Yes" : "No") << endl;
     Set sEmpty;
     cout << "Empty set is subset of s1? " << (sEmpty.isSubSet(s1) ? "Yes" : "No") << endl;

     // Task
     Set uniqueNumbers;
     cout << "Enter numbers in [0, 10000] range (0 to stop input):" << endl;
     cin >> uniqueNumbers;
     cout << "Unique elements in descending order: ";
     uniqueNumbers.printDescending();

     return 0;
 }
