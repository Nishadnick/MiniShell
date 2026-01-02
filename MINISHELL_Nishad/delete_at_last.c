#include "main.h"

int sl_delete_last(Slist **head, char* ground)
{

	if(*head==NULL)
	{
		printf("Jobs LIst is empty\n");
		return FAILURE;
	}
	
	Slist *temp=*head;
	
	if(temp->link==NULL)				//temp=*head and when head-link==NULL then temp
	{
		
		
		if(strcmp(ground,"bg")==0)
		{
			printf("Running bg %s&\n",temp->comm);
			char back_ground[20];
			strcpy(back_ground,temp->comm);
			system(strcat(back_ground,"&"));		//while this is running , temp->comm is running
		}
		else if(strcmp(ground,"fg")==0)
		{
			printf("Running fg %s\n",temp->comm);
			system(temp->comm);
		}
		
		//		printf("1st node is null\n");
		*head=NULL;
		free(temp);
		return SUCCESS;
	}
	
	while(temp->link->link!=NULL)
	{
		temp=temp->link;
	}
	Slist *temp2=temp->link;		//here temp is 2nd last and temp->link is pointing to last so temp2 is the last node
	//execute temp2->comm 
	if(strcmp(ground,"bg")==0)
	{
		printf("Running bg %s&\n",temp2->comm);
		char back_ground[20];
		strcpy(back_ground,temp2->comm);
		system(strcat(back_ground,"&"));
	}
	else if(strcmp(ground,"fg")==0)
	{
		printf("Running fg %s\n",temp2->comm);
		system(temp2->comm);
	}
	//system(temp2->comm);
	free(temp2);					//free the memory address and content of last node
	temp->link=NULL;				//now temp is actaully the 2nd last node remains here, we updated its link part
	
	return SUCCESS;
	
	
}