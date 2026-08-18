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
#include "InputValidator.h"
#include <vector>	




using namespace std;

int main()
{
	extern void InitializeStudentCredentials();
	//extern void InitializeTeacherCredentials();
	extern void InitializeAdminCredentials();

	extern void loadTeachersFromFile();


	extern void getStudentsEnrolled();

	InitializeAdminCredentials();
	//InitializeTeacherCredentials();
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

	//TEMP

	int program = 1;
	int run = 1;
	int tMainOption, aMainOption, studentOption;


	vector<Teacher> TeachersList;
	extern map<string, string> teacherCredentials;
	Teacher::loadTeachersFromFile("Teachers.txt", TeachersList, teacherCredentials);

	cout << "\n--- DEBUG TEACHER CREDENTIALS ---\n";

	for (const auto& credential : teacherCredentials)
	{
		cout << "Username: [" << credential.first << "] "
			<< "Password: [" << credential.second << "]" << endl;
	}

	cout << "Total teachers loaded: " << TeachersList.size() << endl;

	system("pause");

	//For account Recovery | Admin use only
	map <string, string> userDatas;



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
	while (program == 1) 
	{
			system("cls");
			cout << "\n---------------------------------|" << endl;
			cout << "\n-----------POKENO SOUTH----------|" << endl;
			cout << "\n----------PRIMARY SCHOOL---------|" << endl;
			cout << "\n--- Student Management System ---|" << endl;
			cout << "\n---------------------------------|" << endl;
			cout << "[1] Student Sign in" << endl;
			cout << "[2] Student Sign up" << endl;
			cout << "[3] Teacher Sign in" << endl;
			cout << "[4] Admin Sign in" << endl;
			cout << "[5] View all students" << endl;
			cout << "[6] Exit" << endl;
			cout << "[7] Test" << endl;
			cin.clear();
			cin >> run;

			switch (run)
				{
				case 1: //STUDENT SIGN IN
				{ 
					int signInOption = 0;
					system("cls");
					cout << "------STUDENT SIGN IN------|" << endl;
					cout << "[1] Login | [2] Back to main menu" << endl;
					cin >> signInOption;
					if (cin.fail() || signInOption != 1) {
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						break;
					}
					string username, password;
					cout << "\n---------------------------------|" << endl;
					cout << "\n--------STUDENT SIGN IN----------|" << endl;
					cout << "Username: ";
					cin >> username;
					cout << "Password: ";
					cin >> password;
					cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear trailing newline from 'cin >> username'

					Student* currentStudent = nullptr;
					for (auto& student : Students) 
					{
						if (student.authenticate(username, password)) {
							currentStudent = &student;
							
							break;
						}
					}

					if (currentStudent != nullptr) 
					{
						cout << "Signin successful!\n" << endl;
						system("cls");

						bool studentLoggedIn = true;

						//STUDENT MAIN MENU
						while (studentLoggedIn) 
						{
							cout << "\n---------------------------------" << endl;
							cout << "\n--- Student Management System ---" << endl;
							cout << "\n---------------------------------" << endl;
							cout << "Welcome, " << currentStudent->getName() << "!" << endl;
							cout << "ID No.: " << currentStudent->getRollNumber() << endl;;
							
							currentStudent->displayCourses();
							cout << "---------------------------------|" << endl;

							cout << "\n[1] Sign-up to additional course" << endl;
							cout << "[2] Logout" << endl;
							cin >> studentOption;
							

							//Catch character input
							if (cin.fail()) {
								cin.clear(); // Clear the error flag
								cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard the bad input
								cout << "Invalid input! Please enter a number.\n";
								continue; // Skip the rest of the loop and ask again
							}

							if (studentOption == 1)
							{
								system("cls");
								cout << "--- Available Courses ---" << endl;
								if (availableCourses.empty()) {
									cout << "No courses available at the moment.\n";
								}
								else {
									int index = 1;
									// Mapping temporary numbers to course keys for selection
									vector<string> courseKeys;
									for (auto& pair : availableCourses) {
										cout << "[" << index << "] " << pair.first << " (Credits: " << pair.second << ")" << endl;
										courseKeys.push_back(pair.first);
										index++;
									}
									cout << "[0] Back" << endl;

									int courseChoice = getValidatedInt("Select a course to sign up: ");
									if (courseChoice > 0 && courseChoice <= courseKeys.size()) {
										string selectedCourse = courseKeys[courseChoice - 1];

										// Assuming your Student class has a method to add a course
										currentStudent->enrollCourse(selectedCourse);
										// e.g., currentStudent->addCourse(selectedCourse);
										Student::saveStudentsToFile("students.txt", Students);
										cout << "Successfully signed up for " << selectedCourse << "!\n";
										
									}
									else if (courseChoice != 0) {
										cout << "Invalid course selection.\n";
										
									}
								}
								system("pause");
								system("cls");
							}
							else if (studentOption == 2)
							{
								cout << "Logging out...\n";
								studentLoggedIn = false;
							}
							else
							{
								cout << "Invalid option. Please try again.\n";
								system("pause");
								system("cls");
							}

								
						}
					}
					break;
				}//case 1 end

				case 2: //STUDENT SIGNUP
				{ 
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


					Student newStudent(firstName, lastName,0, age, address, mail, phoneNumber, username, password);
					Students.push_back(newStudent);
					//-------End- Adding a new student to the vector
					//---practice END

					Student::saveStudentsToFile("students.txt", Students);
					system("cls");

					cout << "Student account created successfully!" << endl;
					cout << "Press any key to go back..." << endl;
					_getch();
					break;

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
						system("pause");
						break;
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
						//COURSES
						cout << "[1] View assigned courses" << endl;
						cout << "[2] View available courses" << endl;
						//GRADES
						cout << "[3] Add Grade [WIP]" << endl;
						cout << "[4] Edit Grades [WIP]" << endl;
						cout << "[5] Submit Grades [WIP]" << endl;
						
						cout << "[6] Logout" << endl;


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

						case 3: {} //empty

						case 4: {} //empty
						case 5: {} //empty

						case 6:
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
					cout << "[4] Admin Sign in Selected" << endl;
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
						system("cls");
						cout << "\n---------------------------------" << endl;
						cout << "\n---------- POKENO SOUTH ---------" << endl;
						cout << "\n---------------------------------" << endl;
						cout << "\n--------      ADMIN       -------" << endl;
						cout << "\n---------------------------------" << endl;
						cout << "\n---------------------------------" << endl;
						cout << "\n---------------------------------" << endl;

						cout << "[1] STUDENT || Search / Process / Remove" << endl;
						cout << "[2] TEACHER || Add | View | Assign | Edit | Delete " << endl;
						cout << "[3] COURSE  || Add Course / Edit Course / Delete Course" << endl;
						cout << "[4] ACCOUNT || Account Recovery" << endl;
						cout << "\n";
						cout << "[0] Logout" << endl;

						cin >> aMainOption;

						// Catches alphabet input
						if (cin.fail()) {
							cin.clear();
							cin.ignore(numeric_limits<streamsize>::max(), '\n');
							system("cls");
							cout << " Error: Invalid choice. Please select using numbers only.\n";
							_getch();
							continue;
						}

						switch (aMainOption) {
						case 1: // STUDENT Sub-menu
						{
							int studentChoice = -1;
							while (studentChoice != 0) {
								system("cls");
								cout << "\n--- ADMIN: STUDENT MANAGEMENT ---\n";
								cout << "[1] Search student by name / id number\n";
								cout << "[2] Process Enrollment (Assign roll-number) \n";
								cout << "[3] View all students list\n";
								cout << "[4] View Students by Course\n";
								cout << "[5] Remove Student\n";
								cout << "[0] Back to Main Menu\n";
								cout << "Enter choice: ";

								cin >> studentChoice;
								if (cin.fail()) {
									cin.clear();
									cin.ignore(numeric_limits<streamsize>::max(), '\n');
									continue;
								}
								//1--------------------------------------------------------
								if (studentChoice == 1)
								{
									system("cls");
									string searchQuery;
									cout << "Enter student name or ID number to search: ";
									cin >> searchQuery;
									bool found = false;
									for (const auto& student : Students) {
										if (student.getFirstName() == searchQuery || student.getLastName() == searchQuery || to_string(student.getRollNumber()) == searchQuery) {
											student.getInfo();
											found = true;
											break;
										}
									}
									if (!found) {
										cout << "Student not found." << endl;
									}
									cout << "\nPress any key to continue...";
									_getch();
								}
								//2-----------------------------------------------------------
								// Process enrolment - assign roll number
								else if (studentChoice == 2) 
								{
									system("cls");
									cout << "\n--- PROCESS ENROLLMENT & ASSIGN ROLL NUMBERS ---\n";

									// Filter unassigned students into a temporary list (Strictly checking for rollNumber == 0)
									vector<Student*> unassignedStudents;
									for (auto& student : Students) {
										if (student.getRollNumber() == 0) {
											unassignedStudents.push_back(&student);
										}
									}

									if (unassignedStudents.empty()) {
										cout << "All registered students already have a roll number assigned.\n";
									}
									else {
										cout << "Select a student to process enrollment:\n";
										int index = 1;
										for (const auto& studentPtr : unassignedStudents) {
											cout << "[" << index << "] " << studentPtr->getFirstName() << " " << studentPtr->getLastName()
												<< " (Email: " << studentPtr->getEmail() << ")" << endl;
											index++;
										}
										cout << "[0] Back\n";

										int studentSelection = getValidatedInt("Enter choice: ");

										if (studentSelection > 0 && studentSelection <= unassignedStudents.size()) {
											Student* chosenStudent = unassignedStudents[studentSelection - 1];

											// Determine the next available roll number (base 20260001)
											int nextRoll = 20260001;
											for (const auto& student : Students) {
												if (student.getRollNumber() >= nextRoll) {
													nextRoll = student.getRollNumber() + 1;
												}
											}

											// Assign the unique roll number
											chosenStudent->setRollNumber(nextRoll);

											// Save the updated list to file
											Student::saveStudentsToFile("students.txt", Students);

											system("cls");
											cout << "Successfully assigned Roll No. " << nextRoll
												<< " to " << chosenStudent->getFirstName() << " " << chosenStudent->getLastName() << "!\n";
										}
										else if (studentSelection != 0) {
											cout << "Invalid selection.\n";
										}
									}

									cout << "\nPress any key to continue...";
									_getch();
								}
								//3----------------------------------------------------
								//View all students
								else if (studentChoice == 3) 
								{
									system("cls");
									cout << "Students List:\n";
									for (const auto& student : Students) {
										student.getInfo();
									}
									cout << "\nPress any key to continue...";
									_getch();
								}
								//4---------------------------------------------------
								//View students by Course
								else if (studentChoice == 4) 
								{
									system("cls");
									cout << "\n--- View Students by Course ---\n";

									if (availableCourses.empty()) {
										cout << "No courses available in the system.\n";
									}
									else {
										int index = 1;
										vector<string> courseKeys;

										// Display available courses to choose from
										for (const auto& pair : availableCourses) {
											cout << "[" << index << "] " << pair.first << " (Credits: " << pair.second << ")" << endl;
											courseKeys.push_back(pair.first);
											index++;
										}
										cout << "[0] Back\n";

										int courseChoice = getValidatedInt("Select a course number: ");

										if (courseChoice > 0 && courseChoice <= courseKeys.size()) {
											string selectedCourseName = courseKeys[courseChoice - 1];

											// Create a temporary Course object or invoke it using a matching course name
											// Assuming your Course class constructor takes name and credits:
											Course targetCourse(selectedCourseName, availableCourses[selectedCourseName]);

											// Call your member function to display enrolled students
											targetCourse.getStudentsEnrolled(Students);
										}
										else if (courseChoice != 0) {
											cout << "Invalid course selection.\n";
										}
									}

									cout << "\nPress any key to continue...";
									_getch();
								}
								else if (studentChoice == 5)
								{
									// Clear the console screen to present a clean admin interface
									system("cls");

									// Print the header title for the remove student menu
									cout << "\n--- ADMIN: REMOVE STUDENT ---\n";

									// Check if the student vector is empty before trying to list records
									if (Students.empty()) {
										cout << "No students registered in the system.\n";
									}
									else {
										// Prompt the admin to select a student from the numbered list
										cout << "Select a student to remove:\n";
										int index = 1;

										// Loop through the vector of students to display their details
										for (const auto& student : Students) {
											cout << "[" << index << "] " << student.getFirstName() << " " << student.getLastName()
												<< " (ID: " << student.getRollNumber() << ", Email: " << student.getEmail() << ")" << endl;
											index++;
										}
										// Provide an option to exit/go back without removing anyone
										cout << "[0] Back\n";

										// Safely retrieve a validated integer choice from the admin input
										int studentIndexChoice = getValidatedInt("Enter choice to remove: ");

										// Check if the user entered a valid index within the range of the students list
										if (studentIndexChoice > 0 && studentIndexChoice <= Students.size()) {

											// Retrieve a reference to the target student chosen (subtract 1 for 0-based vector indexing)
											Student& targetStudent = Students[studentIndexChoice - 1];

											// Ask the admin for explicit confirmation before permanently deleting the student
											cout << "\nAre you sure you want to remove " << targetStudent.getFirstName()
												<< " " << targetStudent.getLastName() << "? (1 = Yes, 0 = No): ";

											// Get a validated integer confirmation (1 or 0)
											int confirm = getValidatedInt("");

											// If the admin confirms with '1', proceed with deletion
											if (confirm == 1) {
												// Temporarily store the full name for the success output message
												string removedName = targetStudent.getFirstName() + " " + targetStudent.getLastName();

												// Erase the student element from the memory vector using iterator arithmetic
												Students.erase(Students.begin() + (studentIndexChoice - 1));

												// Overwrite and update the external text file database
												Student::saveStudentsToFile("students.txt", Students);

												// Notify the admin of the successful deletion
												cout << "\nSuccessfully removed " << removedName << " from the system!\n";
											}
											else {
												// Handle cancellation if the admin answers anything other than 1
												cout << "\nRemoval cancelled.\n";
											}
										}
										// Handle out-of-range choices (excluding 0, which safely does nothing and exits back)
										else if (studentIndexChoice != 0) {
											cout << "Invalid selection.\n";
										}
									}

									// Pause the console execution so the admin can read the results before clearing/looping back
									cout << "\nPress any key to continue...";
									_getch();
								
								
								}
							}
							break;
						} // <-- Case 1 End

						case 2: // TEACHER Sub-menu
						{
							int teacherChoice = -1;
							while (teacherChoice != 0) {
								system("cls");
								cout << "\n--- ADMIN: TEACHER MANAGEMENT ---\n";
								cout << "[1] Add Teacher Account\n";
								cout << "[2] View all teachers list\n";
								cout << "[3] View Teachers by Course\n";
								cout << "[4] Assign Teacher to a Course\n";
								cout << "[5] View Unassigned Teachers\n";
								cout << "[0] Back to Main Menu\n";
								cout << "Enter choice: ";

								cin >> teacherChoice;
								if (cin.fail()) {
									cin.clear();
									cin.ignore(numeric_limits<streamsize>::max(), '\n');
									continue;
								}
								//Teacher choice 1
								if (teacherChoice == 1) 
								{
									system("cls");
									string firstName, lastName, address, email, username, password;
									int phoneNumber, age;
									cout << "Enter teacher's first name: ";
									cin >> firstName;
									cout << "Enter teacher's last name: ";
									cin >> lastName;
									cout << "Enter age: ";
									cin >> age;
									cout << "Enter address: ";
									cin.ignore();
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
									teacherCredentials[username] = password;
									system("cls");
									newTeacher.saveTeachersToFile("Teachers.txt", TeachersList);

									cout << "Teacher account created successfully!" << endl;
									cout << "\nPress any key to continue...";
									_getch();
								}
								//Teacher choice 2
								else if (teacherChoice == 2) 
								{
									system("cls");
									cout << "Teachers List:\n";
									for (const auto& teacher : TeachersList) {
										teacher.getShortInfo();
									}
									cout << "\nPress any key to continue...";
									_getch();
								}
								//Teacher choice 3
								else if (teacherChoice == 3) 
								{
									system("cls");
									cout << "[3] View Teachers by Course selected\n";
									int index = 1;
									// Mapping temporary numbers to course keys for selection
									vector<string> courseKeys;
									for (auto& pair : availableCourses) {
										cout << "[" << index << "] " << pair.first << " (Credits: " << pair.second << ")" << endl;
										courseKeys.push_back(pair.first);
										index++;
									}
									
									cout << "[0] Back" << endl;

									int tCourseChoice = getValidatedInt("Select a course to list- teachers");
									if (tCourseChoice > 0 && tCourseChoice <= courseKeys.size()) {
										string selectedCourse = courseKeys[tCourseChoice - 1];
										system("cls");
										cout << "\n--- Teachers Teaching: " << selectedCourse << " ---\n";

										bool teacherFound = false;
										for (const auto& teacherIt : TeachersList) {
											// Check if this teacher teaches the selected course. 
											vector<string> assignedCourses = teacherIt.getCoursesAssignedList();

											for (const auto& course : assignedCourses) {
												if (course == selectedCourse) {
													teacherIt.getShortInfo();
													teacherFound = true;
													break;
												}
											}
										}

										if (!teacherFound) {
											cout << "No teachers currently assigned to this course.\n";
										}
									}
									else if (tCourseChoice != 0) {
										cout << "Invalid course selection.\n";
									}

									cout << "\nPress any key to continue...";

									_getch();
								}
								//Teacher choice 4 - ASSIGN TEACHER TO A COURSE
								else if (teacherChoice == 4) 
								{
									//loop through Teachers list
									system("cls");
									cout << "\n--- Select a Teacher from List ---\n";

									if (TeachersList.empty()) {
										cout << "No teachers found in the system.\n";
									}
									else {
										int index = 1;
										// Loop through the vector to show options
										//teacherIt = teacher iterator
										for (const auto& teacherIt : TeachersList) {
											cout << "[" << index << "] " << teacherIt.getFirstName() << " " << teacherIt.getLastName()
												<< " (" << teacherIt.getEmail() << ")" << endl;
											index++;
										}
										cout << "[0] Back\n";

										int selectedTeacherIndex = getValidatedInt("Select a teacher option: ");

										if (selectedTeacherIndex > 0 && selectedTeacherIndex <= TeachersList.size()) {
											// Retrieve the chosen teacher (using choice - 1 for 0-based vector indexing)
											Teacher& selectedTeacher = TeachersList[selectedTeacherIndex - 1];

											system("cls");
											cout << "\n--- Selected Teacher Details ---\n";
											selectedTeacher.getShortInfo();
											selectedTeacher.displayCourses(); // Display courses assigned to this specific teacher
											cout << "" << endl;
											//Course Selection section
											cout << "|--------- COURSES available: " << endl;
											//Loop through available course
											if (availableCourses.empty()) {
												cout << "No courses available at the moment.\n";
											}
											else {
												int index = 1;
												// Mapping temporary numbers to course keys for selection
												vector<string> courseKeys;
												for (auto& pair : availableCourses) {
													cout << "[" << index << "] " << pair.first << " (Credits: " << pair.second << ")" << endl;
													courseKeys.push_back(pair.first);
													index++;
												}
												cout << "[0] Back" << endl;

												int courseChoice = getValidatedInt("Select a course to sign up: ");
												if (courseChoice > 0 && courseChoice <= courseKeys.size()) {
													string selectedCourse = courseKeys[courseChoice - 1];

													// Assign course to the teacher object
													selectedTeacher.assignCourse(selectedCourse);

													// Save the updated teacher list (including assigned courses) to file
													selectedTeacher.saveTeachersToFile("Teachers.txt", TeachersList);

													cout << "\nSuccessfully assigned " << selectedCourse << " to " << selectedTeacher.getFirstName() << "!\n";
												}
												else if (courseChoice != 0) {
													cout << "Invalid course selection.\n";

												}
											}
											
										
											
										}
										
										
										else if (teacherChoice == 0) {
											cout << "Going back...\n";
										}
										else {
											cout << "Invalid selection.\n";
										}
									}

									cout << "\nPress any key to continue...";
									_getch();
								
								
								
								}

								else if (teacherChoice == 5)
								{
									// Clear the console screen for a clean admin view
									system("cls");

									// Display the section header
									cout << "\n--- Unassigned Teachers List ---\n";

									// Check if the overall teacher vector list is empty
									if (TeachersList.empty()) {
										cout << "No teachers found in the system.\n";
									}
									else {
										bool unassignedFound = false; // Flag to track if any unassigned teachers exist
										int index = 1;                 // Counter for numbering the displayed list

										// Loop through each teacher object in the TeachersList vector
										for (const auto& teacherIt : TeachersList) {

											// Check if the teacher has an empty course assignment list
											if (teacherIt.getCoursesAssignedList().empty()) {

												// Print the index number formatting
												cout << "[" << index << "] ";

												// Call the member function to display short info for the unassigned teacher
												teacherIt.getShortInfo();

												// Mark that at least one unassigned teacher was found
												unassignedFound = true;

												// Increment the list index count
												index++;
											}
										}

										// If no teachers matched the unassigned criteria, inform the admin
										if (!unassignedFound) {
											cout << "All teachers currently have at least one course assigned.\n";
										}
									}

									// Pause the screen so the admin can read the results before returning to the menu
									cout << "\nPress any key to continue...";
									_getch();
									}

							}
							break;
						} // <-- Case 2 End

						case 3: // COURSE Sub-menu
						{
							int courseChoice = -1;
							while (courseChoice != 0) {
								system("cls");
								cout << "\n--- ADMIN: COURSE MANAGEMENT ---\n";
								cout << "[1] Add Course\n";
								cout << "[2] View Courses\n";
								cout << "[3] Edit Course\n";
								cout << "[3] Delete Course\n";
								cout << "[0] Back to Main Menu\n";
								cout << "Enter choice: ";

								cin >> courseChoice;
								if (cin.fail()) {
									cin.clear();
									cin.ignore(numeric_limits<streamsize>::max(), '\n');
									continue;
								}

								if (courseChoice == 1) {
									system("cls");

									std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
									// Prompt admin to input course name (may contain spaces) and credits
									std::string courseName;
									int credits;

									std::cout << "Enter course name: ";
									std::getline(std::cin, courseName);
									if (courseName.empty()) {
										std::cout << "Course name cannot be empty.\n";
										continue;
									}

									std::cout << "Enter credits (integer): ";
									if (!(std::cin >> credits)) {
										std::cout << "Invalid credits.\n";
										// clear error and discard rest of line
										std::cin.clear();
										std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
										continue;
									}
									std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

									availableCourses[courseName] = credits;
									std::cout << "Course added: '" << courseName << "' (" << credits << " credits)\n";
									cout << "\nPress any key to continue...";
									_getch();
								}

								else if (courseChoice == 2) 
								{
								


								}

								else if (courseChoice == 3) {
									system("cls");
									cout << "[WIP] Edit Course Logic\n";
									cout << "\nPress any key to continue...";
									_getch();
								}
								else if (courseChoice == 4) {
									system("cls");
									cout << "[WIP] Delete Course Logic\n";
									cout << "\nPress any key to continue...";
									_getch();
								}
							}
							break;
						} // <-- Case 3 End

						case 4: // ACCOUNT Recovery
						{
							system("cls");
							cout << "\nAccount Recovery Selected" << endl;
							cout << "\n[Username] - [Password]" << endl;
							for (const auto& student : Students) {
								student.getCredentials();
							}
							cout << "\nPress any key to go back..." << endl;
							_getch();
							break;
						} // <-- Case 4 End

						case 0: // Logout
						{
							adminLoggedIn = false;
							break;
						}
						} //END-switch (aMainOption)

					} // <-- ENd (adminLoggedIn)
					break;
				}//case 4 end



				case 5: {
					//View all student list
				
					system("cls");
					cout << "\n---------------------------------" << endl;
					cout << "---      STUDENT LIST         ---" << endl;
					cout << "---------------------------------" << endl;

					if (Students.empty()) {
						cout << "No students registered in the system yet.\n";
					}
					else {
						for (const auto& student : Students) {
							student.getInfo();
							cout << "---------------------------------" << endl;
						}
					}

					cout << "\nPress any key to continue..." << endl;
					_getch();
					break;

				}



				case 6: {
					cout << "[6] Exit Selected" << endl;
					cout << "======================================================\n";
					cout << "\t\t Student Management System\t\t" << endl;
					cout << "\t\t\tby NorcturnDevs" << endl;

					_getch();
					program = 0;
				}//Case 6 End

				case 7: {
					cout << "\n--- Loaded Teacher Credentials ---\n";

					for (const auto& credential : teacherCredentials)
					{
						cout << "Username: [" << credential.first << "] "
							<< "Password: [" << credential.second << "]" << endl;
					}

					system("pause");
				}
			}//run end
	}//while program end
};

void Course::getStudentsEnrolled(const vector<Student>& Students) const {
	cout << "\n--- Students Enrolled in " << courseName << " ---\n";
	bool found = false;

	for (const auto& student : Students) {
		vector<string> enrolledCourses = student.getCoursesEnrolledList();

		for (const auto& course : enrolledCourses) {
			if (course == courseName) {
				student.getInfo();
				found = true;
				break;
			}
		}
	}

	if (!found) {
		cout << "No students are currently enrolled in this course.\n";
	}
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


//  /FEAT-  Student SIGNUP | Admin Signin | Teacher Signin  & Credentials File					DONE
//		    Available Courses | Add Teacher Account | View Students List | View Teachers		DONE
//			Save and Load Students to File | Save and Load Teachers to File						DONE
// 
//	/FEAT-	Course File handling 
//			Admin view all students' username & password										DONE
			

//To do's:	
//			Admin - Student Account Recovery													DONE
//			Admin to assign rollNumber to a student and save it to file 
//			Teacher to assign grades to students and save it to file
//			Student to view grades and courses
//			Student SignUp to a Course and use FileHandling										DONE
