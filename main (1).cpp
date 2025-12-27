#include <iostream>
#include <vector>
#include <string>
#include <cstring>

using namespace std;

// Forward declaration needed for Association/Aggregation pointers
class Room;
class Building;
class Professor;
class Student;

// ======================= CLASS: ROOM =======================
class Room {
    // Friend class to allow Building to access private members for initialization
    friend class Building; 
    
private:
    string roomNo; // Changed to string for safety, can be char* if preferred
    int capacity;
    bool hasMultimedia;

public:
    Room(string rNo, int cap, bool media) {
        roomNo = rNo;
        capacity = cap;
        hasMultimedia = media;
    }

    string getRoomNo() { return roomNo; }
    
    void display() {
        cout << "Room: " << roomNo << " | Cap: " << capacity 
             << " | Multimedia: " << (hasMultimedia ? "Yes" : "No") << endl;
    }
};

// ======================= CLASS: BUILDING =======================
// Relationship: COMPOSITION (Building HAS-A Room)
//  "Every Building has multiple Rooms, and these rooms are considered part of the building."
class Building {
private:
    string name;
    string location;
    vector<Room> rooms; // The Building owns these Room objects directly

public:
    Building(string n, string loc) {
        name = n;
        location = loc;

        // Simulating your file read logic to populate the composition
        // In a real scenario, you would read from rooms.txt here
        // For demonstration, we manually push rooms as if read from file
        rooms.push_back(Room("101", 30, true));
        rooms.push_back(Room("102", 40, false));
        rooms.push_back(Room("Lab-A", 25, true));
    }

    string getName() { return name; }

    // Helper to get a pointer to a room for scheduling (Association)
    Room* getRoom(int index) {
        if(index >= 0 && index < rooms.size()) {
            return &rooms[index];
        }
        return nullptr;
    }

    void display() {
        cout << "\n--- Building: " << name << " (" << location << ") ---" << endl;
        for (size_t i = 0; i < rooms.size(); i++) {
            rooms[i].display();
        }
    }
};

// ======================= CLASS: PROFESSOR =======================
// Relationship: AGGREGATION (Professor works in Building)
//  "Professors may be allocated an office... but they are not permanently bound"
class Professor {
private:
    string name;
    string empID;
    string department;
    Building* office; // Pointer: Professor exists independently of the building

public:
    Professor(string n, string id, string dept) {
        name = n;
        empID = id;
        department = dept;
        office = nullptr; // Initially no office assigned
    }

    // Assigning the office (Aggregation)
    void assignOffice(Building* b) {
        office = b;
    }

    string getName() { return name; }

    void display() {
        cout << "Prof. " << name << " (" << department << ")";
        if (office) {
            cout << " works in " << office->getName();
        } else {
            cout << " has no office assigned.";
        }
        cout << endl;
    }
};

// ======================= CLASS: STUDENT =======================
// Relationship: ASSOCIATION (Student attends Room)
//attending a room is simply a temporary interaction
class Student {
private:
    string name;
    string rollNo;
    string program;

public:
    Student(string n, string r, string p) {
        name = n;
        rollNo = r;
        program = p;
    }

    string getName() { return name; }

    // Task requirement: Display message without implying ownership [cite: 29]
    void attendClass(Room* r) {
        if (r) {
            cout << "Student " << name << " is physically attending class in Room " 
                 << r->getRoomNo() << endl;
        }
    }
};

// ======================= CLASS: COURSE =======================
// Relationship: AGGREGATION (Course has Professor)
// Relationship: ASSOCIATION (Course has Students)
// Course class stores... pointer to the professor... list of enrolled students"
class Course {
private:
    string courseCode;
    string title;
    Professor* instructor; // Aggregation
    vector<Student*> enrolledStudents; // Association (List of pointers)

public:
    Course(string code, string t) {
        courseCode = code;
        title = t;
        instructor = nullptr;
    }

    void setProfessor(Professor* p) {
        instructor = p;
    }

    void enrollStudent(Student* s) {
        enrolledStudents.push_back(s);
    }

    void display() {
        cout << "\n--- Course: " << title << " (" << courseCode << ") ---" << endl;
        if (instructor) {
            cout << "Instructor: " << instructor->getName() << endl;
        }
        cout << "Enrolled Students: " << endl;
        for (size_t i = 0; i < enrolledStudents.size(); i++) {
            cout << " - " << enrolledStudents[i]->getName() << endl;
        }
    }
};

// ======================= MAIN: TEST PROGRAM =======================
//demonstrate how objects interact
int main() {
    // 1. Create Buildings (Composition: Rooms are created inside)
    Building csBlock("CS Block", "UCP Campus");
    csBlock.display();

    // 2. Create Professors
    Professor p1("Usman Younas", "CS-101", "Computer Science");
    
    // 3. Assign Office (Aggregation)
    p1.assignOffice(&csBlock); // Assigning CS Block Professor
    p1.display();

    // 4. Create Students
    Student s1("Ali", "Fa25-BCS-001", "BSCS");
    Student s2("Abdullah", "Fa25-BCS-002", "BSCS");

    // 5. Create Course
    Course c1("CS201", "OOP");

    // 6. Assign Professor and Enroll Students (Aggregation/Association)
    c1.setProfessor(&p1);
    c1.enrollStudent(&s1);
    c1.enrollStudent(&s2);
    c1.display();

    // 7. Student attending a room (Temporary Interaction / Association)
    // Fetch a pointer to a room from the building
    Room* lectureRoom = csBlock.getRoom(0); // Get Room 101
    cout << "\n--- Class Attendance ---" << endl;
    s1.attendClass(lectureRoom); // Ahmed goes to Room 101

    return 0;
}