#pragma once
#include "User.h"
#include <iostream>
#include <vector>
#include <map>
#include "Grade.h"
#include <fstream>
#include <sstream>

using namespace std;


class Teacher : public User
{
private:

	vector<string> coursesAssigned;

public:

	Teacher(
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
	void assignCourse(const string& course) {
		coursesAssigned.push_back(course);
	}
	vector<string> getCoursesAssignedList() const {
		return coursesAssigned;
	}
	void displayCourses() const {
		cout << "Courses Assigned: ";
		for (const auto& course : coursesAssigned) {
			cout << course << " ";
		}
		cout << endl;
	}

	void getShortInfo() const {
		cout << "\n";
		cout << "Teacher Name: " << getFirstName() << " " << getLastName() << endl;
		cout << "Email: " << getEmail() << endl;
		cout << "------------------------------" << endl;
	}

	void welcomeTeacher() const {
		cout << "\n";
		cout << "Welcome, " << getFirstName() <<"!" << endl;
		
		cout << "------------------------------" << endl;
	}

	void saveTeachersToFile(const string& fileName, const vector<Teacher>& teacherVector) {
		ofstream outFile(fileName);
		if (!outFile) {
			cout << "Error opening file " << fileName << " for writing.\n";
			return;
		}
		for (const auto& teacher : teacherVector) {
			outFile << teacher.getFirstName() << "|"
				<< teacher.getLastName() << "|"
				<< teacher.getAge() << "|"
				<< teacher.getAddress() << "|"
				<< teacher.getEmail() << "|"
				<< teacher.getPhoneNumber() << "|"
				<< teacher.getUserName() << "|"
				<< teacher.getPassword() << "\n";
		}
		outFile.close();
	}

	static void loadTeachersFromFile(const string& fileName, vector<Teacher>& teacherVector, map<string, string>& teacherCredentialsMap) {
		ifstream inFile(fileName);
		if (!inFile) {
			cout << "Error opening file " << fileName << " for reading.\n";
			return;
		}
		string line;
		while (getline(inFile, line)) {
			istringstream sStream(line);
			string fName, lName, addr, mail, uName, pass, token;
			int age = 0, phoneNum = 0;
			try {
				getline(sStream, fName, '|');
				getline(sStream, lName, '|');
				if (!getline(sStream, token, '|') || token.empty()) continue;
				age = stoi(token);
				getline(sStream, addr, '|');
				getline(sStream, mail, '|');
				if (!getline(sStream, token, '|') || token.empty()) continue;
				phoneNum = stoi(token);
				getline(sStream, uName, '|');
				getline(sStream, pass, '|');
				Teacher loadedTeacher(fName, lName, age, addr, mail, phoneNum, uName, pass);
				teacherVector.push_back(loadedTeacher);
				teacherCredentialsMap[uName] = pass;
			}
			catch (const exception&) {
				continue; // Skip malformed lines
			}
		}
		inFile.close();
	}
	

};

