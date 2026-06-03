#include <vector>
#include <iostream>
#include <string>
using namespace std;

// Course class
class Course
{
private:
    string courseCode;
    string courseName;
    int credits;
    double gradePoints;

public:
    Course()
    {
        courseCode = " ";
        courseName = " ";
        credits = 0;
        gradePoints = 0.0;
    }

    Course(string code, string name, int cr, double gp)
    {
        courseCode = code;
        courseName = name;
        credits = cr;
        gradePoints = gp;
    }
    string getcoursename()
    {
        return courseName;
    }
    string getCourseCode()
    {
        return courseCode;
    }

    int getCredits()
    {
        return credits;
    }

    double getGradePoints()
    {
        return gradePoints;
    }

    void displayCourse()
    {
        cout << "Course Code  : " << courseCode << endl;
        cout << "Course Name  : " << courseName << endl;
        cout << "Credits      : " << credits << endl;
        cout << "Grade Points : " << gradePoints << endl;
        cout << endl;
    }
    ~Course()
    {
    }

    friend void updateCourseGp(Course& c, double newGp);
};

void updateCourseGp(Course& c, double newGp)
{
    {
        cout << "Grade points for " << c.courseCode << " changed from: " << c.gradePoints << " to: ";
        c.gradePoints = newGp;
        cout << c.gradePoints << endl;
        cout << endl;
    }
}

// Person class
class person {
protected:
    string name;
    string email;
public:
    person() {
        name = " ";
        email = " ";
    }
    person(string n, string e) {
        name = n;
        email = e;
    }
    ~person() {
    }
};

class student : public person {
private:
    string id;
    string major;
    Course enrolledcourses[100];
    int coursecount;
public:
    student() : person() {
        id = " ";
        major = " ";
        coursecount = 0;
    }
    student(string n, string i, string e, string m) : person(n, e) {
        id = i;
        major = m;
        coursecount = 0;
    }
    ~student() {
    }
    void addcourse(Course c) {
        if (coursecount < 100) {
            enrolledcourses[coursecount] = c;
            coursecount++;
        }
    }
    double calculategpa() {
        if (coursecount == 0) return 0.0;
        double totalpoints = 0;
        for (int i = 0; i < coursecount; i++) {
            totalpoints += enrolledcourses[i].getGradePoints();
        }
        return totalpoints / coursecount;
    }
    void printtranscript() {
        cout << "academic transcript " << endl;
        cout << "name     " << name << endl;
        cout << "id       " << id << endl;
        cout << "email    " << email << endl;
        cout << "major    " << major << endl;
        cout << endl;
        if (coursecount == 0) {
            cout << "no courses registered yet.\n";
        }
        else {
            cout << "registered courses\n";
            for (int i = 0; i < coursecount; i++) {
                cout << "  " << enrolledcourses[i].getCourseCode() << " " << enrolledcourses[i].getcoursename() << " " << enrolledcourses[i].getCredits() << " credits  gp " << enrolledcourses[i].getGradePoints() << endl;
            }
        }
        cout << endl;
        cout << "calculated gpa " << calculategpa() << endl;
    }
    bool operator==(string& searchid) {
        return this->id == searchid;
    }
    friend class ManagementSystem;
};




// ManagementSystem class
class ManagementSystem
{
private:
    vector<student> studentDatabase;

public:
    void operator+=(student& newStudent)
    {
        studentDatabase.push_back(newStudent);
    }

    void addStudent(student s)
    {
        this->operator+=(s);
    }

    void searchStudent(string searchID)
    {
        for (int i = 0; i < studentDatabase.size(); i++)
        {
            if (studentDatabase[i] == searchID)
            {
                cout << "\nStudent Found\n";
                studentDatabase[i].printtranscript();
                return;
            }
        }

        cout << "Student Not Found" << endl;
    }

    void calculateGPAOnly(string searchID)
    {
        for (int i = 0; i < studentDatabase.size(); i++)
        {
            if (studentDatabase[i] == searchID)
            {
                cout << "GPA = "
                    << studentDatabase[i].calculategpa()
                    << endl;
                return;
            }
        }
    }

    void modifyStudentRecord(string searchID, string newMajor)
    {
        for (int i = 0; i < studentDatabase.size(); i++)
        {
            if (studentDatabase[i] == searchID)
            {
                studentDatabase[i].major = newMajor;

                cout << "Major updated successfully." << endl;
                return;
            }
        }
    }

    void addCourseToStudent(string searchID, Course c)
    {
        for (int i = 0; i < studentDatabase.size(); i++)
        {
            if (studentDatabase[i] == searchID)
            {
                studentDatabase[i].enrolledcourses[
                    studentDatabase[i].coursecount] = c;

                studentDatabase[i].coursecount++;

                cout << "Course added successfully." << endl;
                return;
            }
        }
    }

    void findStudentsInCourse(string courseCode)
    {
        cout << "\nStudents enrolled in "
            << courseCode << ":\n";

        bool found = false;

        for (int i = 0; i < studentDatabase.size(); i++)
        {
            for (int j = 0; j < studentDatabase[i].coursecount; j++)
            {
                if (studentDatabase[i].enrolledcourses[j].getCourseCode() == courseCode)
                {
                    cout << studentDatabase[i].name << endl;
                    found = true;
                    break;
                }
            }
        }

        if (!found)
        {
            cout << "No students found." << endl;
        }
    }

};

int main() {
    string code, studentname, email, major, searchid, targetcourse, id, coursename;
    int credits, num_course, number;
    double gp;
    ManagementSystem s;

    cout << "how many students do you want to add to the system? ";
    cin >> number;

    for (int i = 0; i < number; i++)
    {
        cout << "register student " << (i + 1) << endl;
        cout << "enter student first name: ";
        cin.ignore();
        getline(cin, studentname);
        cout << "enter student id: ";
        cin >> id;
        cout << "enter student email: ";
        cin >> email;
        cout << "enter student major: ";
        cin >> major;

        student stud(studentname, id, email, major);

        cout << "how many courses did this student take? ";
        cin >> num_course;

        for (int j = 0; j < num_course; j++) 
        {
            cout << "set up course " << (j + 1) << endl;
            cout << "  enter course code: ";
            cin >> code;
            cout << "  enter course name: ";
            cin >> coursename;
            cout << "  enter credits: ";
            cin >> credits;
            cout << "  enter grade points: ";
            cin >> gp;

            Course tempcourse(code, coursename, credits, gp);
            stud.addcourse(tempcourse);
        }
        s += stud;
    }
    int choice;
    bool loop = true;

    while (loop)
    {
        cout << "\n--- system operations menu ---" << endl;
        cout << "1. search student in database" << endl;
        cout << "2. calculate student gpa" << endl;
        cout << "3. modify student record" << endl;
        cout << "4. find students enrolled in a course" << endl;
        cout << "5. exit operations" << endl;
        cout << "enter your choice (1-5): ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "\nenter student id to search in database: ";
            cin >> searchid;
            s.searchStudent(searchid);
        }
        else if (choice == 2)
        {
            cout << "\nenter student id to calculate gpa: ";
            cin >> searchid;
            s.calculateGPAOnly(searchid);
        }
        else if (choice == 3)
        {
            cout << "\nenter student id to modify record: ";
            cin >> searchid;

            cout << "what do you want to modify? (1. major, 2. add a course, 3. email, 4. id): ";
            int modify;
            cin >> modify;

            if (modify == 1)
            {
                cout << "enter new major name: ";
                cin >> major;
                s.modifyStudentRecord(searchid, major);
            }
            else if (modify == 2)
            {
                cout << "  enter course code: "; cin >> code;
                cout << "  enter course name: "; cin >> coursename;
                cout << "  enter credits: "; cin >> credits;
                cout << "  enter grade points: "; cin >> gp;

                Course crs(code, coursename, credits, gp);
                s.addCourseToStudent(searchid, crs);
            }
            else if (modify == 3 || modify == 4)
            {
                cout << "\nChanging an Email, or ID is prohibited, try something else." << endl;
            }
            else
            {
                cout << "Invalid choice, please choose a number between 1 and 4" << endl;
            }
        }
        else if (choice == 4)
        {
            cout << "\nenter course code to find enrolled students: ";
            cin >> targetcourse;
            s.findStudentsInCourse(targetcourse);
        }
        else if (choice == 5) 
        {
            cout << "\nexiting system operations." << endl;
            loop = false;
        }
        else
        {
            cout << "\ninvalid choice. please enter a number from 1 to 5." << endl;
        }
    }
    return 0;
}