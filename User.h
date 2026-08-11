#pragma once
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class User
{
private:

	string  firstName;
	string lastName;
	int  age;
	string  address;
	string  email;
	int  phoneNumber;
	string  username;
	string  password;

public:

	User(string firstName, string lastName, int age, string address, string email, int phoneNumber, string username, string password)
		: firstName(firstName), lastName(lastName), age(age), address(address), email(email), phoneNumber(phoneNumber), username(username), password(password)
	{

	}

	//Default constructor - ensures a clean start
	User()
	{
		
		age = 0;
		phoneNumber = 0;
	}


	string getName() const {
		return firstName + " " + lastName;
	}

	string getFirstName() const {
		return firstName;
	}

	string getLastName() const {
		return lastName;
	}



	int getAge() const {
		return age;
	}

	string getAddress() const {
		return address;
	}

	string getEmail() const {
		return email;
	}

	int getPhoneNumber() const {
		return phoneNumber;
	}

	string getUserName() const {
		return username;
	}

	string getPassword() const {
		return password;
	}


	
	virtual void getInfo() const {
		cout << "User Name: " << getName() << endl;
		cout << "Age: " << getAge() << endl;
		cout << "Address: " << getAddress() << endl;
		cout << "Email: " << getEmail() << endl;
		cout << "Phone Number: " << getPhoneNumber() << endl;
		cout << "Username: " << getUserName() << endl;
		cout << "Password: " << getPassword() << endl;
	}
};

