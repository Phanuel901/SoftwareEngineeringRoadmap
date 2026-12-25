/*
 * ============================================================================
 *  STUDENT GRADEBOOK MANAGER  -  a single-file C++ learning project
 * ============================================================================
 *  Covers everything from "Hello World" up to and including FUNCTIONS:
 *
 *    1.  Preprocessor, headers, namespaces, comments
 *    2.  Variables, data types, constants (const / constexpr), sizeof
 *    3.  Operators: arithmetic, relational, logical, assignment, bitwise,
 *        increment/decrement, ternary
 *    4.  Type conversion and casting (implicit + static_cast)
 *    5.  Input / output (cin, cout, getline, iomanip formatting)
 *    6.  Conditionals: if / else if / else, switch, ternary
 *    7.  Loops: for, while, do-while, break, continue, nested loops
 *    8.  Arrays: 1D, 2D (parallel arrays), passing arrays to functions
 *    9.  Strings: std::string and its common operations
 *   10.  Functions: prototypes, parameters, return values, default arguments,
 *        overloading, pass by value, pass by reference, const reference,
 *        recursion, inline functions, static local variables, scope
 *
 *  HOW TO READ THIS FILE
 *    - Read top to bottom once. Then start at main() and follow each call.
 *    - Every section is labelled with the concept it demonstrates.
 *    - Option 9 in the menu runs a "concept tour" that prints what each
 *      basic concept does, so you can compare output with the code.
 *
 *  Build (any of these):  g++ -std=c++17 gradebook.cpp -o gradebook
 * ============================================================================
 */

// ---------------------------------------------------------------------------
// SECTION 1: PREPROCESSOR DIRECTIVES AND NAMESPACES
// #include copies the contents of a header into this file before compiling.
// ---------------------------------------------------------------------------
#include <iostream>   // cin, cout, endl
#include <iomanip>    // setw, setprecision, fixed, left, right
#include <string>     // std::string, getline
#include <limits>     // numeric_limits (min/max of types, used to clear input)
#include <cctype>     // tolower, isdigit

using namespace std;  // lets us write cout instead of std::cout

// ---------------------------------------------------------------------------
// SECTION 2: CONSTANTS AND GLOBAL VARIABLES
// constexpr = value known at compile time. const = value cannot change.
// Globals live for the whole program and are visible to every function.
// ---------------------------------------------------------------------------
constexpr int MAX_STUDENTS = 50;       // array capacity
constexpr int NUM_SUBJECTS = 4;        // columns in the score table
constexpr int REPORT_WIDTH = 90;       // width of the printed table
constexpr double PASS_MARK = 50.0;     // average needed to pass

const string SUBJECT_NAMES[NUM_SUBJECTS] = {
    "Math", "Physics", "Programming", "English"
};

// "Parallel arrays": names[i] and scores[i][...] describe the SAME student.
string names[MAX_STUDENTS];                    // 1D array of strings
double scores[MAX_STUDENTS][NUM_SUBJECTS];     // 2D array: rows=students
int g_studentCount = 0;                        // how many slots are in use

// ---------------------------------------------------------------------------
// SECTION 3: FUNCTION PROTOTYPES (declarations)
// A prototype tells the compiler a function exists BEFORE its definition.
// This lets main() sit at the top of the logic while bodies come later.
// Default arguments are written ONLY in the prototype, not the definition.
// ---------------------------------------------------------------------------

// --- Output helpers ---
void printLine(char ch = '-', int length = REPORT_WIDTH);   // default args
void printHeader(const string& title);                      // const reference
void showMenu();

// --- Input helpers (validation loops) ---
int    readInt(const string& prompt, int minVal, int maxVal);
double readDouble(const string& prompt, double minVal, double maxVal);
string readLine(const string& prompt);

// --- String helpers ---
string toLower(string text);          // pass by VALUE: we modify our own copy
string trim(const string& text);

// --- Math helpers: OVERLOADED functions (same name, different parameters) ---
int    maxOf(int a, int b);
double maxOf(double a, double b);
double maxOf(double a, double b, double c);
inline int square(int x) { return x * x; }   // inline: small, defined here

// --- Array helpers (arrays are passed by address, never copied) ---
double calculateAverage(const double marks[], int size);
void   getMinMax(const double marks[], int size, double& minOut, double& maxOut);

// --- Swapping: pass by REFERENCE so the originals change ---
void swapStrings(string& a, string& b);
void swapDoubles(double& a, double& b);

// --- Grade logic ---
double studentAverage(int index);
char   getGrade(double average);
string gradeRemark(char grade);

// --- Gradebook operations ---
void loadSampleData();
void addStudent();
void showReport();
void showStatistics();
void sortByAverage();
void searchStudent();
void updateScore();
void removeStudent();
int  findStudent(const string& query);
int  nextReportNumber();               // uses a STATIC local variable

// --- Recursion examples ---
long long factorial(int n);
int       fibonacci(int n);
int       sumDigits(int n);
bool      isPalindrome(const string& s, int left, int right);

// --- Teaching demos ---
void conceptTour();
void functionPlayground();

// ===========================================================================
//                                   MAIN
// ===========================================================================
int main() {
    loadSampleData();                 // start with 5 students already loaded

    int choice;                       // declared outside so the loop can use it

    // do-while: the body ALWAYS runs at least once, then checks the condition.
    do {
        showMenu();
        choice = readInt("Choose an option (0-10): ", 0, 10);
        cout << endl;

        // switch: picks one branch based on an integer value.
        // Each case needs `break` or execution "falls through" to the next.
        switch (choice) {
            case 1:  addStudent();         break;
            case 2:  showReport();         break;
            case 3:  showStatistics();     break;
            case 4:  sortByAverage();      break;
            case 5:  searchStudent();      break;
            case 6:  updateScore();        break;
            case 7:  removeStudent();      break;
            case 8:  functionPlayground(); break;
            case 9:  conceptTour();        break;
            case 10: loadSampleData();
                     cout << "Sample data reloaded." << endl;
                     break;
            case 0:  cout << "Goodbye!" << endl; break;
            default: cout << "Unknown option." << endl;   // safety net
        }

        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.get();                // waits for the user to press Enter
        }
    } while (choice != 0);

    return 0;                         // 0 = program finished successfully
}

// ===========================================================================
//                         OUTPUT HELPER FUNCTIONS
// ===========================================================================

// Default arguments: printLine() prints 90 dashes, printLine('=') prints 90
// equals signs, printLine('*', 20) prints 20 stars.
void printLine(char ch, int length) {
    for (int i = 0; i < length; i++) {     // classic counting for-loop
        cout << ch;
    }
    cout << endl;
}

// const string& = "read-only reference": no copy is made (fast) and the
// function is not allowed to change the caller's string.
void printHeader(const string& title) {
    printLine('=');
    cout << "  " << title << endl;
    printLine('=');
}

void showMenu() {
    cout << endl;
    printHeader("STUDENT GRADEBOOK MANAGER");
    cout << "  1. Add a student" << endl;
    cout << "  2. Show full report" << endl;
    cout << "  3. Show class statistics" << endl;
    cout << "  4. Sort students by average (highest first)" << endl;
    cout << "  5. Search for a student" << endl;
    cout << "  6. Update a score" << endl;
    cout << "  7. Remove a student" << endl;
    cout << "  8. Functions playground (recursion, overloading, ...)" << endl;
    cout << "  9. Concept tour (variables, operators, casting, ...)" << endl;
    cout << " 10. Reload sample data" << endl;
    cout << "  0. Exit" << endl;
    printLine('-');
}

// ===========================================================================
//                    INPUT HELPERS (validation with while)
// ===========================================================================

// Keeps asking until the user types an integer inside [minVal, maxVal].
int readInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {                              // infinite loop, exit by return
        cout << prompt;
        // `cin >> value` is true only if a valid int was read.
        if (cin >> value && value >= minVal && value <= maxVal) {
            // Throw away the leftover newline so a later getline works.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input. Enter a whole number from "
             << minVal << " to " << maxVal << "." << endl;
        cin.clear();                            // reset the error flags
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // discard junk
    }
}

double readDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Invalid input. Enter a number from "
             << minVal << " to " << maxVal << "." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// getline reads a WHOLE line including spaces (cin >> stops at a space).
string readLine(const string& prompt) {
    string line;
    cout << prompt;
    getline(cin, line);
    return trim(line);
}

// ===========================================================================
//                            STRING HELPERS
// ===========================================================================

// Pass by VALUE: `text` is a private copy, so changing it does not affect
// the caller's string. We return the modified copy.
string toLower(string text) {
    for (size_t i = 0; i < text.length(); i++) {
        // static_cast avoids undefined behaviour with negative char values.
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

// Removes spaces from both ends of a string.
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t");
    if (start == string::npos) {          // string::npos = "not found"
        return "";                        // string is all whitespace / empty
    }
    size_t end = text.find_last_not_of(" \t");
    return text.substr(start, end - start + 1);   // substr(position, length)
}

// ===========================================================================
//                 MATH HELPERS (overloading + inline)
// ===========================================================================

// FUNCTION OVERLOADING: three functions named maxOf. The compiler chooses
// the right one from the number and types of arguments you pass.
int maxOf(int a, int b) {
    return (a > b) ? a : b;               // ternary operator: condition ? x : y
}

double maxOf(double a, double b) {
    return (a > b) ? a : b;
}

double maxOf(double a, double b, double c) {
    return maxOf(maxOf(a, b), c);         // a function calling other overloads
}

// (square() is an inline function defined in the prototype section.)

// ===========================================================================
//                     ARRAY HELPERS (arrays + functions)
// ===========================================================================

// Arrays CANNOT be copied into a function: only the address of the first
// element is passed. That is why `size` must be passed separately.
// `const` promises this function will not modify the array.
double calculateAverage(const double marks[], int size) {
    if (size <= 0) {
        return 0.0;                       // guard against division by zero
    }
    double total = 0.0;
    for (int i = 0; i < size; i++) {
        total += marks[i];                // compound assignment: total = total + ...
    }
    return total / size;                  // double / int -> double division
}

// Returns TWO results using reference parameters (a function can only
// `return` one value, but it can write into references).
void getMinMax(const double marks[], int size, double& minOut, double& maxOut) {
    if (size <= 0) {
        minOut = 0.0;
        maxOut = 0.0;
        return;                           // early exit from a void function
    }
    minOut = marks[0];
    maxOut = marks[0];
    for (int i = 1; i < size; i++) {
        if (marks[i] < minOut) minOut = marks[i];
        if (marks[i] > maxOut) maxOut = marks[i];
    }
}

// ===========================================================================
//                    SWAP FUNCTIONS (pass by reference)
// ===========================================================================
void swapStrings(string& a, string& b) {
    string temp = a;
    a = b;
    b = temp;
}

void swapDoubles(double& a, double& b) {
    double temp = a;
    a = b;
    b = temp;
}

// ===========================================================================
//                              GRADE LOGIC
// ===========================================================================

double studentAverage(int index) {
    // scores[index] is row `index` of the 2D array (a 1D array of 4 doubles).
    return calculateAverage(scores[index], NUM_SUBJECTS);
}

// if / else if / else chain: conditions are tested top to bottom and the
// first true one wins, so the ORDER matters.
char getGrade(double average) {
    if (average >= 80.0) {
        return 'A';
    } else if (average >= 70.0) {
        return 'B';
    } else if (average >= 60.0) {
        return 'C';
    } else if (average >= PASS_MARK) {
        return 'D';
    } else {
        return 'F';
    }
}

// switch on a char. Several `case` labels can share one block.
string gradeRemark(char grade) {
    switch (grade) {
        case 'A': return "Excellent";
        case 'B': return "Very good";
        case 'C': return "Good";
        case 'D': return "Pass";
        case 'F': return "Fail";
        default:  return "Unknown";
    }
}

// ===========================================================================
//                         STATIC LOCAL VARIABLE
// ===========================================================================
// A `static` local is created ONCE and keeps its value between calls.
// A normal local would be recreated (and reset to 1000) on every call.
int nextReportNumber() {
    static int counter = 1000;
    counter++;
    return counter;
}

// ===========================================================================
//                          GRADEBOOK OPERATIONS
// ===========================================================================

void loadSampleData() {
    // 2D array initializer: one inner {} per student.
    const double sample[5][NUM_SUBJECTS] = {
        {85, 78, 92, 74},
        {55, 62, 48, 70},
        {91, 88, 95, 89},
        {40, 35, 52, 45},
        {67, 72, 60, 78}
    };
    const string sampleNames[5] = {
        "Amani Otieno", "Brian Mwangi", "Cynthia Wanjiru",
        "David Kamau", "Esther Njeri"
    };

    g_studentCount = 0;                   // reset the list
    for (int i = 0; i < 5; i++) {
        names[i] = sampleNames[i];
        for (int j = 0; j < NUM_SUBJECTS; j++) {      // NESTED loop
            scores[i][j] = sample[i][j];
        }
        g_studentCount++;                 // post-increment: adds 1
    }
}

void addStudent() {
    printHeader("ADD STUDENT");

    if (g_studentCount >= MAX_STUDENTS) {
        cout << "The gradebook is full (" << MAX_STUDENTS << " students)." << endl;
        return;
    }

    string name = readLine("Student name: ");
    if (name.empty()) {
        cout << "Name cannot be empty. Cancelled." << endl;
        return;
    }

    names[g_studentCount] = name;
    for (int s = 0; s < NUM_SUBJECTS; s++) {
        scores[g_studentCount][s] =
            readDouble("  " + SUBJECT_NAMES[s] + " score (0-100): ", 0.0, 100.0);
    }
    g_studentCount++;

    cout << "\nAdded " << name << " successfully." << endl;
}

void showReport() {
    printHeader("FULL REPORT  (report no. " + to_string(nextReportNumber()) + ")");

    if (g_studentCount == 0) {
        cout << "No students yet." << endl;
        return;
    }

    // iomanip: left/right alignment and column widths.
    cout << left << setw(4) << "#" << setw(20) << "Name";
    for (int s = 0; s < NUM_SUBJECTS; s++) {
        cout << setw(13) << SUBJECT_NAMES[s];
    }
    cout << setw(10) << "Average" << setw(7) << "Grade" << "Remark" << endl;
    printLine('-');

    cout << fixed << setprecision(1);     // show exactly 1 decimal place
    for (int i = 0; i < g_studentCount; i++) {
        double avg = studentAverage(i);
        char grade = getGrade(avg);

        cout << left << setw(4) << (i + 1) << setw(20) << names[i];
        for (int s = 0; s < NUM_SUBJECTS; s++) {
            cout << setw(13) << scores[i][s];
        }
        cout << setw(10) << avg << setw(7) << grade << gradeRemark(grade) << endl;
    }
    printLine('-');
    cout << "Total students: " << g_studentCount << endl;
}

void showStatistics() {
    printHeader("CLASS STATISTICS");

    if (g_studentCount == 0) {
        cout << "No students yet." << endl;
        return;
    }

    cout << fixed << setprecision(2);

    // ---- Per-subject statistics (walk DOWN each column of the 2D array) ----
    double column[MAX_STUDENTS];          // temporary 1D array for one subject
    cout << left << setw(14) << "Subject" << setw(10) << "Average"
         << setw(10) << "Lowest" << setw(10) << "Highest" << endl;
    printLine('-', 44);

    for (int s = 0; s < NUM_SUBJECTS; s++) {
        for (int i = 0; i < g_studentCount; i++) {
            column[i] = scores[i][s];     // copy one column into a 1D array
        }
        double lowest, highest;           // filled in by getMinMax (references)
        getMinMax(column, g_studentCount, lowest, highest);

        cout << left << setw(14) << SUBJECT_NAMES[s]
             << setw(10) << calculateAverage(column, g_studentCount)
             << setw(10) << lowest << setw(10) << highest << endl;
    }

    // ---- Overall figures: best / worst student, pass count ----
    int bestIndex = 0;
    int worstIndex = 0;
    int passCount = 0;
    double classTotal = 0.0;

    for (int i = 0; i < g_studentCount; i++) {
        double avg = studentAverage(i);
        classTotal += avg;

        if (avg > studentAverage(bestIndex))  bestIndex = i;
        if (avg < studentAverage(worstIndex)) worstIndex = i;
        if (avg >= PASS_MARK) passCount++;
    }

    double classAverage = classTotal / g_studentCount;
    // Casting: without static_cast both operands are int -> integer division.
    double passRate = static_cast<double>(passCount) / g_studentCount * 100.0;

    cout << endl;
    cout << "Class average : " << classAverage << endl;
    cout << "Top student   : " << names[bestIndex] << " ("
         << studentAverage(bestIndex) << ")" << endl;
    cout << "Lowest student: " << names[worstIndex] << " ("
         << studentAverage(worstIndex) << ")" << endl;
    cout << "Pass rate     : " << passRate << "% ("
         << passCount << " of " << g_studentCount << ")" << endl;

    // ---- Grade distribution with switch + a text histogram ----
    int gradeCounts[5] = {0, 0, 0, 0, 0};       // A, B, C, D, F
    for (int i = 0; i < g_studentCount; i++) {
        switch (getGrade(studentAverage(i))) {
            case 'A': gradeCounts[0]++; break;
            case 'B': gradeCounts[1]++; break;
            case 'C': gradeCounts[2]++; break;
            case 'D': gradeCounts[3]++; break;
            default:  gradeCounts[4]++; break;
        }
    }

    const char gradeLetters[5] = {'A', 'B', 'C', 'D', 'F'};
    cout << "\nGrade distribution:" << endl;
    for (int g = 0; g < 5; g++) {
        cout << "  " << gradeLetters[g] << " | ";
        for (int star = 0; star < gradeCounts[g]; star++) {   // nested loop
            cout << '*';
        }
        cout << " (" << gradeCounts[g] << ")" << endl;
    }
}

// BUBBLE SORT on parallel arrays: when two students swap places, we must swap
// their name AND every one of their scores, or the data gets mismatched.
void sortByAverage() {
    printHeader("SORT BY AVERAGE");

    if (g_studentCount < 2) {
        cout << "Need at least 2 students to sort." << endl;
        return;
    }

    for (int pass = 0; pass < g_studentCount - 1; pass++) {
        bool swapped = false;
        for (int i = 0; i < g_studentCount - 1 - pass; i++) {
            if (studentAverage(i) < studentAverage(i + 1)) {
                swapStrings(names[i], names[i + 1]);
                for (int s = 0; s < NUM_SUBJECTS; s++) {
                    swapDoubles(scores[i][s], scores[i + 1][s]);
                }
                swapped = true;
            }
        }
        if (!swapped) {
            break;                        // already sorted: stop early
        }
    }
    cout << "Sorted. Choose option 2 to see the new order." << endl;
}

// Returns the index of the first student whose name CONTAINS the query,
// or -1 when nobody matches. (-1 is a common "not found" signal.)
int findStudent(const string& query) {
    string q = toLower(query);
    for (int i = 0; i < g_studentCount; i++) {
        if (toLower(names[i]).find(q) != string::npos) {
            return i;                     // found: leave the function at once
        }
    }
    return -1;
}

void searchStudent() {
    printHeader("SEARCH STUDENT");
    string query = readLine("Enter part of a name: ");

    if (query.empty()) {
        cout << "Nothing to search for." << endl;
        return;
    }

    int matches = 0;
    string q = toLower(query);

    cout << fixed << setprecision(1);
    for (int i = 0; i < g_studentCount; i++) {
        if (toLower(names[i]).find(q) == string::npos) {
            continue;                     // skip non-matching students
        }
        matches++;
        double avg = studentAverage(i);
        cout << "  #" << (i + 1) << "  " << names[i]
             << "  average " << avg << "  grade " << getGrade(avg) << endl;
    }

    if (matches == 0) {
        cout << "No student matches \"" << query << "\"." << endl;
    } else {
        cout << matches << " match(es) found." << endl;
    }
}

void updateScore() {
    printHeader("UPDATE A SCORE");

    if (g_studentCount == 0) {
        cout << "No students yet." << endl;
        return;
    }

    for (int i = 0; i < g_studentCount; i++) {
        cout << "  " << (i + 1) << ". " << names[i] << endl;
    }

    int studentNo = readInt("Student number: ", 1, g_studentCount);
    int index = studentNo - 1;            // arrays start at 0, humans at 1

    for (int s = 0; s < NUM_SUBJECTS; s++) {
        cout << "  " << (s + 1) << ". " << SUBJECT_NAMES[s]
             << " (currently " << scores[index][s] << ")" << endl;
    }

    int subjectNo = readInt("Subject number: ", 1, NUM_SUBJECTS);
    double newScore = readDouble("New score (0-100): ", 0.0, 100.0);

    scores[index][subjectNo - 1] = newScore;
    cout << "Updated " << names[index] << "'s "
         << SUBJECT_NAMES[subjectNo - 1] << " score." << endl;
}

// Removing from an array = shifting everything after it one slot to the left.
void removeStudent() {
    printHeader("REMOVE STUDENT");

    if (g_studentCount == 0) {
        cout << "No students yet." << endl;
        return;
    }

    for (int i = 0; i < g_studentCount; i++) {
        cout << "  " << (i + 1) << ". " << names[i] << endl;
    }

    int index = readInt("Student number to remove: ", 1, g_studentCount) - 1;
    string removedName = names[index];

    for (int i = index; i < g_studentCount - 1; i++) {
        names[i] = names[i + 1];
        for (int s = 0; s < NUM_SUBJECTS; s++) {
            scores[i][s] = scores[i + 1][s];
        }
    }
    g_studentCount--;                     // the last slot is now simply ignored

    cout << "Removed " << removedName << "." << endl;
}

// ===========================================================================
//                      RECURSION (a function calling itself)
// Every recursive function needs: (1) a BASE CASE that stops it, and
// (2) a RECURSIVE CASE that moves closer to the base case.
// ===========================================================================

// factorial(5) = 5 * 4 * 3 * 2 * 1.  long long holds bigger numbers than int.
long long factorial(int n) {
    if (n <= 1) {                         // base case
        return 1;
    }
    return n * factorial(n - 1);          // recursive case
}

// Fibonacci: 0, 1, 1, 2, 3, 5, 8, ...  (simple but slow for large n: it
// recomputes the same values many times - think about why.)
int fibonacci(int n) {
    if (n <= 0) return 0;                 // base cases
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// sumDigits(1234) = 4 + sumDigits(123) ...
// % gives the remainder (last digit), / 10 removes the last digit.
int sumDigits(int n) {
    if (n < 0) n = -n;                    // handle negatives
    if (n < 10) {
        return n;                         // single digit: base case
    }
    return (n % 10) + sumDigits(n / 10);
}

// Checks if a string reads the same both ways by comparing the outer
// characters and recursing inward.
bool isPalindrome(const string& s, int left, int right) {
    if (left >= right) {
        return true;                      // crossed in the middle: all matched
    }
    if (s[left] != s[right]) {
        return false;
    }
    return isPalindrome(s, left + 1, right - 1);
}

// ===========================================================================
//                       FUNCTIONS PLAYGROUND (menu 8)
// ===========================================================================
void functionPlayground() {
    printHeader("FUNCTIONS PLAYGROUND");

    // --- Overload resolution: the compiler picks by argument types ---
    cout << "maxOf(3, 9)          = " << maxOf(3, 9) << "   (int version)" << endl;
    cout << "maxOf(2.5, 1.5)      = " << maxOf(2.5, 1.5) << "   (double version)" << endl;
    cout << "maxOf(4.0, 8.5, 6.1) = " << maxOf(4.0, 8.5, 6.1) << "   (3-argument version)" << endl;

    // --- Inline function ---
    cout << "square(12)           = " << square(12) << endl;

    // --- Pass by value vs pass by reference ---
    string first = "left";
    string second = "right";
    cout << "\nBefore swap: " << first << ", " << second << endl;
    swapStrings(first, second);           // changes the ORIGINAL variables
    cout << "After  swap: " << first << ", " << second << endl;

    // --- Recursion ---
    int n = readInt("\nEnter a number from 0 to 20 for recursion demos: ", 0, 20);
    cout << n << "! = " << factorial(n) << endl;
    cout << "fibonacci(" << (n > 30 ? 30 : n) << ") = " << fibonacci(n) << endl;
    cout << "sumDigits(" << n * 12345 << ") = " << sumDigits(n * 12345) << endl;

    string word = readLine("Enter a word to test for palindrome: ");
    string lowered = toLower(word);
    if (lowered.empty()) {
        cout << "Empty word skipped." << endl;
    } else if (isPalindrome(lowered, 0, static_cast<int>(lowered.length()) - 1)) {
        cout << "\"" << word << "\" IS a palindrome." << endl;
    } else {
        cout << "\"" << word << "\" is NOT a palindrome." << endl;
    }

    // --- Static local variable: remembers its value between calls ---
    cout << "\nReport numbers keep counting up: "
         << nextReportNumber() << ", "
         << nextReportNumber() << ", "
         << nextReportNumber() << endl;
}

// ===========================================================================
//                    CONCEPT TOUR (menu 9): the basics
// Everything here is a standalone demo of the fundamentals.
// ===========================================================================
void conceptTour() {
    printHeader("CONCEPT TOUR");

    // ---- Variables and data types ----
    int    age       = 19;                // whole numbers
    double price     = 19.99;             // decimals (about 15 digits precision)
    float  ratio     = 3.14f;             // smaller decimals (about 7 digits)
    char   letter    = 'K';               // ONE character, single quotes
    bool   isStudent = true;              // true or false
    string course    = "Data Science";    // text, double quotes
    long long big    = 9000000000LL;      // too large for a normal int

    cout << "--- Data types and sizes (bytes) ---" << endl;
    cout << "int       : " << age   << "  size " << sizeof(int) << endl;
    cout << "double    : " << price << "  size " << sizeof(double) << endl;
    cout << "float     : " << ratio << "  size " << sizeof(float) << endl;
    cout << "char      : " << letter << "  size " << sizeof(char) << endl;
    cout << "bool      : " << boolalpha << isStudent << "  size " << sizeof(bool) << endl;
    cout << "long long : " << big   << "  size " << sizeof(long long) << endl;
    cout << "string    : " << course << "  length " << course.length() << endl;
    cout << "int range : " << numeric_limits<int>::min() << " to "
         << numeric_limits<int>::max() << endl;

    // ---- Arithmetic operators ----
    int a = 17, b = 5;
    cout << "\n--- Arithmetic (a=17, b=5) ---" << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a / b = " << a / b << "   (integer division drops the decimal)" << endl;
    cout << "a % b = " << a % b << "   (remainder)" << endl;
    cout << "17.0 / 5 = " << 17.0 / 5 << "   (one double makes it decimal division)" << endl;

    // ---- Increment, decrement, compound assignment ----
    int counter = 5;
    cout << "\n--- Increment / decrement ---" << endl;
    cout << "counter++ gives " << counter++ << " (uses value, THEN adds 1)" << endl;
    cout << "now counter is " << counter << endl;
    cout << "++counter gives " << ++counter << " (adds 1, THEN uses value)" << endl;
    counter += 10;                        // counter = counter + 10
    counter *= 2;                         // counter = counter * 2
    cout << "after += 10 and *= 2: " << counter << endl;

    // ---- Relational and logical operators ----
    cout << "\n--- Relational and logical ---" << endl;
    cout << "a > b             : " << (a > b) << endl;
    cout << "a == b            : " << (a == b) << endl;
    cout << "a != b            : " << (a != b) << endl;
    cout << "(a > 10) && (b > 10): " << ((a > 10) && (b > 10)) << "   (AND)" << endl;
    cout << "(a > 10) || (b > 10): " << ((a > 10) || (b > 10)) << "   (OR)" << endl;
    cout << "!(a > 10)         : " << (!(a > 10)) << "   (NOT)" << endl;

    // ---- Bitwise operators (work on the binary digits) ----
    int x = 12;                           // binary 1100
    int y = 10;                           // binary 1010
    cout << "\n--- Bitwise (12 = 1100, 10 = 1010) ---" << endl;
    cout << "12 & 10 = " << (x & y)  << "  (AND -> 1000)" << endl;
    cout << "12 | 10 = " << (x | y)  << "  (OR  -> 1110)" << endl;
    cout << "12 ^ 10 = " << (x ^ y)  << "  (XOR -> 0110)" << endl;
    cout << "12 << 1 = " << (x << 1) << "  (shift left = multiply by 2)" << endl;
    cout << "12 >> 1 = " << (x >> 1) << "  (shift right = divide by 2)" << endl;

    // ---- Type casting ----
    cout << "\n--- Type casting ---" << endl;
    int totalMarks = 7;
    int subjects   = 2;
    cout << "7 / 2 (int / int)                   = " << totalMarks / subjects << endl;
    cout << "static_cast<double>(7) / 2          = "
         << static_cast<double>(totalMarks) / subjects << endl;
    cout << "static_cast<int>(9.99)              = " << static_cast<int>(9.99)
         << "  (truncates, does NOT round)" << endl;
    cout << "static_cast<char>(72)               = " << static_cast<char>(72)
         << "  (ASCII code -> character)" << endl;
    cout << "static_cast<int>('A')               = " << static_cast<int>('A') << endl;

    // ---- Scope ----
    cout << "\n--- Scope ---" << endl;
    int scopeDemo = 1;                    // visible in the whole function
    {
        int scopeDemo2 = 2;               // visible only inside this block
        cout << "inside block: " << scopeDemo << " and " << scopeDemo2 << endl;
    }
    cout << "outside block: " << scopeDemo << " (scopeDemo2 no longer exists)" << endl;
    cout << "global counter g_studentCount = " << g_studentCount << endl;

    // ---- Loops ----
    cout << "\n--- Loops ---" << endl;
    cout << "for      : ";
    for (int i = 1; i <= 5; i++) cout << i << " ";
    cout << endl;

    cout << "while    : ";
    int w = 5;
    while (w > 0) {
        cout << w << " ";
        w--;
    }
    cout << endl;

    cout << "do-while : ";
    int d = 10;
    do {
        cout << d << " ";                 // runs once even though d > 3 is false
        d--;
    } while (d > 20);
    cout << endl;

    cout << "break at 4, skip 2 (continue): ";
    for (int i = 1; i <= 10; i++) {
        if (i == 2) continue;             // skip this iteration only
        if (i == 4) break;                // leave the whole loop
        cout << i << " ";
    }
    cout << endl;

    cout << "nested loops (multiplication table):" << endl;
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 5; col++) {
            cout << setw(4) << row * col;
        }
        cout << endl;
    }

    // ---- Arrays ----
    cout << "\n--- Arrays ---" << endl;
    int numbers[5] = {10, 20, 30, 40, 50};
    int arraySize = sizeof(numbers) / sizeof(numbers[0]);   // elements count
    cout << "size = " << arraySize << ", first = " << numbers[0]
         << ", last = " << numbers[arraySize - 1] << endl;

    int grid[2][3] = { {1, 2, 3}, {4, 5, 6} };
    cout << "2D array grid[1][2] = " << grid[1][2] << endl;

    // ---- Strings ----
    cout << "\n--- Strings ---" << endl;
    string first = "Meru";
    string last  = "University";
    string full  = first + " " + last;    // concatenation with +
    cout << "full       : " << full << endl;
    cout << "length     : " << full.length() << endl;
    cout << "full[0]    : " << full[0] << endl;
    cout << "substr(5,4): " << full.substr(5, 4) << endl;
    cout << "find(\"Uni\") : " << full.find("Uni") << endl;
    cout << "lowercase  : " << toLower(full) << endl;

    // ---- Ternary operator ----
    cout << "\n--- Ternary ---" << endl;
    int mark = 58;
    string verdict = (mark >= PASS_MARK) ? "PASS" : "FAIL";
    cout << "mark " << mark << " -> " << verdict << endl;
}