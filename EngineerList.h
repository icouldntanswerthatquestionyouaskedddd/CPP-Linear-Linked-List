//Creator: Novia Weng
//Due date: 10.13.2025
//Class: CS260
//Project/program number: Project 1
//This project allows users to create a list of engineers that each have a first and last name, a title level, and an assessment level. Users can display the engineers in the list with their information, as well as perform operations on the list to keep these engineers organized.

//Filename: EngineerList.h
//This file contains declarations of public member functions, private functions, and private data members of the EngineerList class. It is used to define the EngineerList class for other files, such as the client program file, allowing access to those public functions through the client program.


#ifndef _ENGINEER_LIST_
#define _ENGINEER_LIST_

#include <ostream>
#include "Engineer.h"

class EngineerList
{
public:
	EngineerList();
	~EngineerList();

	bool add(Engineer * engineer);
	int edittlevel(int index);
	bool editalevel(int index, int newlevel);
	bool delworst();
	bool print();
	bool printbytlevel(int inputlevel);
	bool printbyalevel(int inputlevel);
	bool writefile();


private:
	struct Node
	{
		Engineer * data;
		Node * next;
		Node(Engineer * engineer) //Constructor for the node struct used in the linear linked list data structure for EngineerList. Takes an Engineer pointer to set as the data of the node.
		{
			data = engineer;
			next = nullptr;
		}
		~Node()
		{
			delete data;
			data = nullptr;
			next = nullptr;
		}
	};
	Node * head;
	bool recursiveprint(Node * current, int nodenum);
};

#endif // _ENGINEER_LIST_
