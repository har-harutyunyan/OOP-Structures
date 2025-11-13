 #include <iostream>
 #include <cstring>
 #include <algorithm>
 #include <cctype>

using namespace std;

 class String {
 private:
     char* data;
     int length;
     static int objectCount;

     int kmpSearch(const String& pattern) const {
         if (pattern.length == 0) return 0;
         if (length < pattern.length) return -1;

         int* lps = new int[pattern.length]();
         int len = 0;

         for (int i = 1; i < pattern.length;) {
             if (pattern.data[i] == pattern.data[len]) {
                 lps[i++] = ++len;
             } else {
                 if (len != 0) len = lps[len - 1];
                 else lps[i++] = 0;
             }
         }

         int i = 0, j = 0;
         while (i < length && j < pattern.length) {
             if (data[i] == pattern.data[j]) {
                 i++; j++;
             } else {
                 if (j != 0) j = lps[j - 1];
                 else i++;
             }
         }

         delete[] lps;
         return (j == pattern.length) ? (i - j) : -1;
     }

 public:
     explicit String(const char* str = "") {
         if (str == nullptr) {
             length = 0;
             data = new char[1];
             data[0] = '\0';
         } else {
             length = static_cast<int>(strlen(str));
             data = new char[length + 1];
             strcpy(data, str);
         }
         objectCount++;
     }

     String(const String& other) : length(other.length) {
         data = new char[length + 1];
         strcpy(data, other.data);
         objectCount++;
     }

     String(String&& other) noexcept : data(other.data), length(other.length) {
         other.data = nullptr;
         other.length = 0;
     }

     String& operator=(String&& other) noexcept {
         if (this != &other) {
             delete[] data;
             data = other.data;
             length = other.length;
             other.data = nullptr;
             other.length = 0;
         }
         return *this;
     }

     String& operator=(const String& other) {
         if (this != &other) {
             delete[] data;
             length = other.length;
             data = new char[length + 1];
             strcpy(data, other.data);
         }
         return *this;
     }

     ~String() {
         delete[] data;
         objectCount--;
     }

     String operator+(const String& other) const {
         int newLength = this->length + other.length;
         char* newDataBuffer = new char[newLength + 1];

         strcpy(newDataBuffer, this->data);
         strcat(newDataBuffer, other.data);

         String result(newDataBuffer);
         delete[] newDataBuffer;
         return result;
     }

     String& operator+=(const String& other) {
         int newLength = this->length + other.length;
         char* newData = new char[newLength + 1];

         strcpy(newData, this->data);
         strcat(newData, other.data);

         delete[] data;
         data = newData;
         length = newLength;
         return *this;
     }

     char& operator[](int index) {
         if (index < 0 || index >= length) {
             cerr << "Index out of bounds\n";
             exit(1);
         }
         return data[index];
     }

     const char& operator[](int index) const {
         if (index < 0 || index >= length) {
             cerr << "Index out of bounds\n";
             exit(1);
         }
         return data[index];
     }

     static int getObjectCount() { return objectCount; }

     bool operator==(const String& other) const {
         if (length != other.length) {
             return false;
         }
         return strcmp(data, other.data) == 0;
     }

     bool operator!=(const String& other) const {
         return !(*this == other);
     }

     int indexOf(const String& substr) const {
         return kmpSearch(substr);
     }

     int getLength() const {
         return length;
     }

     friend ostream& operator<<(ostream& os, const String& str) {
         return os << str.data;
     }

     friend istream& operator>>(istream& is, String& str) {
         const int INITIAL_BUFFER_SIZE = 64;
         char* tempBuffer = new char[INITIAL_BUFFER_SIZE];
         int currentLength = 0;
         int currentCapacity = INITIAL_BUFFER_SIZE;

         char c;
         while (is.get(c) && isspace(c) && c != EOF) {
         }

         if (!is.fail() && !isspace(c) && c != EOF) {
             tempBuffer[currentLength++] = c;
         }

         while (is.get(c) && !isspace(c) && c != EOF) {
             if (currentLength >= currentCapacity - 1) {
                 currentCapacity *= 2;
                 char* newBuffer = new char[currentCapacity];
                 memcpy(newBuffer, tempBuffer, currentLength);
                 delete[] tempBuffer;
                 tempBuffer = newBuffer;
             }
             tempBuffer[currentLength++] = c;
         }

         if (isspace(c) && c != EOF) {
             is.putback(c);
         }

         tempBuffer[currentLength] = '\0';

         str = String(tempBuffer);

         delete[] tempBuffer;
         return is;
     }
 };

 int String::objectCount = 0;

 static int findLongestAsequence(const String& str) {
     int maxCount = 0;
     int currentCount = 0;

     for (int i = 0; i < str.getLength(); i++) {
         if (str[i] == 'a') {
             currentCount++;
             if (currentCount > maxCount) {
                 maxCount = currentCount;
             }
         } else {
             currentCount = 0;
         }
     }
     return maxCount;
 }

 int main() {
     String s1("abbaaacadaaa");
     String s2("bbbb");
     String s3("aaaa");
     String s4;

     // Test static object count
     cout << "Initial String objects: " << String::getObjectCount() << endl;

     // Test input operator (>>), should handle long inputs safely
     cout << "Enter a word: ";
     cin >> s4;

     // Test output operator (<<)
     cout << "\nRows:\n";
     cout << "s1: " << s1 << endl;
     cout << "s2: " << s2 << endl;
     cout << "s3: " << s3 << endl;
     cout << "s4: " << s4 << endl;

     // Task: Test finding longest 'a' sequence
     cout << "\nThe longest sequence of 'a':\n";
     int max1 = findLongestAsequence(s1);
     int max2 = findLongestAsequence(s2);
     int max3 = findLongestAsequence(s3);
     int max4 = findLongestAsequence(s4);
     int maxLength = max(max1, max(max2, max(max3, max4)));
     cout << maxLength << endl;

     //Test static object count again
     cout << "\nQuantity of String objects: " << String::getObjectCount() << endl;

     // Test concatenation operator (+)
     String s5 = s1 + s3;
     cout << "\ns1 + s3 (s5): " << s5 << endl;

     // Test getLength()
     cout << "Length of s5: " << s5.getLength() << endl;
     cout << "Quantity of String objects: " << String::getObjectCount() << endl;

     // Test concatenation assignment operator (+=)
     s1 += s2;
     cout << "\ns1 after s1 += s2: " << s1 << endl;
     // h. Test getLength()
     cout << "Length of s1: " << s1.getLength() << endl;
     cout << "Quantity of String objects: " << String::getObjectCount() << endl;

     // Test indexOf function
     String sub("aaa");
     cout << "\n'aaa' position in s1: " << s1.indexOf(sub) << endl;
     String non_existent_sub("xyz");
     cout << "'xyz' position in s1: " << s1.indexOf(non_existent_sub) << endl;

     // Test indexing operator ([]) for modification (non-const)
     char original_char_s1_2 = s1[2];
     char original_char_s1_3 = s1[3];
     cout << "\nOriginal s1[2]: " << original_char_s1_2 << ", s1[3]: " << original_char_s1_3 << endl;
     s1[2] = 'A';
     s1[3] = 'B';
     cout << "Modified s1: " << s1 << endl;
     cout << "New length of 'a' in s1: " << findLongestAsequence(s1) << endl;

     // Test indexing operator ([]) for access (const)
     const String const_str("constant");
     cout << "const_str[0]: " << const_str[0] << endl;

     // Test comparison operators (== and !=)
     String comp_str1("hello");
     String comp_str2("hello");
     String comp_str3("world");
     cout << "\nComparison: " << endl;
     cout << "comp_str1 == comp_str2: " << (comp_str1 == comp_str2 ? "true" : "false") << endl;
     cout << "comp_str1 != comp_str3: " << (comp_str1 != comp_str3 ? "true" : "false") << endl;

     // Final check of object count before program exit
     cout << "\nFinal quantity of String objects before main exit: " << String::getObjectCount() << endl;

     // Example of intentional out-of-bounds access (will cause program to exit as per your constraint)
     // std::cout << s1[1000] << std::endl; // Uncomment to test exit(1)

     return 0;
 }
