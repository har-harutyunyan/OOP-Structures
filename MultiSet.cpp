 #include <iostream>
 #include <algorithm>

 using namespace std;

 const int MAX_VALUE = 10000;
 const int COUNTS_ARRAY_SIZE = MAX_VALUE + 1;

 class MultiSet {
 private:
     int counts[COUNTS_ARRAY_SIZE];
     int totalSize;

     bool isValid(int value) const {
         return value >= 0 && value <= MAX_VALUE;
     }

 public:
     MultiSet() : totalSize(0) {
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             counts[i] = 0;
         }
     }

     MultiSet(const int* arr, int n) : totalSize(0) {
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             counts[i] = 0;
         }
         for (int i = 0; i < n; ++i) {
             if (isValid(arr[i])) {
                 counts[arr[i]]++;
                 totalSize++;
             }
         }
     }

     MultiSet(const MultiSet& other) : totalSize(other.totalSize) {
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             counts[i] = other.counts[i];
         }
     }

     MultiSet& operator=(const MultiSet& other) {
         if (this != &other) {
             totalSize = other.totalSize;
             for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
                 counts[i] = other.counts[i];
             }
         }
         return *this;
     }

     ~MultiSet() {
     }

     void add(int value) {
         if (isValid(value)) {
             counts[value]++;
             totalSize++;
         }
     }

     void remove(int value) {
         if (isValid(value) && counts[value] > 0) {
             counts[value]--;
             totalSize--;
         }
     }

     MultiSet operator|(const MultiSet& other) const {
         MultiSet result;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             result.counts[i] = this->counts[i] + other.counts[i];
         }
         result.totalSize = this->totalSize + other.totalSize;
         return result;
     }

     MultiSet& operator|=(const MultiSet& other) {
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             this->counts[i] += other.counts[i];
         }
         this->totalSize += other.totalSize;
         return *this;
     }

     MultiSet operator&(const MultiSet& other) const {
         MultiSet result;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             result.counts[i] = std::min(this->counts[i], other.counts[i]);
             result.totalSize += result.counts[i];
         }
         return result;
     }

     MultiSet& operator&=(const MultiSet& other) {
         this->totalSize = 0;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             this->counts[i] = std::min(this->counts[i], other.counts[i]);
             this->totalSize += this->counts[i];
         }
         return *this;
     }

     MultiSet operator-(const MultiSet& other) const {
         MultiSet result;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             result.counts[i] = std::max(0, this->counts[i] - other.counts[i]);
             result.totalSize += result.counts[i];
         }
         return result;
     }

     MultiSet& operator-=(const MultiSet& other) {
         this->totalSize = 0;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             this->counts[i] = std::max(0, this->counts[i] - other.counts[i]);
             this->totalSize += this->counts[i];
         }
         return *this;
     }

     int getCount(int value) const {
         if (isValid(value)) {
             return counts[value];
         }
         return 0;
     }

     bool isSubSet(const MultiSet& other) const {
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             if (this->counts[i] > other.counts[i]) {
                 return false;
             }
         }
         return true;
     }

     bool operator==(const MultiSet& other) const {
         if (this->totalSize != other.totalSize) {
             return false;
         }
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             if (this->counts[i] != other.counts[i]) {
                 return false;
             }
         }
         return true;
     }

     bool operator!=(const MultiSet& other) const {
         return !(*this == other);
     }

     int getTotalSize() const {
         return totalSize;
     }

     friend ostream& operator<<(ostream& os, const MultiSet& ms) {
         os << "{ ";
         bool first = true;
         for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
             for (int j = 0; j < ms.counts[i]; ++j) {
                 if (!first) {
                     os << ", ";
                 }
                 os << i;
                 first = false;
             }
         }
         os << " }";
         return os;
     }

     friend istream& operator>>(istream& is, MultiSet& ms) {
         ms = MultiSet();
         int value;
         while (is >> value && value != 0) {
             ms.add(value);
         }
         return is;
     }
 };

 int main() {
     // Testing Constructor from Array and Difference Operator
     int arr1[] = { 1, 2, 2, 3, 10001, -5, 1 };
     MultiSet set1(arr1, sizeof(arr1) / sizeof(arr1[0]));
     cout << "set1 (from array {1, 2, 2, 3, 10001, -5, 1}): " << set1 << endl;

     int arr2[] = { 2, 3, 4, 4, 5 };
     MultiSet set2(arr2, sizeof(arr2) / sizeof(arr2[0]));
     cout << "set2 (from array {2, 3, 4, 4, 5}): " << set2 << endl;

     MultiSet diffSet = set1 - set2;
     cout << "Difference (set1 - set2): " << diffSet << endl;

     MultiSet set1_copy = set1;
     set1_copy -= set2;
     cout << "set1_copy after (set1_copy -= set2): " << set1_copy << endl;
     cout << endl;

     // Testing isSubSet Function
     int arr3[] = { 2, 2 };
     MultiSet subsetTest(arr3, sizeof(arr3) / sizeof(arr3[0]));
     cout << "set1 contents: " << set1 << endl;
     cout << "subsetTest contents: " << subsetTest << endl;

     cout << "Count of 2 in set1: " << set1.getCount(2) << endl;
     cout << "Count of 2 in subsetTest: " << subsetTest.getCount(2) << endl;

     cout << "Is {2, 2} a subset of set1? " << (subsetTest.isSubSet(set1) ? "Yes" : "No") << endl;

     cout << "Is set1 a subset of {2, 2}? " << (set1.isSubSet(subsetTest) ? "Yes" : "No") << endl;
     cout << endl;

     // Testing other MultiSet functionalities (Union, Intersection, Equality, GetCount)
     MultiSet unionSet = set1 | set2;
     cout << "Union (set1 | set2): " << unionSet << endl;

     MultiSet intersectSet = set1 & set2;
     cout << "Intersection (set1 & set2): " << intersectSet << endl;

     int arr4[] = { 1, 2, 2, 3, 1 };
     MultiSet set4(arr4, sizeof(arr4) / sizeof(arr4[0]));
     cout << "set4 (from array {1, 2, 2, 3, 1}): " << set4 << endl;

     cout << "Is set1 == set4? " << (set1 == set4 ? "Yes" : "No") << endl;
     cout << "Is set1 != set2? " << (set1 != set2 ? "Yes" : "No") << endl;

     cout << "Count of 2 in set1: " << set1.getCount(2) << endl << endl;

     // Solving the MultiSet Problem
     MultiSet inputMultiSet;
     cout << "Enter numbers in [0, " << MAX_VALUE << "] range (enter 0 to stop): ";
     cin >> inputMultiSet;

     if (inputMultiSet.getTotalSize() == 0) {
         cout << "No valid numbers were entered." << endl;
         return 0;
     }

     int maxCount = 0;
     int minCount = -1;
     int mostFrequent = -1;
     int leastFrequent = -1;
     bool firstElementFound = false;

     for (int i = 0; i < COUNTS_ARRAY_SIZE; ++i) {
         int currentCount = inputMultiSet.getCount(i);

         if (currentCount > 0) {
             if (!firstElementFound) {
                 minCount = currentCount;
                 leastFrequent = i;
                 firstElementFound = true;
             }

             if (currentCount > maxCount) {
                 maxCount = currentCount;
                 mostFrequent = i;
             }
             if (currentCount < minCount) {
                 minCount = currentCount;
                 leastFrequent = i;
             }
         }
     }

     cout << "Most frequent element: " << mostFrequent << " (appears " << maxCount << " times)" << endl;
     cout << "Least frequent element: " << leastFrequent << " (appears " << minCount << " times)" << endl;

     return 0;
 }
