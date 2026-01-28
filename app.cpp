//Creator: Novia Weng
//Due date: 10.13.2025
//Class: CS260
//Project/program number: Project 1
//This project allows users to create a list of engineers that each have a first and last name, a title level, and an assessment level. Users can display the engineers in the list with their information, as well as perform operations on the list to keep these engineers organized.

//Filename: app.cpp
//This module is the implementation for the client program of this project. It manages user input, as well as user interface and output displayed to the user. This program allows users to choose which operations they want to perform on the EngineerList by prompting for their choice and addressing the choice given. Necessary calls to EngineerList and Engineer's functions are completed. This program also manages reading in from a file of test data, input.txt.


#include <iostream>
#include <cstring>
#include <fstream>
#include "EngineerList.h"
#include "Engineer.h"

using namespace std;

bool readfile(EngineerList * &engineerlist);

int main() //Processes user input commands, prompts the user continuously until the user chooses to quit the program. Returns 0 when completed.
{
	EngineerList * engineerlist = new EngineerList();

	int choice = 0;

	cout << "Welcome!" << endl;

	cout << "Loading test data..." << endl;
	bool tryread = readfile(engineerlist); //Read in the test file, input.txt
	cout << "Test data loaded." << endl;

	while (choice != 8) //Loop until the user chooses to quit
	{
		cout << "To modify your list of engineers, please enter the number corresponding to the action you wish to perform:" << endl << "1: Print the list" << endl << "2: Add an engineer to the list" << endl << "3: Promote an engineer" << endl << "4: Change an engineer's assessment level" << endl << "5: Print a list of engineers of a title level" << endl << "6: Print a list of engineers of an assessment level" << endl << "7: Remove performance rating 1 engineers" << endl << "8: Quit the program" << endl;
		cin >> choice;
		cin.get();
		if (choice == 8) //When quitting, delete the engineer list created at the start of the program
		{
			cout << "Writing list to output.txt..." << endl;
			bool trywrite = engineerlist->writefile(); //Write the current list to an output file output.txt
			cout << "List written." << endl;
			delete engineerlist;
			cout << "Goodbye!" << endl;
			cout << "Quitting..." << endl;
		}
		else if (choice == 1) //Print the list
		{
			bool tryprint = engineerlist->print();
			if (tryprint == false)
			{
				cout << "List is empty." << endl;
			}
		}
		else if (choice == 2) //If the user wants to add an engineer
		{
			Engineer * newengineer = new Engineer; //Create a new engineer, then fill in the fields based on user input. First and last name will be allocated here and pointers will be passed in to the setter functions of the new engineer.
			char tempfname[100];
			int flength;
			cout << "Enter the engineer's first name." << endl;
			cin.get(tempfname, 100);
			cin.get();
			flength = strlen(tempfname);
			char * fname = new char[flength + 1]; //Make fname exactly the right size
			strcpy(fname, tempfname);
			bool tryfname = newengineer->setfname(fname);
			cout << "Enter the engineer's last name." << endl;
			char templname[100];
			int llength;
			cin.get(templname, 100);
			cin.get();
			llength = strlen(templname);
			char * lname = new char[llength + 1]; //Make lname exactly the right size
			strcpy(lname, templname);
			bool trylname = newengineer->setlname(lname);
			cout << "Enter the number that corresponds with the engineer's title level (e.g. for level L1, enter 1)." << endl; //Read in an int here, to be cast to an enum in the setter function of the new engineer
			int tlevel;
			cin >> tlevel;
			cin.get();
			bool trytlevel = newengineer->settlevel(tlevel);
			cout << "Enter the number that corresponds with the engineer's assessment level." << endl << "1: Unacceptable" << endl << "2: Needs improvement" << endl << "3: Meets expectations" << endl << "4: Exceeds expectations" << endl << "5: Outstanding" << endl; //Read in the corresonding int for the assessment level
			int alevel;
			cin >> alevel;
			cin.get();
			bool tryalevel = newengineer->setalevel(alevel);
			bool tryadd = engineerlist->add(newengineer); //Once the engineer's fields have been set, add it to the list
		}
		else if (choice == 3) //The user wants to promote an engineer (increase title level by 1). Print all engineers first, then get the index of the target engineer. the edittlevel function will return -1 if no engineer is found, 0 if the target engineer is already at level 8, and 1 if the engineer is promoted successfully.
		{
			bool tryprint = engineerlist->print();
			cout << "Please enter the index of the engineer you wish to promote." << endl;
			int index;
			cin >> index;
			cin.get();
			int tryset = engineerlist->edittlevel(index);
			if (tryset == -1)
			{
				cout << "No engineer found at index " << index << "." << endl;
			}
			else if (tryset == 0)
			{
				cout << "Engineer at index " << index << " has already reached max title level." << endl;
			}
			else if (tryset == 1)
			{
				cout << "Successfully promoted the engineer at index " << index << " by 1 title level." << endl;
			}
		}
		else if (choice == 4) //The user wants to change an engineer's assessment level. Print all engineers first, then get the index of the target engineer and the new assessment level the user wishes to set.
		{
			bool tryprint = engineerlist->print();
			cout << "Please enter the index of the engineer whose assessment level you wish to change." << endl;
			int index;
			cin >> index;
			cin.get();
			cout << "Please enter the assessment level you wish to set for the engineer at index " << index << "." << endl << "1: Unacceptable" << endl << "2: Needs improvement" << endl << "3: Meets expectations" << endl << "4: Exceeds expectations" << endl << "5: Outstanding" << endl;
			int newlevel;
			cin >> newlevel;
			cin.get();
			bool tryset = engineerlist->editalevel(index, newlevel);
			if (tryset == false)
			{
				cout << "No engineer found at index " << index << "." << endl;
			}
			else
			{
				cout << "Successfully changed the assessment level of the engineer at index " << index << "." << endl;
			}
		}
		else if (choice == 5) //The user wants to display engineers for a specific title level.
		{
			cout << "Please enter the title level you wish to display the engineers for (e.g. for L1, enter 1)." << endl;
			int inputlevel;
			cin >> inputlevel;
			bool tryprint = engineerlist->printbytlevel(inputlevel);
			if (tryprint == false)
			{
				cout << "No engineers with that title level found." << endl;
			}
		}
		else if (choice == 6) //The user wants to display the engineers for a specific assessment level.
		{
			cout << "Please enter the assessment level you wish to display the engineers for." << endl << "1: Unacceptable" << endl << "2: Needs improvement" << endl << "3: Meets expectations" << endl << "4: Exceeds expectations" << endl << "5: Outstanding" << endl;
			int inputlevel;
			cin >> inputlevel;
			bool tryprint = engineerlist->printbyalevel(inputlevel);
			if (tryprint == false)
			{
				cout << "No engineers with that assessment level found." << endl;
			}
		}
		else if (choice == 7) //The user wishes to delete all unacceptable engineers/assessment level 1 engineers
		{
			cout << "Removing all unacceptable engineers (assessment level 1)..." << endl;
			bool trydel = engineerlist->delworst();
			if (trydel == false)
			{
				cout << "No unacceptable engineers found." << endl;
			}
			else
			{
				cout << "Unacceptable engineers removed." << endl;
			}
		}
		cin.clear();
	}
	return 0;
}

bool readfile(EngineerList * &engineerlist) //Reads from the input file "input.txt" which is formatted as a line-by-line list of engineer information in the format first_name;last_name;L#;assessment_level (e.g. Ada;Lovelace;L8;Outstanding). Adds these engineers by calling the add function of EngineerList. Since the EngineerList created in the main function must be modified for this, it is passed in by reference as a parameter. When completed, returns true.
{
	fstream file("input.txt");
	char tempfname[100];
	char templname[100];
	int flength;
	int llength;
	int tlevel;
	char tempalevel[100];
	int alevel;
	file.get(tempfname, 100, ';'); //Try reading once
	while(!file.eof())
	{
		flength = strlen(tempfname);
		char * fname = new char[flength + 1];
		strcpy(fname, tempfname);
		file.get(); //Remove ';'
		file.get(templname, 100, ';');
		file.get(); //Remove ';'
		llength = strlen(templname);
		char * lname = new char[llength + 1];
		strcpy(lname, templname);
		file.get(); //Remove 'L'
		file >> tlevel;
		file.get(); //Remove ';'
		file.get(tempalevel, 100, '\n'); //Get the word for the assessment level
		//then set the corresponding int
		if (strcmp(tempalevel, "Unacceptable") == 0)
		{
			alevel = 1;
		}
		else if (strcmp(tempalevel, "Needs improvement") == 0)
		{
			alevel = 2;
		}
		else if (strcmp(tempalevel, "Meets expectations") == 0)
		{
			alevel = 3;
		}
		else if (strcmp(tempalevel, "Exceeds expectations") == 0)
		{
			alevel = 4;
		}
		else if (strcmp(tempalevel, "Outstanding") == 0)
		{
			alevel = 5;
		}
		file.ignore(100, '\n'); //Remove '\n'
		Engineer * newengineer = new Engineer;
		//set the data fields just gathered from the input file
		bool tryfname = newengineer->setfname(fname);
		bool trylname = newengineer->setlname(lname);
		bool trytlevel = newengineer->settlevel(tlevel);
		bool tryalevel = newengineer->setalevel(alevel);
		bool tryadd = engineerlist->add(newengineer); //Add the new engineer to the engineer list
		file.get(tempfname, 100, ';'); //Start the next line reading
	}
	file.close();
	return true;
}

