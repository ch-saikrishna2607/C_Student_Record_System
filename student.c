#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct student
{
	int roll;
	char name[49];
	float per;
	struct student *next;
}ST;

int add_end(ST **,int);
void delete(ST **);
void show(ST *);
void modify(ST **);
void rev_print(ST *);
void sort(ST **);
int load(ST **);
void save(ST *);
void exit_menu(ST *);


void s1_convert(char *);
int count(ST *);
void pause_screen();

int main()
{
	system("clear");
	char m_op,op;
	int roll_no;
	ST *hptr=0;
	roll_no=load(&hptr);
	while(1)
	{
	printf("*********************************************************\n");
	printf("* STUDENT RECORD MANAGEMENT SYSTEM *\n");
	printf("*********************************************************\n");
	printf("* [A] Add New Student Record *\n");
	printf("* [D] Delete Student Record *\n");
	printf("* [M] Modify Student Record *\n");
	printf("* [S] Show All Student Records *\n");
	printf("* [T] Sort Student Records *\n");
	printf("* [R] Reverse Student Records *\n");
	printf("* [V] Save Records *\n");
	printf("* [E] Exit Program *\n");
	printf("*********************************************************\n");
	scanf(" %c",&m_op);
	switch (m_op)
	{
		case 'a':
		case 'A':
			do{
				roll_no=add_end(&hptr,roll_no);
				printf("do you want to add another record(y/n)\n");
				scanf(" %c",&op);
			}while((op=='y')||(op=='Y'));
			pause_screen();
			break;
		case 'd':
		case 'D':
			delete(&hptr);
			pause_screen();
			break;
		case 'M':
		case 'm':
			modify(&hptr);
			pause_screen();
			break;
		case 't':
		case 'T':
			sort(&hptr);
			pause_screen();
			break;
		case 'r':
		case 'R':
			rev_print(hptr);
			pause_screen();
			break;
		case 'v':
		case 'V':
			save(hptr);
			pause_screen();
			break;
		case 'S':
		case 's':
			show(hptr);
			pause_screen();
			break;
		case 'E':
		case 'e':
			exit_menu(hptr);
			break;

		default:
			printf("invalid option\n");
			pause_screen();
			break;
	}
	}

}


int add_end(ST **ptr,int n)
{
	int j;
	char s[49];
	ST *temp=(ST *)malloc(sizeof(ST));
	temp->roll=n;
	printf("Enter name for roll:%d \n",n);
	scanf(" %[^\n]",temp->name);
r_name:
	j=0;
	strcpy(s,temp->name);
	while(s[j]!='\0')
	{
		if(s[j]==' ')
		{
			printf("Spaces are not allowed\nRe-enter the name\n");
			scanf(" %[^\n]",temp->name);
			goto r_name;
		}
		else
			j++;
	}
	printf("Enter percentage of the student\n");

r_per:
        if((scanf(" %f",&temp->per))!=1)
	{
		printf("Invalid input!!!\nEnter numbers only\n");
		while(getchar() !='\n');
		goto r_per;
	}

	else if((temp->per <0 ) || (temp->per > 100))
	{
		printf("Percentage must in between the 0-100\n");
		printf("Re-Enter percentage\n");
		goto r_per;
	}
	if(*ptr==0)
	{
	temp->next=*ptr;
	*ptr=temp;
	}
	else 
	{
		ST *last=*ptr;
		while(last->next !=0)
			last= last->next;
		temp->next=last->next;
		last->next=temp;
	}

	return n+1;
}


void delete(ST **ptr)
{
	if(*ptr == NULL)
	{
		printf("No records available to delete\n");
		return;
	}

	char d_op;
	int r_no;

	while(1)
	{
		printf("*********************************************************\n");
		printf("*%-14s %-40s*\n"," ","DELETE STUDENT RECORD");
		printf("*********************************************************\n");
		printf("*%-55s*\n"," [R] Delete by Roll Number");
		printf("*%-55s*\n"," [N] Delete by Student Name");
		printf("*%-55s*\n"," [B] Back to Main Menu");
		printf("*********************************************************\n");
		scanf(" %c",&d_op);

		if((d_op=='R')||(d_op=='r')||(d_op=='N')||(d_op=='n')||(d_op=='B')||(d_op=='b'))
		{
			switch (d_op)
			{
				case 'R':
				case 'r':
				{
					ST *temp = *ptr, *prv = NULL;
					printf("Enter roll number to delete\n");
					if (scanf(" %d", &r_no) != 1)
					{
					    printf("Invalid roll number! Numbers only.\n");
					    while (getchar() != '\n');
					    return;
					}


					while(temp != 0)
					{
						if(r_no == temp->roll)
						{
							char r_op;
							printf("%d %s %.2f\n",temp->roll, temp->name, temp->per);
							while(1)
							{
								printf("Confirm to delete the record(y/n)\n");
								scanf(" %c",&r_op);
								if((r_op=='y')||(r_op=='Y'))
								{
									if(temp == *ptr)
										*ptr = temp->next;
									else
										prv->next = temp->next;
									free(temp);
									temp = NULL;
									printf("The record is deleted\n");
									return;
								}
								else if((r_op=='n')||(r_op=='N'))
								{
									printf("Record deletion is canceled\n");
									printf("Returning back to main menu\n");
									return;
								}
								else
									printf("Enter a valid option (Y/N)\n");
							}
						}
						prv = temp;
						temp = temp->next;
					}
					if(temp == NULL)
						printf("Record is not found, Returning to the main menu\n");
					return;
				}

				case 'N':
				case 'n':
				{
					ST *temp = *ptr, *prv = NULL, *match = NULL;
					int c, found = 0;
					char s1[49], s2[49], n_op;

					printf("Enter a name to delete\n");
					scanf(" %48s",s1);
					s1_convert(s1);

	
					while(temp != 0)
					{
						strcpy(s2,temp->name);
						s1_convert(s2);
						c = strcmp(s1,s2);
						if(c == 0)
						{
							printf("%d %s %.2f\n",temp->roll, temp->name, temp->per);
							match = temp;
							found++;
						}
						temp = temp->next;
					}

					if(found == 0)
					{
						printf("Record is not found, Returning to the main menu\n");
						return;
					}

					if(found > 1)
					{
						printf("Multiple records found. Enter roll number to delete:\n");
						if (scanf(" %d", &r_no) != 1)
						{
						    printf("Invalid roll number! Numbers only.\n");
						    while (getchar() != '\n');
						    return;
						}
					}
					else
					{
						r_no = match->roll;
					}

	
					temp = *ptr;
					prv = NULL;
					while(temp != 0)
					{
						if(temp->roll == r_no)
						{
							strcpy(s2,temp->name);
                                                	s1_convert(s2);
                                                	c = strcmp(s1,s2);
							if(c!=0)
							{
								printf("Roll no does not match with the searched names\n");
								return;
							}
							while(1)
							{
								printf("Confirm to delete %d %s (Y/N)\n",temp->roll, temp->name);
								scanf(" %c",&n_op);
								if((n_op=='y')||(n_op=='Y'))
								{
									if(temp == *ptr)
										*ptr = temp->next;
									else
										prv->next = temp->next;
									free(temp);
									temp = NULL;
									printf("The record is deleted\n");
									return;
								}
								else if((n_op=='n')||(n_op=='N'))
								{
									printf("Record deletion is canceled\n");
									printf("Returning back to main menu\n");
									return;
								}
								else
									printf("Enter a valid option (Y/N)\n");
							}
						}
						prv = temp;
						temp = temp->next;
					}
					printf("Invalid roll number entered\n");
					return;
				}

				default:
					return;
			}
		}
		else
			printf("Invalid option\n");
	}
}




void modify(ST **ptr)
{
	ST *temp=*ptr, *prv;
	if(*ptr==0)
	{
		printf("No records available to modify\n");
		return;
	}
	char m_op, mr_op;
	int r_no;
	printf("*********************************************************\n");
	printf("*%-14s %-41s*\n"," ","MODIFY STUDENT RECORD");
	printf("*********************************************************\n");
	printf("*%-14s %-41s*\n"," "," [R] Search by Roll Number");
	printf("*%-14s %-41s*\n"," "," [N] Search by Student Name");
	printf("*%-14s %-41s*\n"," "," [B] Back to Main Menu");
	printf("*********************************************************\n");
	
	printf("Enter ur option\n");
	scanf(" %c",&m_op);
	if((m_op=='R')||(m_op=='r'))
	{
		 printf("Enter roll number\n");
                 if(scanf(" %d",&r_no)!=1)
		 {
			 printf("Invalid roll no\n");
			 while(getchar()!='\n');
			 return;
		 }
                 while(temp!=0)
		 {
			 if(r_no==temp->roll)
                         {
				 int j;
				 char r_op,s[49];
                                 printf("%d %s %f\n",temp->roll, temp->name, temp->per);
	               		 printf("*********************************************************\n");
				 printf("*%-10s %-45s\n*"," ","MODIFY STUDENT RECORD OPTIONS");
               			 printf("*********************************************************\n");
        	 	         printf("*%-14s %-41s*\n"," ","[N] Modify Student Name");
	                	 printf("*%-14s %-41s*\n"," ","[P] Modify Percentage");
                		 printf("*%-14s %-41s*\n"," ","[B] Back ");
        		         printf("*********************************************************\n");
	        	         printf("Enter your option\n");
        		         scanf(" %c",&mr_op);
                                 if((mr_op=='n')||(mr_op=='N'))
				 {
					char yn;
					printf("Enter a new name\n");
					scanf(" %[^\n]",s);
					ree_name:
					        j=0;
					        while(s[j]!='\0')
      						{
					                if(s[j]==' ')
 					                {
        					                printf("Spaces are not allowed\nRe-enter the name\n");
                        					scanf(" %[^\n]",s);
                        					goto ree_name;
                					}
                					else
                        				j++;
        					}
					printf("Are you sure to update name(Y/N)\n");
					scanf(" %c",&yn);
				
					if((yn=='Y')||(yn=='y'))
					{
						strcpy(temp->name,s);
						printf("Name updated succesfully\n");
						return;
					}
					else if((yn=='n')||(yn=='N'))
					{
						printf("Name updation canclled\n");
						return;
					}
					else
						printf("Enter y/n\n");
				 }
				 else if ((mr_op=='p')||(mr_op=='P'))
       				 {
					 float p;
					 char yn;
					 printf("Enter new percentage\n");
				ree_per:
					 if((scanf(" %f",&p))!=1)
					 {
						 printf("Invalid input, Enter numbers only\n");
						 while(getchar()!='\n');
						 goto ree_per;
					 }

					 
					else if((p <0 ) || (p > 100))
				        {
   			                	printf("Percentage must in between the 0-100\n");
				                printf("Re-Enter new percentage\n");
				                goto ree_per;
				        }
					printf("Are u sure to update the percentage\n");
					scanf(" %c",&yn);
					if((yn=='Y')||(yn=='y'))
					{
						temp->per=p;
						printf("Percentage updated sucessfully\n");
						return;
					}
					else if((yn=='n')||(yn=='N'))
					{
						printf("Percentage updation canclled\n");
						return;
					}
					else
						printf("Enter y/n\n");
                                 }
				 else if((mr_op=='B')||(mr_op=='b'))
					 return;
				 else
					 printf("Invalid option\n");
			 }
			 else
				 temp=temp->next;
		}
		if (temp==NULL)
		{
			printf("record not found\n");
			return;
		}
	}

	else if((m_op=='N')||(m_op=='n'))
	{
		ST *temp=*ptr, *match=NULL;
                int c, j, found=0, temp_roll;
                char s1[49],s2[49],s[49],mn_op;
                printf("Enter a name to search\n");
                scanf("%s",s1);
                while(temp!=0)
                {
			s1_convert(s1);
			strcpy(s2,temp->name);
                        s1_convert(s2);
                        c=strcmp(s1,s2);
                        if(c==0)
                        {
				printf("%d %s %f\n",temp->roll, temp->name, temp->per);
				match=temp;
				found++;
			}
			temp=temp->next;
		}

		if(found==0)
		{
			printf("Records not found\n");
			return;
		}

		if(found>1)
		{
			printf("Multiple records found\n");
			printf("Enter roll number to modify\n");
			if(scanf(" %d",&temp_roll) !=1)
			{
				printf("Inalid roll number\n");
				while(getchar()!='\n');
				return;
			}
			temp=*ptr;
			while(temp!=0)
			{
				if(temp->roll==temp_roll)
				{
					strcpy(s2,temp->name);
		                        s1_convert(s2);
                		        c=strcmp(s1,s2);
					if(c==0)
						break;
					else
					{
						printf("Roll number does not match to the searched names\n");
						return;
					}
				}
				else
					temp=temp->next;

			}
		}
		else
			temp_roll=match->roll;
		
		temp=*ptr;
		while(temp!=0)
		{
			if(temp_roll==temp->roll)
			{
            	       printf("%d %s %f\n",temp->roll, temp->name, temp->per);
	                     printf("*********************************************************\n");
                                printf("*%-10s %-45s\n*"," ","MODIFY STUDENT RECORD OPTIONS");
                                printf("*********************************************************\n");
                                printf("*%-14s %-41s*\n"," ","[N] Modify Student Name");
                                printf("*%-14s %-41s*\n"," ","[P] Modify Percentage");
                                printf("*%-14s %-41s*\n"," ","[B] Back ");
                                printf("*********************************************************\n");
                                printf("Enter your option\n");
                                scanf(" %c",&mn_op);
				 if((mn_op=='n')||(mn_op=='N'))
                                 {
                                        char yn;
                                        printf("Enter a new name\n");
                                        scanf(" %[^\n]",s);
                                        re_name:
                                                j=0;
                                                while(s[j]!='\0')
                                                {
                                                        if(s[j]==' ')
                                                        {
                                                                printf("Spaces are not allowed\nRe-enter the name\n");
                                                                scanf(" %[^\n]",s);
                                                                goto re_name;
                                                        }
                                                        else
                                                        j++;
                                                }
                                        printf("Are you sure to update name(Y/N)\n");
                                        scanf(" %c",&yn);

                                        if((yn=='Y')||(yn=='y'))
                                        {
                                                strcpy(temp->name,s);
                                                printf("Name updated succesfully\n");
						strcpy(s1,temp->name);
						return;
                                        }
                                        else if((yn=='n')||(yn=='N'))
                                        {
                                                printf("Name updation canclled\n");
						return;
                                        }
                                        else
                                                printf("Enter y/n\n");
                                 }
                                 else if ((mn_op=='p')||(mn_op=='P'))
                                 {
                                         float p;
                                         char yn;
                                         printf("Enter new percentage\n");
				 re_per:
                                         if((scanf(" %f",&p))!=1)
                                         {
                                                 printf("Invalid input, Enter numbers only\n");
                                                 while(getchar()!='\n');
                                                 goto re_per;
                                         }


                                        else if((p <0 ) || (p > 100))
                                        {
                                                printf("Percentage must in between the 0-100\n");
                                                printf("Re-Enter new percentage\n");
                                                goto re_per;
                                        }

                                        printf("Are u sure to update the percentage\n");
                                        scanf(" %c",&yn);
                                        if((yn=='Y')||(yn=='y'))
                                        {
                                                temp->per=p;
                                                printf("Percentage updated sucessfully\n");
						return;
                                        }
                                        else if((yn=='n')||(yn=='N'))
					{
                                                printf("Percentage updation canclled\n");
						return;
					}
                                        else
                                                printf("Enter y/n\n");
                                 }
                                 else if((mn_op=='B')||(mn_op=='b'))
                                         return;
                                 else
                                         printf("Invalid option\n");
			}
			else
				temp=temp->next;

                }
                if(temp==NULL)
                	printf("record not found\n");
                return;
	}
}


int load(ST **ptr)
{
	int roll_no=101;

	FILE *fp=fopen("student.txt","r");
	if (fp==NULL)
	{
		printf(" new database will be created after saving\n");
		return roll_no;
	}
	int roll;
        char name[50];
        float per;
        while (fscanf(fp, "%d %s %f", &roll, name, &per) == 3)
        {
                ST *temp = malloc(sizeof(ST));
                if (temp == NULL)
                        break;
                temp->roll = roll;
                strcpy(temp->name, name);
                temp->per = per;
                if(*ptr==0)
	        {
       			temp->next=*ptr;
		        *ptr=temp;
	        }
	        else
	        {
        	        ST *last=*ptr;
	                while(last->next !=0)
        	                last= last->next;
	                temp->next=last->next;
	                last->next=temp;
       		}

                if (roll >= roll_no)
                        roll_no = roll + 1;
        }
        fclose(fp);
        return roll_no;
}


void save(ST *ptr)
{
	FILE *fp=fopen("student.txt","w");
	if(fp==0)
	{
		printf("No record availble to save\n");
		return;
	}
	while(ptr!=NULL)
	{
		fprintf(fp,"%d %s %f\n",ptr->roll, ptr->name, ptr->per);
		ptr=ptr->next;
	}
	printf("File saved successfully\n");
	fclose(fp);
}


void show(ST *ptr)
{
	if(ptr==0)
	{
		printf("No data available to show\n");
		return;
	}
	int count=0;
	printf("===================================================================\n");
        printf("| %-8s | %-28s | %-8s |\n", "Roll No", "Student Name", "Percentage");
        printf("===================================================================\n");
	while(ptr!=0)
	{
		printf("| %-8d | %-28s | %6.2f%%   |\n",ptr->roll, ptr->name, ptr->per);
		printf("=================================================================\n");
		
		count++;
		ptr=ptr->next;
	}
	printf("Total record=%d\n",count);
}



void rev_print(ST *ptr)
{
	ST *temp=ptr;
        int c,i,j;
	c=count(ptr);
	if (c==0)
	{
                printf("No records available\n");
		return;
	}
        printf("===================================================================\n");
        printf("| %-8s | %-28s | %-8s |\n", "Roll No", "Student Name", "Percentage");
        printf("===================================================================\n");
	
	for(i=0; i<c; i++)
	{
		ptr=temp;
		for(j=0; j<c-1-i; j++)
			ptr=ptr->next;

                printf("| %-8d | %-28s | %6.2f%%   |\n",ptr->roll, ptr->name, ptr->per);
                printf("=================================================================\n");
              
	}
        printf("Total record=%d\n",c);
}


void sort(ST **ptr)
{
	int c,i,j;
	char s_op;
	if(*ptr==0)
	{
		printf("No record are avilable to sort\n");
		return;
	}
	printf("*********************************************************\n");
	printf("*%-15s %-38s*\n"," ","SORT STUDENT RECORDS ");
	printf("*********************************************************\n");
	printf("*%-53s\n","[N] Sort by Student Name ");
	printf("*%-53s\n","[P] Sort by Percentage");
	printf("*%-53s\n"," [B] Back to Main Menu");
	printf("*********************************************************\n");
	printf("Enter your option...");
	scanf(" %c",&s_op);
	printf("\n");
	if((s_op=='p')||(s_op=='P'))
	{
		c=count(*ptr);
		ST **p=(ST **)malloc(c*sizeof(ST *));
		ST *buf;
		ST *temp=*ptr;
		for(i=0; i<c; i++)
		{
			p[i]=temp;
			temp=temp->next;
		}

		for(i=0; i<c-1; i++)
		{
			for(j=i+1; j<c; j++)
			{
				if(p[i]->per < p[j]->per)
				{
					buf=p[i];
					p[i]=p[j];
					p[j]=buf;
				}
			}
		}
		printf("=================================================================\n");
   		printf("| %-8s | %-28s | %-15s |\n", "Roll No", "Student Name", "Percentage");
		printf("=================================================================\n");
    		for (i = 0; i < c; i++)
    		{
        		printf("| %-8d | %-28s | %6.2f%%         |\n", p[i]->roll, p[i]->name, p[i]->per);
        		printf("=================================================================\n");
    		}
    		printf("Total record=%d\n", c);

    		free(p);
	}

	else if((s_op=='n')||(s_op=='N'))
	{
		int c = count(*ptr);
		if (c == 0)
    		{
        		printf("No records available\n");
        		return;
    		}

    		ST **p = (ST **)malloc(c * sizeof(ST *));
    		ST *buf;
    		ST *temp = *ptr;
    		char s1[49], s2[49];
    		int i, j;

    		for (i = 0; i < c; i++)
    		{
        		p[i] = temp;
        		temp = temp->next;
    		}

		for (i = 0; i < c - 1; i++)
    		{
        		for (j = i + 1; j < c; j++)
        		{
            			strcpy(s1, p[i]->name);
            			strcpy(s2, p[j]->name);
            			s1_convert(s1);
            			s1_convert(s2);

            			if (strcmp(s1, s2) > 0)
            			{
                			buf = p[i];
                			p[i] = p[j];
                			p[j] = buf;
            			}
        		}
    		}

    		printf("=================================================================\n");
    		printf("| %-8s | %-28s | %-15s |\n", "Roll No", "Student Name", "Percentage");
    		printf("=================================================================\n");
    		for (i = 0; i < c; i++)
    		{
        		printf("| %-8d | %-28s | %6.2f%%         |\n", p[i]->roll, p[i]->name, p[i]->per);
        		printf("=================================================================\n");
    		}
    		printf("Total record=%d\n", c);

    		free(p);
	}
	else if((s_op=='B')||(s_op=='b'))
	{
		printf("Returning to main menu\n");
		return;
	}

	else
		printf("Invalid option\n");
}

void exit_menu(ST *ptr)
{
	char e_op;
	printf("*********************************************************\n");
	printf("*%-16s %-38s*\n"," ","EXIT CONFIRMATION");
	printf("*********************************************************\n");
	printf("*%-55s*\n"," [S] Save Changes and Exit");
	printf("*%-55s*\n"," [E] Exit Without Saving");
	printf("*%-55s*\n"," [C] Cancel");
	printf("*********************************************************\n");
	scanf(" %c",&e_op);
	switch (e_op)
	{
		case 's':
		case 'S':
			save(ptr);
			exit(0);
			
		case 'E':
		case 'e':
			printf("Exiting without saving the data\n");
			exit(0);

		case 'c':
		case 'C':
			return;

		default:
			printf("Invalid option\n");
			break;
	}
}


int count(ST *ptr)
{
	int c=0;
	while(ptr!=0)
	{
		c++;
		ptr=ptr->next;
	}
	return c;
}


void s1_convert(char *s1)
{
	char temp[49];
	int i=0;
	while(s1[i]!='\0')
	{
		if((s1[i]>='a') && (s1[i]<='z'))
			s1[i]=s1[i]-32;
		i++;
	}
}


void pause_screen()
{
    while(getchar() != '\n');       
    printf("Press Enter to continue.....");
    fflush(stdout);
    while(getchar() != '\n');     
}
