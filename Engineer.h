//Creator: Novia Weng
//Due date: 10.13.2025
//Class: CS260
//Project/program number: Project 1
//This project allows users to create a list of engineers that each have a first and last name, a title level, and an assessment level. Users can display the engineers in the list with their information, as well as perform operations on the list to keep these engineers organized.

//Filename: Engineer.h
//This file contains declarations of public member functions, private functions, and private data members of the Engineer class. It is used to define the Engineer class for other files, such as the client program file, allowing access to those public functions through the client program, and also the EngineerList class which uses the Engineer class's public functions.


#ifndef _ENGINEER_
#define _ENGINEER_

using namespace std;

class Engineer
{
public:
	Engineer();
	~Engineer();
	bool setfname(char * fname);
	bool setlname(char * lname);
	bool settlevel(int tlevel);
	bool setalevel(int alevel);
	char * getfname();
	char * getlname();
	int gettlevel();
	int getalevel();
private:
	char * firstname;
	char * lastname;
	enum Level
	{
		NONE, //enum with value 0 for initializng
		L1,
		L2,
		L3,
		L4,
		L5,
		L6,
		L7,
		L8
	};
	enum Level titlelevel;
	int assessmentlevel;
};

#endif // _ENGINEER_
