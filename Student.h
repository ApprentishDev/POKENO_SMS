#pragma once
#include "User.h"
#include <iostream>
#include <vector>
#include <map>
#include "Grade.h"
#include <fstream>
#include <sstream>


using namespace std;


class Student : public User
{
private:

    double grade01{0.0};
    double grade02{0.0};

    int rollNumber;
	
    vector<string> coursesEnrolled;

public:

    Student(
        std::string firstName,
        std::string lastName,        
        int age,
        std::string address,
        std::string email,
        int phoneNumber,
        std::string username,
        std::string password
        )
        : User(firstName, lastName, age, address, email, phoneNumber, username, password)
    {

    }

    void enrollCourse(const string& course) {
        coursesEnrolled.push_back(course);
    }

    vector<string> getCoursesEnrolledList() const {
        return coursesEnrolled;
    }

    void displayCourses() const {
        cout << "Courses Enrolled: ";
        for (const auto& course : coursesEnrolled) {
            cout << course << " ";
        }
        cout << endl;
    }

    string getName() const {
        return getFirstName() + " " + getLastName();
    }

    string getfirstName() const {
        return getFirstName();
	}
    string getlastName() const {
        return getLastName();
	}
    
    int getRollNumber() const {
        return rollNumber;
	}

    void getInfo() const {
        cout << "" << endl;
        cout << "Student Name: " << getFirstName() << " " << getLastName() << endl;
        cout << "Last Name: " << getLastName() << endl;
        cout << "Roll Number: " << getRollNumber() << endl;
        displayCourses();
        cout << "-----------------------------" << endl;
    }

    string getCourse1() const {
        return (coursesEnrolled.size() > 0) ? coursesEnrolled[0] : "";
    }

    string getCourse2() const {
        return (coursesEnrolled.size() > 1) ? coursesEnrolled[1] : "";
    }

    string getCourse3() const {
        return (coursesEnrolled.size() > 2) ? coursesEnrolled[2] : "";
    }

    void setGrade01(double newGrade) {
        grade01 = newGrade;
    }

    void getGrade01() const {
        cout << grade01 << endl;
    }

    void setGrade02(double newGrade) {
        grade02 = newGrade;
    }

    void getGrade02() const {
        cout << grade02 << endl;
	}

    

    //--- FILE HANDLING FUNCTIONS ---

    static void saveStudentsToFile(const string& fileName, const vector<Student>& studentVector) {
        ofstream outFile(fileName);
        if (!outFile) {
            cout << "Error opening file " << fileName << " for writing.\n";
            return;
        }

        for (const auto& student : studentVector) {
            // Replace spaces inside strings with a safe delimiter (e.g., pipe '|' character)
            outFile << student.getfirstName() << "|"
                << student.getlastName() << "|"
                << student.getRollNumber() << "|"
                << student.getAge() << "|"
                << student.getAddress() << "|"
                << student.getEmail() << "|"
                << student.getPhoneNumber() << "|"
                << student.getUserName() << "|"
                << student.getPassword() << "|";

            // Save up to 3 course string placeholders 
            outFile << student.getCourse1() << "|"
                << student.getCourse2() << "|"
                << student.getCourse3() << "|";

            // Dynamically track and save extra courses enrolled via user interface
            vector<string> extraCourses = student.getCoursesEnrolledList();
            outFile << extraCourses.size();
            for (const auto& extraCourse : extraCourses) {
                outFile << "|" << extraCourse;
            }
            outFile << "\n";
        }
        outFile.close();
    }

    static void loadStudentsFromFile(const string& fileName, vector<Student>& studentVector, map<string, string>& userDatas) {
        ifstream inFile(fileName);
        if (!inFile) {
            // File might not exist on the first run, which is completely fine
            return;
        }

        string fileLine;
        while (getline(inFile, fileLine)) {
            if (fileLine.empty()) continue;

            stringstream sStream(fileLine);
            string fName, lName, rollNumber, addr, mail, uName, pass, c1, c2, c3, token;
            int rollNum = 0, age = 0, phoneNum = 0,extraCount = 0;

            try {
                getline(sStream, fName, '|');
                getline(sStream, lName, '|');

                if (!getline(sStream, token, '|') || token.empty()) continue;
                rollNum = stoi(token);

                if (!getline(sStream, token, '|') || token.empty()) continue;
                age = stoi(token);

                getline(sStream, addr, '|');
                getline(sStream, mail, '|');

                if (!getline(sStream, token, '|') || token.empty()) continue;
                phoneNum = stoi(token);

                
                getline(sStream, uName, '|');
                getline(sStream, pass, '|');

                getline(sStream, c1, '|');
                getline(sStream, c2, '|');
                getline(sStream, c3, '|');
              

                if (!getline(sStream, token, '|') || token.empty()) continue;
                extraCount = stoi(token);

                Student loadedStudent(fName, lName, age, addr, mail, phoneNum, uName, pass);

                // Re-enroll default courses if present
                if (!c1.empty()) loadedStudent.enrollCourse(c1);
                if (!c2.empty()) loadedStudent.enrollCourse(c2);
                if (!c3.empty()) loadedStudent.enrollCourse(c3);

                // Read extra courses if any
                for (int i = 0; i < extraCount; i++) {
                    string extraCourseName;
                    if (getline(sStream, extraCourseName, '|')) {
                        if (!extraCourseName.empty() && extraCourseName != c1 && extraCourseName != c2 && extraCourseName != c3) {
                            loadedStudent.enrollCourse(extraCourseName);
                        }
                    }
                }

                studentVector.push_back(loadedStudent);
                userDatas[uName] = pass;
            }
            catch (const exception&) {
                // Skips malformed file lines cleanly without breaking execution flow
                continue;
            }
        }
        inFile.close();
    }
};
