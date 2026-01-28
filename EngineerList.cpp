//Creator: Novia Weng
//Due date: 10.13.2025
//Class: CS260
//Project/program number: Project 1
//This project allows users to create a list of engineers that each have a first and last name, a title level, and an assessment level. Users can display the engineers in the list with their information, as well as perform operations on the list to keep these engineers organized.

//Filename: EngineerList.cpp
//The purpose of this module is that it contains implementations for the member functions of EngineerList class, which manage the linear linked list data structure implementation and all related operations on it.

#include "EngineerList.h"
#include "Engineer.h"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

EngineerList::EngineerList() //Constructor that sets the head pointer to null
{
	head = nullptr;
}
EngineerList::~EngineerList() //Destructor for the EngineerList that deletes all data members
{
	//Delete all nodes in the list by removing the next node of the head and replacing it with the node after that, continuously until the next node of the head is a null pointer. Finally, delete head.
	Node * current = head;
	if (head != nullptr) //If the list is not already empty
	{
		while (current->next != nullptr)
		{
			Node * nextnode = current->next;
			current->next = nextnode->next; //Make the next node after the next node of the current node the new next of the current
			delete nextnode; //Remove the old next node of the current
		}
	}
	delete head;
}

bool EngineerList::add(Engineer * engineer) //Adds a new Engineer to the EngineerList in alphabetical position according to last name, or by first name if the last names are the same. The Engineer pointer argument is for passing in the new Engineer. Returns true if successful.
{
	if (head == nullptr) //If the list is empty
	{
		head = new Node(engineer);
		return true;
	}
	else if (strcmp(head->data->getlname(), engineer->getlname()) > 0)//If the last name of the head comes after the new engineer's last name
	{
		Node * oldhead = head;
		head = new Node(engineer); //Make the new engineer the new head
		head->next = oldhead; //Make the old head the new head's next
	}
	else if (strcmp(head->data->getlname(), engineer->getlname()) == 0 && strcmp(head->data->getfname(), engineer->getfname()) > 0) //If the lst name of the head and the new engineer's last name are the same, and the head's first name comes after the new engineer's first name
	{
		Node * oldhead = head;
		head = new Node(engineer); //Make the new engineer the new head
		head->next = oldhead; //Make the old head the new head's next
	}
	else
	{
		Node * current = head;
		while (current->next != nullptr && (strcmp(current->next->data->getlname(), engineer->getlname()) < 0)) //While the last name of the next engineer after the current engineer comes before the new engineer's
		{
			current = current->next;
		}
		if (current->next != nullptr && strcmp(current->next->data->getlname(), engineer->getlname()) == 0) //If the next engineer after the current engineer's last name is the same as the new engineer's
		{
			while (strcmp(current->next->data->getfname(), engineer->getfname()) < 0 && strcmp(current->next->data->getlname(), engineer->getlname()) == 0) //While the first name of the next engineer after the current engineer comes before the new engineer's (but the last name of the next engineer after the current engineer and the new engineer's last name are still the same)
			{
				current = current->next;
			}
			Node * currnext = current->next;
			current->next = new Node(engineer); //Make the next engineer after the current engineer the new engineer
			current->next->next = currnext; //Make the new engineer's next the current engineer's old next engineer
			return true;
		}
		else //If the next engineer after the current engineer's last name is not the same as the new engineer's, or if the current engineer has no next engineer
		{//Make the new engineer the current's next and make the new engineer's next the old next of the current
			Node * currnext = current->next;
			current->next = new Node(engineer);
			current->next->next = currnext;
			return true;
		}
	}
	return false;
}

int EngineerList::edittlevel(int index) //Promotes an engineer at a given index by increasing the engineer's title level by 1. int index passes in the index for the target engineer. Will return -1 if no such engineer is found, 0 if the engineer is already at max level, and 1 if the engineer is successfully promoted.
{
	int tryset = -1;
	Node * current = head;
	if (current != nullptr)
	{
		for (int i = 1; i < index; i++) //Set current to the pointer at the given index
		{
			if (current != nullptr)
			{
				current = current->next;
			}
		}
		if (current != nullptr) //Once the correct node is found from the index, adjust its title level
		{
			int currlevel = current->data->gettlevel(); //Determine the engineer's current title level, then check if it is already maxed (level 8)
			if (currlevel < 8)
			{
				current->data->settlevel(currlevel + 1);
				tryset = 1;
			}
			else
			{
				tryset = 0;
			}
		}
	}
	return tryset;
}

bool EngineerList::editalevel(int index, int newlevel) //Changes the assessment level of an engineer at a given index to a given level. int index is for passing in the index of the target engineer, and int newlevel is for passing in the level the user wishes to set. Will return false if no such engineer is found.
{
	bool tryset = false;
	Node * current = head;
	if (current != nullptr)
	{
		for (int i = 1; i < index; i++) //Set current to the pointer at the given index
		{
			if (current != nullptr)
			{
				current = current->next;
			}
		}
		if (current != nullptr) //Once the correct node is found from the index, adjust its assessment level
		{
			current->data->setalevel(newlevel);
			tryset = true;
		}
	}
	return tryset;
}

bool EngineerList::delworst() //Removes all engineers with assessment level 1. Returns true if successfully removed and false if no engineers were found.
{
	Node * current = head;
	Node * previous = nullptr;
	bool foundengineers = false;
	while (current != nullptr) //Traverses the list, checking each engineer's assessment level
	{
		if (current->data->getalevel() == 1)
		{
			if (current == head) //If the node is the head, replace it with the next node, then deletes the removed node separately
			{
				Node * oldhead = head;
				head = head->next;
				delete oldhead;
				current = head;
			}
			else //Removes the node from the list by unlinking and relinking the nodes, then deletes the removed node separately
			{
				Node * oldcurrent = current;
				previous->next = current->next;
				current = current->next;
				delete oldcurrent;
			}
			foundengineers = true;
		}
		else
		{
			previous = current;
			current = current->next;
		}
	}
	return foundengineers;
}

bool EngineerList::print() //Client function for the private recursive print function, which takes care of the first call of the recursive print function. Returns true if the recursive print function returns true and false if there are no items in the list to print.
{
	if (head == nullptr) //If there are no nodes to print, return false straightaway
	{
		return false;
	}
	return recursiveprint(head, 1); //Calls recursive print function setting the index number to 1 and starting the current node pointer at head
}

bool EngineerList::recursiveprint(Node * current, int nodenum) //The private recursive function that prints the entire list of engineers. The Node pointer current is used to pass the current node and traverse the list with every call. int nodenum keeps track of the index to be incremented with every call. Returns true when completed.
{
	if (current != nullptr) //Base case: there are no more nodes to print (the current node has become null after moving to the previous node's next)
	{
		cout << "Engineer Index: " << nodenum << " | First Name: " << current->data->getfname() << " | Last Name: " << current->data->getlname() << " | Title Level: L" << current->data->gettlevel() << " | Assessment Level: ";
		int alevel = current->data->getalevel(); //Determines the assessment level of the engineer
	       	//then prints the corresponding text
		if (alevel == 1)
		{
			cout << "Unacceptable" << endl;
		}
		else if (alevel == 2)
		{
			cout << "Needs improvement" << endl;
		}
		else if (alevel == 3)
		{
			cout << "Meets expectations" << endl;
		}
		else if (alevel == 4)
		{
			cout << "Exceeds expectations" << endl;
		}
		else if (alevel == 5)
		{
			cout << "Outstanding" << endl;
		}
		recursiveprint(current->next, nodenum + 1); //Advances the current node to the next node and increments the index by 1
	}
	return true;
}

bool EngineerList::printbytlevel(int inputlevel) //Function to print all engineers of a specific title level. It traverses the list, checking each engineer's title level and comparing with the parameter int inputlevel, which is the level the user specifies to print the engineers for. Returns true if there are engineers to print and false if not.
{
	Node * current = head;
	int nodenum = 1;
	if (current == nullptr) //If the list is empty, return false automatically
	{
		return false;
	}
	bool hasitems = false; //Are there any engineers to print? By default, no
	while (current != nullptr)
	{
		if (current->data->gettlevel() == inputlevel)
		{
			hasitems = true; //Found an engineer to print!
			cout << "Engineer Index: " << nodenum << " | First Name: " << current->data->getfname() << " | Last Name: " << current->data->getlname() << " | Title Level: L" << current->data->gettlevel() << " | Assessment Level: ";
			int alevel = current->data->getalevel(); //Determines the assessment level of the engineer
			//then prints the corresponding text
			if (alevel == 1)
			{
				cout << "Unacceptable" << endl;
			}
			else if (alevel == 2)
			{
				cout << "Needs improvement" << endl;
			}
			else if (alevel == 3)
			{
				cout << "Meets expectations" << endl;
			}
			else if (alevel == 4)
			{
				cout << "Exceeds expectations" << endl;
			}
			else if (alevel == 5)
			{
				cout << "Outstanding" << endl;
			}
		}
		current = current->next;
		nodenum++;
	}
	return hasitems;

}

bool EngineerList::printbyalevel(int inputlevel) //Function to print all engineers of a specific assessment level. It traverses the list, checking each engineer's assessment level and comparing with the parameter int inputlevel, which is the level the user specifies to print the engineers for. Returns true if there are engineers to print and false if not.
{
	Node * current = head;
	int nodenum = 1;
	if (current == nullptr) //If the list is empty, return false automatically
	{
		return false;
	}
	bool hasitems = false; //Are there any engineers to print? By default, no
	while (current != nullptr)
	{
		if (current->data->getalevel() == inputlevel)
		{
			hasitems = true; //Found an engineer to print!
			cout << "Engineer Index: " << nodenum << " | First Name: " << current->data->getfname() << " | Last Name: " << current->data->getlname() << " | Title Level: L" << current->data->gettlevel() << " | Assessment Level: ";
			int alevel = current->data->getalevel(); //Determines the assessment level of the engineer
			//then prints the corresponding text
			if (alevel == 1)
			{
				cout << "Unacceptable" << endl;
			}
			else if (alevel == 2)
			{
				cout << "Needs improvement" << endl;
			}
			else if (alevel == 3)
			{
				cout << "Meets expectations" << endl;
			}
			else if (alevel == 4)
			{
				cout << "Exceeds expectations" << endl;
			}
			else if (alevel == 5)
			{
				cout << "Outstanding" << endl;
			}
		}
		current = current->next;
		nodenum++;
	}
	return hasitems;
}

bool EngineerList::writefile() //Writes the entire working list of engineers to a file called "output.txt" (the file will be created if it does not exist). Returns tre when completed.
{
	ofstream file("output.txt");
	Node * current = head;
	
	if (file.is_open()) //Ensure the file is open
	{
		while (current != nullptr) //Just like a print function, continue until there are no more nodes to rotate through
		{
			file << current->data->getfname() << ";" << current->data->getlname() << ";L" << current->data->gettlevel() << ";";
			int alevel = current->data->getalevel(); //Determines the assessment level of the engineer
			//then writes the corresponding text
			if (alevel == 1)
			{
				file << "Unacceptable" << endl;
			}
			else if (alevel == 2)
			{
				file << "Needs improvement" << endl;
			}
			else if (alevel == 3)
			{
				file << "Meets expectations" << endl;
			}
			else if (alevel == 4)
			{
				file << "Exceeds expectations" << endl;
			}
			else if (alevel == 5)
			{
				file << "Outstanding" << endl;
			}	
			current = current->next;
		}
		file.close();
	}
	return true;
}
