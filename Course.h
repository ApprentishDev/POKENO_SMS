#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <sstream>

using namespace std;

//extern map<string, int> availableCourses;

class Course {

private:

	string courseName;
	int courseCredits;

public:

	Course(string courseName, int courseCredits) {
		this->courseName = courseName;
		this->courseCredits = courseCredits;
		
	}	

	string getName() const {
		return courseName;
	}

	int getCredits() const {
		return courseCredits;
	}

	static void saveAvailableCoursesToFile(const string& fileName, const map<string, int>& availablecoursesMap) 
	{
		ofstream outFile(fileName);
		if (!outFile) {
			cerr << "Error opening file: " << fileName << endl;
			return;
		}

		for (const auto& pair : availablecoursesMap) {
			outFile << pair.first << "," << pair.second << endl;
		}

		outFile.close();
	}
	
	
	



};