// StudentManagementSystemv02.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <map>
#include "User.h"
#include "Student.h"
#include "Teacher.h"
#include "Credentials.h"
#include "Admin.h"
#include <fstream>  //for file handling
#include <sstream>
#include "Course.h"
#include <vector>	



using namespace std;

int main()
{
	extern void InitializeStudentCredentials();
	extern void InitializeTeacherCredentials();
	extern void InitializeAdminCredentials();
	extern void loadTeachersFromFile();
	
	InitializeAdminCredentials();
	InitializeTeacherCredentials(); 
	InitializeStudentCredentials();
	
	map <string, int> availableCourses;

	Course course1("Algebra I", 2);
	Course course2("Calculus I", 3);
	Course course3("Physics I", 3);
	Course course4("Chemistry I", 3);
	
	availableCourses[course1.getName()] = course1.getCredits();
	availableCourses[course2.getName()] = course2.getCredits();
	availableCourses[course3.getName()] = course3.getCredits();
	availableCourses[course4.getName()] = course4.getCredits();
	



	int program = 1;
	int run = 1;
	int tMainOption, aMainOption;


	vector<Teacher> TeachersList;
	extern map<string, string> teacherCredentials;

	Teacher::loadTeachersFromFile("Teachers.txt", TeachersList, teacherCredentials);
	
	vector <Student> Students;
	
	Student::loadStudentsFromFile("students.txt", Students);

	/*Student Student1("Romulus", "Jerusalem", 956, 35, "123 Main Street, Stonefields", "rjerusalem@gmail.com", 221234567, "romulusJ", "password123");
	Student Student2("Danessa", "Del Rosario", 957, 28, "456 Elm Street, Stonefields", "ddelrosario@gmail.com", 221234568, "danessaD", "password456");*/
	//Student Student3("Steve", "Martinez", 112405, 35, "City Council, SonteMason", "scouncil@gmail.com", 15524804, "scouncil", "pword123");

	//Students.push_back(Student3);

	// Add students to the vector

	//Student vectpr loop
	/*for (int i = 0; i < Students.size(); i++) {
		Students[i].getInfo();
	}*/
	//-------Adding a new student to the vector

	//---Practice START
	while (program == 1) {

		cout << "\n---------------------------------|" << endl;
		cout << "\n-----------POKENO SOUTH----------|" << endl;
		cout << "\n----------PRIMARY SCHOOL---------|" << endl;
		cout << "\n--- Student Management System ---|" << endl;
		cout << "\n---------------------------------|" << endl;
		cout << "[1] View Students" << endl;
		cout << "[2] Student Sign up" << endl;
		cout << "[3] Teacher Sign in" << endl;
		cout << "[4] Admin Sign in" << endl;
		cout << "[5] View Teachers" << endl;
		cout << "[6] Exit" << endl;
		cin.clear();
		cin >> run;

		switch (run)
		{
		case 1: {
			cout << "[1] Selected" << endl;
			for (int i = 0; i < Students.size(); i++) {
				Students[i].getInfo();
			}
			break;
		}//case 1 end

		case 2: { //STUDENT SIGNUP
			string firstName, lastName, address, mail, username, password;
			int phoneNumber, age;
			cout << "[2] Selected\n";
			//Add student code
			cout << "Enter student name: ";
			cin >> firstName;

			cout << "Enter student last name: ";
			cin >> lastName;

			cout << "Enter age: ";
			cin >> age;

			cout << "Enter address: ";

			cin.ignore(); // To ignore the newline character left in the buffer
			getline(cin, address);

			cout << "Enter email: ";

			getline(cin, mail);

			cout << "Enter phone number: ";
			cin >> phoneNumber;

			cout << "Enter username: ";
			cin >> username;

			cout << "Enter password: ";
			cin >> password;


			Student newStudent(firstName, lastName, age, address, mail, phoneNumber, username, password);
			Students.push_back(newStudent);
			//-------End- Adding a new student to the vector
			//---practice END

			Student::saveStudentsToFile("students.txt", Students);
			system("cls");


			// Display information of all students in the vector
			for (int i = 0; i < Students.size(); i++) {
				Students[i].getInfo();
			}

		}//case 2 end
		case 3: 
		{ //TEACHER SIGN IN

			string username, password;
			cout << "\n---------------------------------|" << endl;
			cout << "\n----------TEACHER SIGN IN----------|" << endl;
			cout << "Enter given username and password: " << endl;
			cout << "Username: ";
			cin >> username;
			cout << "Password: ";
			cin >> password;
			bool teacherLoggedIn = false;
			Teacher* currentTeacher = nullptr;

			if (teacherCredentials.find(username) != teacherCredentials.end() && teacherCredentials[username] == password) {
				system("cls");
				cout << "Teacher signed in successfully!" << endl;
				teacherLoggedIn = true;

				// Find the matching Teacher object from the vector
				for (auto& teacher : TeachersList) {
					if (teacher.getUserName() == username) {
						currentTeacher = &teacher;
						break;
					}
				}
			}
			else {
				cout << "Invalid username or password." << endl;
				teacherLoggedIn = false;
			}

			while (teacherLoggedIn) {
				cout << "\n---------------------------------" << endl;
				cout << "\n--- Student Management System ---" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n--------     TEACHER      -------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n";
				cout << "Welcome, " << currentTeacher->getFirstName() << "!" << endl;
				cout << "\n";
				cout << "[1] View assigned courses" << endl;
				cout << "[2] View available courses" << endl;
				cout << "[3] Logout" << endl;


				cin >> tMainOption;
				//Catches alphabet input
				if (cin.fail()) {
					cin.clear(); // Reset the stream error flags so cin can work again
					cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Purge the invalid letters from memory
					system("cls");
					cout << " Error: Invalid choice. Please select using numbers only (0-6).\n";
					continue; // Redirects straight back to the start of the menu loop
				}

				switch (tMainOption)
				{
				case 1:
				{
					// Display assigned courses for the teacher
					cout << "Assigned courses: " << endl;
					// Assuming you have a Teacher object, you can call displayCourses() here
					// teacher.displayCourses();
					break;
				}

				case 2:
				{
					system("cls");
					cout << "\n--- Available Courses ---" << endl;
					for (const auto& pair : availableCourses) {
						cout << "Course: " << pair.first << ", Credits: " << pair.second << endl;
					}
					break;
				}

				case 3:
				{
					// Logout
					teacherLoggedIn = false;
					break;
				}



				}
				
			}//case 4 end

			break;

		}//case 3 end
		case 4: { //ADMIN SIGN IN

			string adminusername, adminpassword;
			cout << "[3] Admin Sign in Selected" << endl;
			cout << "Enter admin username: ";
			cin >> adminusername;
			cout << "Enter admin password: ";
			cin >> adminpassword;

			bool adminLoggedIn = false;

			if (adminCredentials.find(adminusername) != adminCredentials.end() && adminCredentials[adminusername] == adminpassword) {
				system("cls");
				cout << "Admin signed in successfully!" << endl;
				adminLoggedIn = true;
			}
			else {
				system("cls");
				cout << "Invalid username or password." << endl;
				adminLoggedIn = false;
			}

			
			while (adminLoggedIn) {
				cout << "\n---------------------------------" << endl;
				cout << "\n---------- POKENO SOUTH ---------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n--------      ADMIN       -------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n---------------------------------" << endl;
				cout << "\n---------------------------------" << endl;

				cout << "[1] Search student by name / id number" << endl;
				cout << "[2] View all students list" << endl;
				cout << "[3] Add Teacher Accoount" << endl;
				cout << "[6] Logout" << endl; // Optional: lets admin exit back out manually

				cin >> aMainOption;

				// Catches alphabet input
				if (cin.fail()) {
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					system("cls");
					cout << " Error: Invalid choice. Please select using numbers only.\n";
					continue;
				}

				switch (aMainOption) {
										case 1: {
											// Search student by name or ID number
											string searchQuery;
											cout << "Enter student name or ID number to search: ";
											cin >> searchQuery;
											bool found = false;
											for (const auto& student : Students) {
												if (student.getName() == searchQuery || to_string(student.getRollNumber()) == searchQuery) {
													student.getInfo();
													found = true;
													break;
												}
											}
											if (!found) {
												cout << "Student not found." << endl;
											}
											break;
										} // <-- Closed case 1 properly

										case 2: {
											// View all students list
											system("cls");
											cout << "Students List:\n";
											for (const auto& student : Students) {
												student.getInfo();
											}
											break;
										} // <-- Closed case 2 properly

										case 3: {
											// Add Teacher Account
											string firstName, lastName, address, email, username, password;
											int phoneNumber, age;
											cout << "Enter teacher's first name: ";
											cin >> firstName;
											cout << "Enter teacher's last name: ";
											cin >> lastName;
											cout << "Enter age: ";
											cin >> age;
											cout << "Enter address: ";
											cin.ignore(); // To ignore the newline character left in the buffer
											getline(cin, address);
											cout << "Enter email: ";
											getline(cin, email);
											cout << "Enter phone number: ";
											cin >> phoneNumber;
											cout << "Enter username: ";
											cin >> username;
											cout << "Enter password: ";
											cin >> password;
											Teacher newTeacher(firstName, lastName, age, address, email, phoneNumber, username, password);
											TeachersList.push_back(newTeacher);
											teacherCredentials[username] = password; // Store credentials for login
											system("cls");
											newTeacher.saveTeachersToFile("Teachers.txt", TeachersList); // Save to file
											cout << "Teacher account created successfully!" << endl;
											cout << "\n";
											break;
										} // <-- Closed case 3 properly

										case 6: {
											// Manual logout option
											adminLoggedIn = false;
											break;
										}
				} //END-switch (aMainOption)

			} // <-- Closed while (adminLoggedIn) properly

			break;
		}//case 4 end

		

		case 5: 
			{
				system("cls");
				cout << "[5] View Teachers Selected" << endl;
				for (int i = 0; i < TeachersList.size(); i++) {
					TeachersList[i].getShortInfo();
				}
				break;


		}//case 5 end
		}//switch end
		

	}//While program end
}
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file


//  /FEAT-  Student SIGNUP | Admin Signin | Teacher Signin  & Credentials File
//		    Available Courses | Add Teacher Account | View Students List | View Teachers
//			Save and Load Students to File | Save and Load Teachers to File
// 
//	/FEAT-	Course File handling 
