
#include "main.h"
int flag;
extern pid_t pid;
void signal_handler(int sig_num)
{
	if(pid != 0)
	{	
		if(sig_num == SIGINT)
		{		
			//printf("CHILD SIGINT	pid %d and parent %d\n",pid,getpid());
			//printf("\n");
			kill(pid,SIGKILL);				//sending SIGINT to child process			
		 	printf("\n");
		}	
	}
	else
	{
		if(sig_num == SIGINT)
		{
			flag=1;
			//printf("Parent SIGINT\n");
			printf("\n");
		}
	}
}
void signal_handle(int sig_num)
{
	if(pid != 0)
	{
		if(sig_num == SIGTSTP)
		{
			//Terminate the process
			//printf("\n cntr+Z SIGTSTP recieved\n");	
			//printf("\nPID of CHild SIGTSTP %d and parent PID %d\n", pid,getpid());
			//signal(SIGSTOP,SIG_DFL);
			kill(pid,SIGSTOP);
		}
	}
}








//in scan_input
///if child is not termianted normally but by sme signa,..wwhat macro to use after wait() in if

/*

	
		*/