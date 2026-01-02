/****************************************************************************************************
 *
 *         Program:  MiniShell
 *        Coded by:  Nishad S. Taksande
 *    		  Date:  15-Aug-2022
 *     Description:  A Sub-Shell made in C Programming language.
 *					 it contains Implimentation of some commands 
 *					 to demonstrate the useage of a shell enviornment.
 *					 Crucial Concepts implimented such as: 
 *					 Signal Handling [cntrl+c & cntrl+z, signal(), sigaction(), kill()]
 *					 Multi Processing [fork(), wait(), waitpid()]
 *					 System Calls [open(), read()]
 *					 Linked list with Dynamic Memory
 *  Possible 
 *	Future updates:	 MultiPipe, MultiThreading, Networking
 *                      
 ****************************************************************************************************/

#include "main.h"

int main()
{
	//clear the output screen
	system("clear");
	
	//declare array to store input
	char input_string[25];
	
	//declare array to store prompt
	char prompt[25] = "msh";
	//signal(SIGINT,&signal_handler);				//interrupt
	//signal(SIGTSTP,&signal_handler);				//stop
	//scan the input
	scan_input(prompt, input_string);
	return 0;
}