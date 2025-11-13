 #include <iostream>
 #include <cstring>

 using namespace std;

 class HugeInt {
 private:
     int* digits;
     int length;
     static int objectCount;

     void allocateAndCopy(const int* src, int len) {
         digits = new int[len];
         length = len;
         for (int i = 0; i < len; i++) {
             digits[i] = src[i];
         }
     }

     void normalize() {
         while (length > 1 && digits[length - 1] == 0) {
             length--;
         }
     }

 public:
     HugeInt() : digits(new int[1] {0}), length(1) { objectCount++; }

     explicit HugeInt(int num) : digits(nullptr), length(0) {
         if (num < 0) {
             cout << "HugeInt must be positive";
             return;
         };

         if (num == 0) {
             digits = new int[1] {0};
             length = 1;
         }
         else {
             int temp = num;
             while (temp > 0) {
                 length++;
                 temp /= 10;
             }

             digits = new int[length];
             for (int i = 0; num > 0; i++) {
                 digits[i] = num % 10;
                 num /= 10;
             }
         }
         objectCount++;
     }

     HugeInt(const HugeInt& other) : digits(nullptr) {
         allocateAndCopy(other.digits, other.length);
         objectCount++;
     }

     ~HugeInt() {
         delete[] digits;
         objectCount--;
     }


     HugeInt& operator=(const HugeInt& other) {
         if (this != &other) {
             delete[] digits;
             allocateAndCopy(other.digits, other.length);
         }
         return *this;
     }


     HugeInt operator+(const HugeInt& other) const {
         HugeInt result;
         int maxLen = max(length, other.length);
         delete[] result.digits;
         result.digits = new int[maxLen + 1];
         result.length = 0;

         int carry = 0;
         for (int i = 0; i < maxLen || carry; i++) {
             int sum = carry;
             if (i < length) sum += digits[i];
             if (i < other.length) sum += other.digits[i];

             result.digits[result.length++] = sum % 10;
             carry = sum / 10;
         }
         return result;
     }

     HugeInt& operator+=(const HugeInt& other) {
         *this = *this + other;
         return *this;
     }

     HugeInt& operator++() {
         *this += HugeInt(1);
         return *this;
     }

     HugeInt operator++(int) {
         HugeInt temp = *this;
         ++(*this);
         return temp;
     }

     bool operator==(const HugeInt& other) const {
         if (length != other.length) return false;
         for (int i = 0; i < length; i++) {
             if (digits[i] != other.digits[i]) return false;
         }
         return true;
     }

     bool operator<(const HugeInt& other) const {
         if (length != other.length) return length < other.length;
         for (int i = length - 1; i >= 0; i--) {
             if (digits[i] != other.digits[i])
                 return digits[i] < other.digits[i];
         }
         return false;
     }

     bool operator!=(const HugeInt& other) const { return !(*this == other); }
     bool operator<=(const HugeInt& other) const { return (*this < other) || (*this == other); }
     bool operator>(const HugeInt& other) const { return !(*this <= other); }
     bool operator>=(const HugeInt& other) const { return !(*this < other); }

     static int getObjectCount() { return objectCount; }

     friend ostream& operator<<(ostream& os, const HugeInt& num) {
         for (int i = num.length - 1; i >= 0; i--) {
             os << num.digits[i];
         }
         return os;
     }

     friend istream& operator>>(istream& is, HugeInt& num) {
         string input;
         is >> input;

         if (input.empty()) {
             num = HugeInt();
             return is;
         }

         for (char c : input) {
             if (c < '0' || c > '9') {
                 cout<<"Invalid digit in HugeInt input";
             }
         }

         delete[] num.digits;
         num.digits = new int[input.length()];
         num.length = input.length();

         for (int i = 0; i < num.length; i++) {
             num.digits[i] = input[num.length - 1 - i] - '0';
         }

         num.normalize();
         return is;
     }
 };

 int HugeInt::objectCount = 0;

 static HugeInt fibonacci(int n) {
     if (n == 0) return HugeInt(0);
     if (n == 1) return HugeInt(1);

     HugeInt a(0);
     HugeInt b(1);
     HugeInt c;

     for (int i = 2; i <= n; i++) {
         c = a + b;
         a = b;
         b = c;
     }

     return b;
 }

 int main() {

     HugeInt num1;
     HugeInt num2(12345);
     HugeInt num3 = num2;
     HugeInt num4;

     cout << "Enter a positive integer for num4: ";
     cin >> num4;
     if (cin.fail()) {
         cout << "Invalid input for num4!\n";
         return 1;
     }

     cout << "\nCreated objects:\n";
     cout << "num1: " << num1 << endl;
     cout << "num2: " << num2 << endl;
     cout << "num3: " << num3 << endl;
     cout << "num4: " << num4 << endl;

     HugeInt sum = num2 + num4;
     HugeInt sum2 = num1 + num3;
     num3 += num4;

     cout << "\nArithmetic operations:\n";
     cout << "num2 + num4 = " << sum << endl;
     cout << "num1 + num3 = " << sum2 << endl;
     cout << "num3 += num4: " << num3 << endl;

     cout << "\nIncrement operations:\n";
     cout << "num2++: " << num2++ << " (after: " << num2 << ")\n";
     cout << "++num2: " << ++num2 << " (after: " << num2 << ")\n";

     cout << "\nComparison operations:\n";
     cout << "num1 == num2: " << (num1 == num2) << endl;
     cout << "num1 < num3: " << (num1 < num3) << endl;
     cout << "num4 >= num2: " << (num4 >= num2) << endl;

     //Task

     cout << "\nFibonacci Calculation\n";
     int n;
     cout << "Enter n (0-10000): ";
     cin >> n;

     if (n < 0 || n > 10000) {
         cout << "Error: n must be between 0 and 10000\n";
         return 1;
     }

     HugeInt fib = fibonacci(n);
     cout << "Fibonacci(" << n << ") = " << fib << endl;

     cout << "\nTotal HugeInt objects created: "
         << HugeInt::getObjectCount() << endl;

     return 0;
 }
