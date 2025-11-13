 #include <iostream>
 #include <cstdlib> // For exit()
 #include <string>  // For std::string in operator>>

 using namespace std;

 class BitVector {
 private:
     bool* bits;
     int length;

     void checkLength(const BitVector& other) const {
         if (length != other.length) {
             cerr << "Error: BitVectors must have the same length" << endl;
             exit(EXIT_FAILURE); // Terminate program on error
         }
     }

     void checkIndex(int index) const {
         if (index < 0 || index >= length) {
             cerr << "Error: Index out of range" << endl;
             exit(EXIT_FAILURE); // Terminate program on error
         }
     }

 public:
     // Constructor with int parameter (explicit)
     explicit BitVector(int size) : length(size) {
         if (size <= 0) {
             cerr << "Error: Size must be positive" << endl;
             exit(EXIT_FAILURE);
         }
         bits = new bool[size];
         for (int i = 0; i < size; ++i) {
             bits[i] = false; // Initialize all bits to 0
         }
     }

     // Constructor with bool* and int parameters
     BitVector(const bool* arr, int size) : length(size) {
         if (size <= 0) {
             cerr << "Error: Size must be positive" << endl;
             exit(EXIT_FAILURE);
         }
         bits = new bool[size];
         for (int i = 0; i < size; ++i) {
             bits[i] = arr[i]; // Copy bits from array
         }
     }

     // Copy constructor
     BitVector(const BitVector& other) : length(other.length) {
         bits = new bool[length];
         for (int i = 0; i < length; ++i) {
             bits[i] = other.bits[i]; // Deep copy
         }
     }

     // Assignment operator
     BitVector& operator=(const BitVector& other) {
         if (this != &other) { // Handle self-assignment
             delete[] bits; // Deallocate old memory
             length = other.length;
             bits = new bool[length]; // Allocate new memory
             for (int i = 0; i < length; ++i) {
                 bits[i] = other.bits[i]; // Deep copy
             }
         }
         return *this;
     }

     // Destructor
     ~BitVector() {
         delete[] bits; // Free dynamically allocated memory
     }

     // Bitwise OR (|)
     BitVector operator|(const BitVector& other) const {
         checkLength(other); // Ensure lengths are compatible
         BitVector result(length);
         for (int i = 0; i < length; ++i) {
             result.bits[i] = bits[i] || other.bits[i];
         }
         return result;
     }

     // Bitwise OR assignment (|=)
     BitVector& operator|=(const BitVector& other) {
         checkLength(other); // Ensure lengths are compatible
         for (int i = 0; i < length; ++i) {
             bits[i] = bits[i] || other.bits[i];
         }
         return *this;
     }

     // Bitwise AND (&)
     BitVector operator&(const BitVector& other) const {
         checkLength(other); // Ensure lengths are compatible
         BitVector result(length);
         for (int i = 0; i < length; ++i) {
             result.bits[i] = bits[i] && other.bits[i];
         }
         return result;
     }

     // Bitwise AND assignment (&=)
     BitVector& operator&=(const BitVector& other) {
         checkLength(other); // Ensure lengths are compatible
         for (int i = 0; i < length; ++i) {
             bits[i] = bits[i] && other.bits[i];
         }
         return *this;
     }

     // Right shift (>>)
     BitVector operator>>(int shift) const {
         if (shift < 0) {
             cerr << "Error: Shift amount must be non-negative" << endl;
             exit(EXIT_FAILURE);
         }
         BitVector result(length); // All bits initialized to false (0)

         // If shift is greater than or equal to length, result is all zeros.
         // The default constructor already sets to zeros, so no specific loop needed.
         if (shift >= length) {
             return result;
         }

         // Shift bits from higher indices to lower indices
         // e.g., for bv = 10110, shift = 2, result = 00101
         // result[0] = bv[2], result[1] = bv[3], result[2] = bv[4]
         for (int i = shift; i < length; ++i) {
             result.bits[i - shift] = bits[i];
         }
         // The remaining bits at the end of 'result' will be 0 due to initialization
         return result;
     }

     // Right shift assignment (>>=)
     BitVector& operator>>=(int shift) {
         if (shift < 0) {
             cerr << "Error: Shift amount must be non-negative" << endl;
             exit(EXIT_FAILURE);
         }

         if (shift >= length) { // If shift is greater than or equal to length, all bits become 0
             for (int i = 0; i < length; ++i) {
                 bits[i] = false;
             }
             return *this;
         }

         // Shift bits from higher indices to lower indices
         for (int i = shift; i < length; ++i) {
             bits[i - shift] = bits[i];
         }
         // Set the newly introduced bits (at the higher end) to false
         for (int i = length - shift; i < length; ++i) {
             bits[i] = false;
         }
         return *this;
     }

     // Indexing operator [] proxy class
     class BitProxy {
     private:
         BitVector& bv; // Reference to the parent BitVector
         int index;     // Index of the bit this proxy represents
     public:
         // Constructor
         BitProxy(BitVector& bv, int index) : bv(bv), index(index) {}

         // Allows reading the bit (e.g., bool b = bv[i];)
         operator bool() const {
             return bv.bits[index];
         }

         // Allows assigning a boolean value to the bit (e.g., bv[i] = true;)
         BitProxy& operator=(bool value) {
             bv.bits[index] = value;
             return *this;
         }

         // Allows assigning from another BitProxy (e.g., bv[0] = bv[1];)
         BitProxy& operator=(const BitProxy& other) {
             bv.bits[index] = static_cast<bool>(other); // Assign the boolean value of 'other'
             return *this;
         }
     };

     // Non-const indexing operator (for read/write access)
     BitProxy operator[](int index) {
         checkIndex(index); // Validate index
         return BitProxy(*this, index);
     }

     // Const indexing operator (for read-only access on const objects)
     bool operator[](int index) const {
         checkIndex(index); // Validate index
         return bits[index];
     }

     // getLength function
     int getLength() const {
         return length;
     }

     // Output stream operator (<<)
     friend ostream& operator<<(ostream& os, const BitVector& bv) {
         for (int i = 0; i < bv.length; ++i) {
             os << (bv.bits[i] ? '1' : '0'); // Print '1' for true, '0' for false
         }
         return os;
     }

     // Input stream operator (>>)
     friend istream& operator>>(istream& is, BitVector& bv) {
         string input;
         is >> input; // Read the bit sequence as a string
         if ((int)input.length() != bv.length) {
             cerr << "Error: Input length (" << input.length() << ") must match BitVector length (" << bv.length << ")" << endl;
             exit(EXIT_FAILURE);
         }
         for (int i = 0; i < bv.length; ++i) {
             if (input[i] == '0') {
                 bv.bits[i] = false;
             } else if (input[i] == '1') {
                 bv.bits[i] = true;
             } else {
                 cerr << "Error: Input must contain only 0s and 1s" << endl;
                 exit(EXIT_FAILURE);
             }
         }
         return is;
     }
 };

 // Problem: Function to count zero bits after a bitwise AND operation
 int countZerosAfterAND(const BitVector& bv1, const BitVector& bv2) {
     BitVector result = bv1 & bv2; // Perform bitwise AND
     int zeroCount = 0;
     for (int i = 0; i < result.getLength(); ++i) {
         if (!result[i]) { // Use the [] operator to access bits
             zeroCount++;
         }
     }
     return zeroCount;
 }

 int main() {
     // Testing constructors and AND operation (Problem 5 setup)
     bool arr1_data[] = { 1, 0, 1, 0, 1, 0, 1, 0 }; // Example bit pattern
     bool arr2_data[] = { 1, 1, 0, 0, 1, 1, 0, 0 }; // Example bit pattern

     BitVector bv3(arr1_data, 8);
     BitVector bv4(arr2_data, 8);

     BitVector andResult = bv3 & bv4;
     cout << "AND result:  " << andResult << endl;

     int zeroCount = countZerosAfterAND(bv3, bv4);
     cout << "Number of 0s in AND result: " << zeroCount << endl << endl;

     // Initial BitVectors for general testing
     bool data1[] = { 1, 0, 1, 0, 1, 0, 1, 0 }; // 10101010
     bool data2[] = { 1, 1, 0, 0, 1, 1, 0, 0 }; // 11001100
     BitVector bv1(data1, 8);
     BitVector bv2(data2, 8);

     cout << "Initial BitVectors:\n";
     cout << "bv1: " << bv1 << "\n";
     cout << "bv2: " << bv2 << "\n\n";

     // d. Bitwise OR (| and |=)
     BitVector bv_or = bv1 | bv2;
     cout << "Bitwise OR (bv1 | bv2): " << bv_or << "\n"; // Expected: 11101110
     bv1 |= bv2;
     cout << "Bitwise OR assign (bv1 |= bv2): " << bv1 << "\n\n"; // Expected: 11101110 (bv1 is now changed)

     // Using original bv2 for further tests
     bv1 = BitVector(data1, 8); // Reset bv1 to original state 10101010

     // Bitwise AND (& and &=)
     BitVector bv_and = bv1 & bv2;
     cout << "Bitwise AND (bv1 & bv2): " << bv_and << "\n"; // Expected: 10001000
     bv1 &= bv2;
     cout << "Bitwise AND assign (bv1 &= bv2): " << bv1 << "\n\n"; // Expected: 10001000 (bv1 is now changed)

     // Reset bv1 to original state 10101010
     bv1 = BitVector(data1, 8);

     // Right shift (>>) and (>>=)
     BitVector bv_shifted_copy = bv1 >> 2; // Shift bv1 (10101010) right by 2
     cout << "Right shift (bv1 >> 2): " << bv_shifted_copy << "\n"; // Expected: 00101010

     BitVector bv_shifted_inplace = BitVector(data1, 8); // Start with a fresh copy
     bv_shifted_inplace >>= 4; // Shift 10101010 right by 4
     cout << "Right shift assign (bv_shifted_inplace >>= 4): " << bv_shifted_inplace << "\n\n"; // Expected: 00001010

     // Indexing ([])
     cout << "Original bv1: " << bv1 << "\n"; // bv1 is 10101010
     bv1[1] = true; // Modify bv1[1] (second bit) to 1 -> 11101010
     cout << "Modified bv1[1] to true: " << bv1 << "\n";
     bv1[4] = false; // Modify bv1[4] (fifth bit) to 0 -> 11100010
     cout << "Modified bv1[4] to false: " << bv1 << "\n";

     const BitVector bv_const = bv1; // Create a const BitVector for testing const []
     cout << "Access bv_const[0]: " << (bv_const[0] ? '1' : '0') << "\n"; // Expected: 1
     cout << "Access bv_const[1]: " << (bv_const[1] ? '1' : '0') << "\n"; // Expected: 1
     cout << "Access bv_const[4]: " << (bv_const[4] ? '1' : '0') << "\n\n"; // Expected: 0

     // getLength()
     cout << "Length of bv1: " << bv1.getLength() << "\n\n"; // Expected: 8

     // I/O (>> and <<)
     BitVector bv_input(4); // Create a BitVector of length 4 for input
     cout << "Enter a 4-bit sequence (e.g., 1010): ";
     cin >> bv_input; // Input for bv_input
     cout << "You entered: " << bv_input << "\n";

     return 0;
 }
