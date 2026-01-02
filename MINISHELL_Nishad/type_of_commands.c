#include "main.h"
int check_command_type(char *command)
{
	//list of bulletin commands
//	char *builtins[] = {"echo","printf","read","cd","pwd","pushd","popd","dirs","let","eval",
//						"set","unset","export","declare","typeset","readonly","getopts","source",
//						"exit","exec","shopt","caller","true","type","hash","bind","help",NULL};
//Ordered List of Built-in Commands
	char *builtins[] = {"bind","caller","cd","declare","dirs","echo","eval","exec","exit","export",
						"getopts","hash","help","let","popd","printf","pushd","pwd","read",
						"readonly","set","shopt","source","true","type","typeset","unset",NULL};

	if(strcmp(command,"\0")==0)
	{
		return NO_COMMAND;
	}
	for(int i=0; builtins[i]!=NULL;i++)
	{
		if(strcmp(command, builtins[i])==0)
		{
			return BUILTIN;
		}			
	}
	//to extract the external commands
	char *external_commands[155]={NULL};
	extract_external_commands(external_commands);
	for(int i=0;external_commands[i]!=NULL;i++)
	{
		if(strcmp(command, external_commands[i])==0)
		{
			return EXTERNAL;
		}
	}
}