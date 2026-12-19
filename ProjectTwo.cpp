//============================================================================
// Name        : ProjectTwo.cpp
// Description : ABCU course advising program
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Each course contains the information from one line of the input file.
struct Course {
    string number;
    string title;
    vector<string> prerequisites;
};

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string normalizeNumber(string number) {
    number = trim(number);
    for (char& character : number) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    return number;
}

// Preserve empty fields so missing required data can be detected.
vector<string> splitLine(const string& line) {
    vector<string> fields;
    size_t start = 0;
    size_t comma = line.find(',');
    while (comma != string::npos) {
        fields.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
        comma = line.find(',', start);
    }
    fields.push_back(trim(line.substr(start)));
    return fields;
}

class BinarySearchTree {
private:
    struct Node {
        Course course;
        unique_ptr<Node> left;
        unique_ptr<Node> right;

        explicit Node(const Course& value) : course(value) {}
    };

    unique_ptr<Node> root;

    // In-order traversal prints course numbers from lowest to highest.
    void printInOrder(const Node* node) const {
        if (node == nullptr) {
            return;
        }
        printInOrder(node->left.get());
        cout << node->course.number << ", " << node->course.title << '\n';
        printInOrder(node->right.get());
    }

public:
    // Descend the appropriate branch until an empty child link is reached.
    // Each node owns its children through smart pointers.
    void insert(const Course& course) {
        unique_ptr<Node>* position = &root;
        while (*position != nullptr) {
            if (course.number < (*position)->course.number) {
                position = &(*position)->left;
            } else if (course.number > (*position)->course.number) {
                position = &(*position)->right;
            } else {
                // Duplicates are rejected during file validation.
                return;
            }
        }
        position->reset(new Node(course));
    }

    const Course* search(const string& number) const {
        const Node* current = root.get();

        while (current != nullptr) {
            if (number == current->course.number) {
                return &current->course;
            }
            if (number < current->course.number) {
                current = current->left.get();
            } else {
                current = current->right.get();
            }
        }
        return nullptr;
    }

    void printAll() const {
        printInOrder(root.get());
    }
};

// Read and validate every line before replacing the current tree.
// A second pass allows prerequisites to refer to courses listed later.
bool loadCourses(const string& filename, BinarySearchTree& tree) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open file " << filename << ".\n";
        return false;
    }

    vector<vector<string>> rows;
    vector<string> courseNumbers;
    string line;
    size_t lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;

        // Some UTF-8 text files start with a byte order mark.
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }

        vector<string> fields = splitLine(line);
        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Error: invalid course format on line "
                 << lineNumber << ".\n";
            return false;
        }

        // The official CSV pads courses with unused prerequisite columns.
        // Remove only trailing empty optional fields; keep required fields.
        while (fields.size() > 2 && fields.back().empty()) {
            fields.pop_back();
        }

        fields[0] = normalizeNumber(fields[0]);

        if (find(courseNumbers.begin(), courseNumbers.end(), fields[0])
                != courseNumbers.end()) {
            cout << "Error: duplicate course " << fields[0] << ".\n";
            return false;
        }

        for (size_t i = 2; i < fields.size(); ++i) {
            fields[i] = normalizeNumber(fields[i]);
        }

        courseNumbers.push_back(fields[0]);
        rows.push_back(std::move(fields));
    }

    if (file.bad() || !file.eof()) {
        cout << "Error: could not finish reading the file.\n";
        return false;
    }
    file.close();

    if (rows.empty()) {
        cout << "Error: the file does not contain any courses.\n";
        return false;
    }

    // Ensure each prerequisite identifies another course in the file.
    for (const vector<string>& fields : rows) {
        for (size_t i = 2; i < fields.size(); ++i) {
            if (fields[i].empty() || fields[i] == fields[0]
                    || find(courseNumbers.begin(), courseNumbers.end(), fields[i])
                        == courseNumbers.end()) {
                cout << "Error: invalid prerequisite '" << fields[i]
                     << "' for course " << fields[0] << ".\n";
                return false;
            }
        }
    }

    BinarySearchTree newTree;
    for (const vector<string>& fields : rows) {
        Course course;
        course.number = fields[0];
        course.title = fields[1];

        for (size_t i = 2; i < fields.size(); ++i) {
            course.prerequisites.push_back(fields[i]);
        }
        newTree.insert(course);
    }

    // Moving the new tree releases the old nodes automatically.
    tree = std::move(newTree);
    cout << rows.size() << " courses loaded successfully.\n";
    return true;
}

void printCourse(const BinarySearchTree& tree, const string& number) {
    const Course* course = tree.search(normalizeNumber(number));
    if (course == nullptr) {
        cout << "Course not found.\n";
        return;
    }

    cout << course->number << ", " << course->title << '\n';
    cout << "Prerequisites:\n";

    if (course->prerequisites.empty()) {
        cout << "None\n";
        return;
    }

    // Retrieve prerequisite titles from the same data structure.
    for (const string& prerequisite : course->prerequisites) {
        const Course* required = tree.search(prerequisite);
        if (required != nullptr) {
            cout << required->number << ", " << required->title << '\n';
        }
    }
}

void printMenu() {
    cout << "\n1. Load course data\n"
         << "2. Print course list\n"
         << "3. Print course information\n"
         << "9. Exit\n"
         << "What would you like to do? ";
}

int main() {
    BinarySearchTree tree;
    bool dataLoaded = false;
    string choice;

    cout << "Welcome to the ABCU course planner.\n";

    while (true) {
        printMenu();
        if (!getline(cin, choice)) {
            break;
        }
        choice = trim(choice);

        if (choice == "1") {
            string filename;
            cout << "Enter the course file name: ";
            if (!getline(cin, filename)) {
                break;
            }

            filename = trim(filename);
            // Accept paths copied from Windows with quotation marks.
            if (filename.size() >= 2 && filename.front() == '"'
                    && filename.back() == '"') {
                filename = filename.substr(1, filename.size() - 2);
            }

            dataLoaded = loadCourses(filename, tree);
        } else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Please load a valid course file first.\n";
            } else {
                cout << "Here is the course list:\n";
                tree.printAll();
            }
        } else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Please load a valid course file first.\n";
            } else {
                string number;
                cout << "Enter the course number: ";
                if (!getline(cin, number)) {
                    break;
                }

                if (trim(number).empty()) {
                    cout << "Error: enter a course number.\n";
                } else {
                    printCourse(tree, number);
                }
            }
        } else if (choice == "9") {
            break;
        } else {
            cout << "Invalid option. Please enter 1, 2, 3, or 9.\n";
        }
    }

    cout << "Thank you for using the course planner.\n";
    return 0;
}
