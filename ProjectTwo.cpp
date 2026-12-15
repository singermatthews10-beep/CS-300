// ProjectTwo.cpp
// Author: Christopher Walker
// Course: CS 300 - Data Structures and Algorithms
// Description: ABCU Advising Assistance Program using a Binary Search Tree.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Stores course information.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Represents a node in the binary search tree.
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Binary Search Tree used to store and retrieve courses.
class BinarySearchTree {
private:
    Node* root;

    // Inserts a course according to its course number.
    Node* insertNode(Node* node, const Course& course) {
        if (node == nullptr) {
            return new Node(course);
        }

        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertNode(node->left, course);
        }
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = insertNode(node->right, course);
        }

        return node;
    }

    // Prints courses in ascending alphanumeric order.
    void inOrder(Node* node) const {
        if (node == nullptr) {
            return;
        }

        inOrder(node->left);

        cout << node->course.courseNumber << ", "
             << node->course.courseTitle << endl;

        inOrder(node->right);
    }

    // Releases dynamically allocated memory.
    void deleteTree(Node* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    ~BinarySearchTree() {
        clear();
    }

    // Prevents accidental copying of tree pointers.
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(const Course& course) {
        root = insertNode(root, course);
    }

    void printCourseList() const {
        inOrder(root);
    }

    void clear() {
        deleteTree(root);
        root = nullptr;
    }

    // Searches for an individual course.
    const Course* search(const string& courseNumber) const {
        Node* current = root;

        while (current != nullptr) {
            if (courseNumber == current->course.courseNumber) {
                return &current->course;
            }

            if (courseNumber < current->course.courseNumber) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        return nullptr;
    }
};

// Removes unnecessary whitespace from a string.
string trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Converts course numbers to uppercase.
string toUpperCase(string value) {
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char character) {
                  return static_cast<char>(toupper(character));
              });

    return value;
}

// Reads and validates course data from the CSV file.
bool loadCourses(const string& fileName, BinarySearchTree& tree) {
    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        cout << "Error: Unable to open the specified file." << endl;
        return false;
    }

    vector<Course> courses;
    string line;
    int lineNumber = 0;

    // Read each line and separate its comma-delimited fields.
    while (getline(inputFile, line)) {
        lineNumber++;

        if (trim(line).empty()) {
            continue;
        }

        stringstream lineStream(line);
        string field;
        vector<string> fields;

        while (getline(lineStream, field, ',')) {
            fields.push_back(trim(field));
        }

        // Every course must have a course number and title.
        if (fields.size() < 2 || fields[0].empty()
            || fields[1].empty()) {
            cout << "Error: Invalid course data on line "
                 << lineNumber << "." << endl;
            return false;
        }

        Course course;
        course.courseNumber = toUpperCase(fields[0]);
        course.courseTitle = fields[1];

        // Check for duplicate course numbers.
        for (const Course& existingCourse : courses) {
            if (existingCourse.courseNumber == course.courseNumber) {
                cout << "Error: Duplicate course number: "
                     << course.courseNumber << endl;
                return false;
            }
        }

        // Store any prerequisite course numbers.
        for (size_t i = 2; i < fields.size(); i++) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(
                    toUpperCase(fields[i]));
            }
        }

        courses.push_back(course);
    }

    inputFile.close();

    if (courses.empty()) {
        cout << "Error: The file contains no courses." << endl;
        return false;
    }

    // Verify that every prerequisite exists in the course file.
    for (const Course& course : courses) {
        for (const string& prerequisite : course.prerequisites) {
            bool found = false;

            for (const Course& candidate : courses) {
                if (candidate.courseNumber == prerequisite) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Error: Prerequisite " << prerequisite
                     << " was not found." << endl;
                return false;
            }
        }
    }

    // Replace the existing tree only after successful validation.
    tree.clear();

    for (const Course& course : courses) {
        tree.insert(course);
    }

    cout << "Course data loaded successfully." << endl;
    cout << courses.size() << " courses loaded." << endl;

    return true;
}

// Displays a course and its prerequisite numbers and titles.
void printCourseInformation(const BinarySearchTree& tree,
                            string courseNumber) {
    courseNumber = toUpperCase(trim(courseNumber));

    const Course* course = tree.search(courseNumber);

    if (course == nullptr) {
        cout << "Error: Course " << courseNumber
             << " was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", "
         << course->courseTitle << endl;

    cout << "Prerequisites:" << endl;

    if (course->prerequisites.empty()) {
        cout << "None" << endl;
    }
    else {
        for (const string& prerequisite : course->prerequisites) {
            const Course* prerequisiteCourse =
                tree.search(prerequisite);

            if (prerequisiteCourse != nullptr) {
                cout << prerequisiteCourse->courseNumber << ", "
                     << prerequisiteCourse->courseTitle << endl;
            }
        }
    }
}

// Displays the available menu options.
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

// Main program.
int main() {
    BinarySearchTree courseTree;
    bool dataLoaded = false;
    string choice;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        displayMenu();

        if (!getline(cin, choice)) {
            break;
        }

        choice = trim(choice);

        if (choice == "1") {
            string fileName;

            cout << "Enter the course data file name: ";
            if (!getline(cin, fileName)) {
                break;
            }

            fileName = trim(fileName);

            if (loadCourses(fileName, courseTree)) {
                dataLoaded = true;
            }
        }
        else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Error: Please load the course data first."
                     << endl;
            }
            else {
                cout << endl;
                cout << "Here is a sample schedule:" << endl;
                cout << endl;

                courseTree.printCourseList();
            }
        }
        else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Error: Please load the course data first."
                     << endl;
            }
            else {
                string courseNumber;

                cout << "What course do you want to know about? ";
                if (!getline(cin, courseNumber)) {
                    break;
                }

                printCourseInformation(courseTree, courseNumber);
            }
        }
        else if (choice == "9") {
            break;
        }
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    cout << "Thank you for using the course planner!" << endl;

    return 0;
}

