#include "Credentials.h"
#include <unordered_map>
#include <string>
#include <iostream>
#include <map>

using namespace std;

// Ensure studentCredentials is only defined once, likely in Credentials.h as 'extern'
// If not, define it here as needed, but only once.

map<string, string> studentCredentials;
map<string, string> teacherCredentials;
map<string, string> adminCredentials;

void InitializeStudentCredentials()
{
    studentCredentials["Romulus"] = "password123";
    studentCredentials["Danessa"] = "password123";
}


void InitializeTeacherCredentials()
{
    teacherCredentials["Teacher1"] = "password123";
    teacherCredentials["Teacher2"] = "password123";
}


void InitializeAdminCredentials()
{
    adminCredentials["Admin1"] = "password123";
    adminCredentials["Admin2"] = "password123";
}