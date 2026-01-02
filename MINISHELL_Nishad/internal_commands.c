
#include "main.h"

void execute_internal_commands(char * input_string)
{
	char *path,*backup_path,*shell_path;
	//int fd;
	//Exit , pwd, cd
	
	if(strncmp("exit", input_string, 4)==0)
	{
		exit(1);
	}
	if(strncmp("pwd", input_string, 3)==0)
	{
		system("pwd");
		//strcpy(shell_path,system("pwd"));
		//fd=dup(0);
	}
	if(strncmp("cd", input_string, 2)==0) 	//input_string = cd abc
	{
		chdir(&input_string[3]);			//works fine without spaces
		path = strtok(input_string," ");
		while(path!=NULL)
		{
			backup_path = path;
			path = strtok(NULL," ");
		}
	//	if(strcmp("cd",backup_path)==0)
	//	{
	//		read(fd,&shell_path,50);
	//		chdir(shell_path);
	//		printf("pathname: %s \n",backup_path);
	//	}
	//	else
		{
			chdir(backup_path);
		}
			printf("pathname: %s \n",backup_path);
	}
}