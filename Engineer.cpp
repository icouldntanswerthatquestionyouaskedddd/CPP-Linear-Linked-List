//Creator: Novia Weng
//Due date: 10.13.2025
//Class: CS260
//Project/program number: Project 1
//This project allows users to create a list of engineers that each have a first and last name, a title level, and an assessment level. Users can display the engineers in the list with their information, as well as perform operations on the list to keep these engineers organized.

//Filename: EngineerList.cpp
//The purpose of this module is that it contains implementations for the member functions of Engineer class, which manage the modification of the Engineer ADT's data members through setter functions as well as returning the data through getter functions.


#include "Engineer.h"

using namespace std;

Engineer::Engineer() //Constructor that initializes data members
{
	firstname = nullptr;
	lastname = nullptr;
	titlelevel = NONE;
	assessmentlevel = 0;
}

Engineer::~Engineer() //Destructor that deletes allocated cstrings
{
	delete [] firstname;
	delete [] lastname;
}

bool Engineer::setfname(char * fname) //Sets first name to a given cstring using a cstring pointer parameter. Returns true when done.
{
	firstname = fname;
	return true;	
}

bool Engineer::setlname(char * lname) //Sets last name to a given cstring using a cstring pointer parameter. Returns true when done.
{
	lastname = lname;
	return true;
}

bool Engineer::settlevel(int tlevel) //Sets title level to an enum based on a given int parameter, casting the int to an enum. Returns true when done.
{
	titlelevel = static_cast<Level>(tlevel);
	return true;
}

bool Engineer::setalevel(int alevel) //Sets the assessment level based on a given int parameter. Returns true when done.
{
	assessmentlevel = alevel;
	return true;
}

char * Engineer::getfname() //Returns the pointer to the engineer's first name cstring.
{
	return firstname;
}

char * Engineer::getlname() //Returns the pointer to the engineer's last name cstring.
{
	return lastname;
}

int Engineer::gettlevel() //Returns the enum of the engineer's title level as an int.
{
	return titlelevel;
}

int Engineer::getalevel() //Returns the assessment level of the engineer.
{
	return assessmentlevel;
}
