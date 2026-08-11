#pragma once
#pragma once
#include "User.h"
#include <iostream>
#include <vector>
#include <map>
#include "Grade.h"
#include <fstream>
#include <sstream>

using namespace std;


class Admin : public User
{
private:

	vector<string> coursesAssigned;

public:

	Admin(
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
	

	void getInfo() const {
		cout << "\n";
		cout << "Admin Name: " << getFirstName() << " " << getLastName() << endl;
		cout << "Email: " << getEmail() << endl;
		cout << "------------------------------" << endl;
	}


};

