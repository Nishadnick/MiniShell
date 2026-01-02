#include "main.h"
pid_t pid;
extern int flag;
void scan_input(char *prompt, char *input_string)
{
	
	struct sigaction newsig;
	memset(&newsig, 0, sizeof(newsig));
	//newsig.sa_sigaction=signal_handler;
	//newsig.sa_flags=SA_NODEFER;
	newsig.sa_handler=signal_handler;
	sigaction(SIGINT,&newsig,NULL);					// interrutp  SIGINT
	//variable declaration
	char *command;
	int command_type, status, ret_status, sig_num;
	Slist *head = NULL;								//for jobs list
	//while(1)
	//{
	//register the signal
	//signal(SIGINT,&signal_handler);				//interrupt
	signal(SIGTSTP,&signal_handle);					//stop			SIGTSTP
	
	while(1)
	{
		status=-1;										//without this the cntrl+c handler doesn't register 
														//or consider a kill signal, it thinks as its a normal termination
			memset(input_string, '\0', 25);						//this is important 
		printf(ANSI_COLOR_RED "[%s]$"ANSI_COLOR_RESET,prompt);
		//clear the output buffer
		fflush(stdout);
		scanf("%[^\n]s",input_string);
		//clear the input buffer
		//getchar();
		//fflush(stdin);									//
		__fpurge(stdin);
		
		//printf("1flag=%d\n",flag);
		if(flag==1)
		{
			flag=0;
			continue;
		}
		//printf("2flag=%d\n",flag);
		//customize the prompt
		if((strncmp("PS1=",input_string,4))==0) //input string[] -> PS1=minishell
		{
			if(input_string[4]!=' ')
			{
				strcpy(prompt, &input_string[4]);
				//clear the input string
				memset(input_string, '\0', 25);
				continue;
			}
		}
		if((strncmp("jobs",input_string,4))==0)
		{
			print_list(head);
			continue;
		}
		if((strncmp("bg",input_string,2))==0)
		{
			input_string[2]='\0';
			sl_delete_last(&head,input_string);
			continue;
		}
		if((strncmp("fg",input_string,2))==0)
		{
			input_string[2]='\0';
			sl_delete_last(&head,input_string);
			continue;
		}
		
		//to get the command
		command= get_command(input_string);
		//printf("command is %s\n",command);				//chking
		command_type = check_command_type(command);
		//printf("command_type is %d \n",command_type);	//chking
		
		//if(command_type==NO_COMMAND)
		{
		//	printf("Error: No command like this\n");		//chking	//but not needed really
		//	continue;
		}
		if(command_type==0)
		{
			printf("Error: No command like this\n");
			continue;
		}
		
		if(command_type==EXTERNAL)
		{
			pid=fork();							
			if(pid==0)						//child is made becasue the command is external
			{
				//child process
				ret_status=system(input_string);			//execution
				if(ret_status==0)
				{
					//printf("this is exit 0\n");			//this is when normal end happens
					exit(0);
				}
				else
				{
					//printf("this is exit 1\n");			//this is by a signal(SIGINT) to end
					exit(1);
				}
			}
			else if(pid > 0)		//parent process					
			{
				
				//wait(&status);							//waiting for child to complete the work and just Die!
				waitpid(pid,&status,WUNTRACED|WSTOPPED);		//generates value for process if that stops
				if(WIFEXITED(status))
				{
					//printf("child %d terminated normally\n",pid);
					fflush(stdout);
					//printf("\n");
					
				}
				if( WIFSTOPPED(status)!=0)
				{
					if(WSTOPSIG(status)==SIGSTOP)
					{
						//printf("the input_string '%s'\n",input_string);
						//printf("Command '%s'\n",command);
						insert_at_last(&head, pid, input_string);
						printf("\nSTOP SIGNAL pid %d and parent %d\n",pid, getpid());
						fflush(stdout);
						//printf("\n");
						//continue;
					}
				}
				if( WIFSIGNALED(status)!=0)
				{
					if(WTERMSIG(status)==SIGKILL)			//no need incase of cntrl+c
					{
						//printf("CHILD KILLED\n");
						fflush(stdout);
						printf("\n");
						continue;
					}
				}
				
		/*		else if( WIFSIGNALED(status)!=0)
				{
					//printf("WIFSIGNALED(status) %d   WTERMSIG(status) %d\n",WIFSIGNALED(status), WTERMSIG(status));
					if(WTERMSIG(status)==SIGINT)
					{
						printf("SIGINT cntrl+C from Handler\n");
						printf("\nPID of CHild Process %d and parent PID %d\n", pid,getpid());
						fflush(stdout);
						//printf("\n");
						
					}
					else if(WTERMSIG(status)==SIGKILL)
					{
						printf("Signal SIGTSTP cntrl+z from Handler\n");
						printf("\nPID of CHild Process %d and parent PID %d\n", pid,getpid());
						//signal(SIGTSTP, SIG_DFL);
						fflush(stdout);
						//signal(SIGTSTP,SIG_DFL);
						printf("\n");
						
					}
				
				}*/
			}
			else
			{
				perror("fork");
				exit(2);
			}
		}
		
		//call function to impliment echo command
		echo(input_string, status);
		
		//function to impliment internal commands
		execute_internal_commands(input_string);
	}
}

