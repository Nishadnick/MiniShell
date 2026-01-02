
#include "main.h"

int ind;

int insert_at_last(Slist **head, int pid, char * string)
{
	Slist *new=malloc(sizeof(Slist));
	new->pid=pid;
	strcpy(new->comm, string);
	if(new==NULL)
	{
//		printf("\n no mem allocation\n");
		return FAILURE;		
	}
	if(*head==NULL)
	{
//		printf("\n list emplty \n");
		*head=new;
		return SUCCESS;
		
	}
	Slist *temp=*head;
	while(temp->link!=NULL)
	{
		temp=temp->link;
	}
	temp->link=new;		//replace NULL with the address of new node
	new->link=NULL;		//new node's link is now NULL
	return SUCCESS;
	
}



int print_list(Slist *head)
{
	if (head == NULL)
	{
		printf("INFO : Jobs List is Empty\n");
		return FAILURE;
	}

	Slist *temp=head;
	while (temp!=NULL)		
	{
		ind++;
		printf("[%d]+ stopped  %d -> %s\n",ind, temp->pid, temp->comm);			//this will print the data 
		temp = temp->link;
	}
	ind=0;
	//printf("NULL\n");
	return SUCCESS;
}