// John Irvin
// Project Two
// CS-300-11753-M01
// 12/15/2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;


 // Course structure
 // Stores information about a course.

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};


// Node structure for the Binary Search Tree.
// Each node holds a course and pointers
// to left and right child nodes.

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};


// Binary Search Tree class
// Used to store all courses.

class BinarySearchTree {
private:

    Node* root;

    
    // Recursive helper function used
    // to insert a new course.
    
    void insertNode(Node* currentNode, Course course) {

        // Check if course belongs on left side
        if (course.courseNumber < currentNode->course.courseNumber) {

            // Insert if left child is empty
            if (currentNode->left == nullptr) {
                currentNode->left = new Node(course);
            }
            else {
                // Continue searching left subtree
                insertNode(currentNode->left, course);
            }
        }

        // Otherwise place on right side
        else {

            // Insert if right child is empty
            if (currentNode->right == nullptr) {
                currentNode->right = new Node(course);
            }
            else {
                // Continue searching right subtree
                insertNode(currentNode->right, course);
            }
        }
    }

    
    // Recursive inorder traversal.
    // Prints courses in alphanumeric order.
    
    void inOrder(Node* node) {

        if (node != nullptr) {

            // Visit left subtree
            inOrder(node->left);

            // Print current node
            cout << node->course.courseNumber
                 << ", "
                 << node->course.courseTitle
                 << endl;

            // Visit right subtree
            inOrder(node->right);
        }
    }

public:

    
    // Constructor
    // Creates an empty BST.
    
    BinarySearchTree() {
        root = nullptr;
    }

    
    // Insert a course into the BST.
    
    void Insert(Course course) {

        // If tree is empty,
        // make this course the root
        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            insertNode(root, course);
        }
    }

    
    // Print all courses in order.
    
    void PrintCourseList() {
        inOrder(root);
    }

    
    // Search for a course by course number.
    
    Course Search(string courseNumber) {

        Node* currentNode = root;

        while (currentNode != nullptr) {

            // Course found
            if (currentNode->course.courseNumber == courseNumber) {
                return currentNode->course;
            }

            // Search left subtree
            if (courseNumber < currentNode->course.courseNumber) {
                currentNode = currentNode->left;
            }

            // Search right subtree
            else {
                currentNode = currentNode->right;
            }
        }

        // Course not found
        return Course();
    }
};



// Read the course file and load all courses
// into the Binary Search Tree.

void LoadCourses(string fileName, BinarySearchTree* bst) {

    cout << "Loading file " << fileName << endl;

    // Open the CSV file
    ifstream file(fileName);

    // Verify file opened successfully
    if (!file.is_open()) {
        cout << "Error: Could not open file." << endl;
        return;
    }

    // Store all course numbers so prerequisites
    // can be validated later
    vector<string> courseNumbers;

    string line;

    
    // FIRST PASS
    // Collect course numbers
    
    while (getline(file, line)) {

        stringstream ss(line);

        string token;
        vector<string> tokens;

        // Split line at commas
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // Every valid line must contain
        // a course number and title
        if (tokens.size() < 2) {
            continue;
        }

        courseNumbers.push_back(tokens[0]);
    }

    // Close and reopen file
    file.close();
    file.open(fileName);

    
    // SECOND PASS
    // Create courses and insert them
    
    while (getline(file, line)) {

        stringstream ss(line);

        string token;
        vector<string> tokens;

        // Split line into tokens
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // Skip bad lines
        if (tokens.size() < 2) {
            continue;
        }

        // Create new course object
        Course course;

        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        // Process prerequisites
        for (unsigned int i = 2; i < tokens.size(); i++) {

            // Ignore empty prerequisite fields
            if (tokens[i].empty()) {
                continue;
            }

            bool found = false;

            // Check if prerequisite exists
            for (unsigned int j = 0; j < courseNumbers.size(); j++) {

                if (tokens[i] == courseNumbers[j]) {
                    found = true;
                    break;
                }
            }

            // Display error if prerequisite not found
            if (!found) {

                cout << "Error: prerequisite "
                     << tokens[i]
                     << " does not exist."
                     << endl;

                file.close();
                return;
            }

            // Add prerequisite to course
            course.prerequisites.push_back(tokens[i]);
        }

        // Insert course into BST
        bst->Insert(course);
    }

    file.close();

    cout << "Courses loaded successfully."
         << endl;
}


// Search for and display information
// about a particular course.

void PrintCourseInformation(string courseNumber,
                            BinarySearchTree* bst) {

    // Convert user input to uppercase
    for (unsigned int i = 0; i < courseNumber.length(); i++) {
        courseNumber[i] = toupper(courseNumber[i]);
    }

    Course course = bst->Search(courseNumber);

    // Check if course was found
    if (course.courseNumber.empty()) {
        cout << "Course not found." << endl;
        return;
    }

    cout << endl;
    cout << course.courseNumber
         << ", "
         << course.courseTitle
         << endl;

    // Display prerequisites
    if (course.prerequisites.size() == 0) {

        cout << "Prerequisites: None" << endl;
    }
    else {

        cout << "Prerequisites:" << endl;

        for (unsigned int i = 0;
             i < course.prerequisites.size();
             i++) {

            Course prereq =
                bst->Search(course.prerequisites[i]);

            cout << prereq.courseNumber
                 << ", "
                 << prereq.courseTitle
                 << endl;
        }
    }
}


// Display program menu.

void DisplayMenu() {

    cout << endl;
    cout << "1. Load Data Structure" << endl;
    cout << "2. Print Course List" << endl;
    cout << "3. Print Course" << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}


// Main program.

int main() {

    BinarySearchTree* bst;
    bst = new BinarySearchTree();

    string fileName;
    string courseNumber;

    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        DisplayMenu();

        cin >> choice;

        switch (choice) {

        case 1:

            cout << "Enter file name: ";
            cin >> fileName;

            LoadCourses(fileName, bst);

            break;

        case 2:

            cout << endl;
            cout << "Here is a sample schedule:"
                 << endl << endl;

            bst->PrintCourseList();

            break;

        case 3:

            cout << "What course do you want to know about? ";
            cin >> courseNumber;

            PrintCourseInformation(courseNumber, bst);

            break;

        case 9:

            cout << "Thank you for using the course planner!"
                 << endl;

            break;

        default:

            cout << choice
                 << " is not a valid option."
                 << endl;

            break;
        }
    }

    return 0;
}