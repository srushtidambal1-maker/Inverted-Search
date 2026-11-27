/*
 * Name: srushti
 * Description: Provides the menu-driven entry point for the inverted-search project.
 * It validates input files and coordinates create, display, save, search, and update operations.
 * The menu continues accepting operations until the user selects the exit option.
 * Sample Input: ./a.out abc.txt text.txt, followed by menu choice 1
 * Sample Output: Database created successfully
 */

#include "inverted.h"
int flag1=0,after_update=0;			// flag 1----->update database   flag2------> search database

/**
 * @brief Runs the command-line inverted-search application and its operation menu.
 * @param argc Number of command-line arguments, including the executable name.
 * @param argv Array containing the executable name and input text filenames.
 * @return 0 when the application exits or cannot continue with the supplied files.
 */
int main(int argc, char *argv[])
{
    F_node *head = NULL;
    hash HT[27];

    // Validate_files
	if(argc<2)
	{
		printf("Enter appropriate arguments\n");
		printf("Expected input----> ./a.out valid_file1 valid_file2 ....\n");
		printf("Should not include backup file in it\n");
		return 0;
	}
	if(validate_files(argv,&head)==FAILURE)
	{
		return 0;
	}

	printf("NEW FILES: ");
    print_filenames(head);
	printf("----------------------------------------------------------------------------------------------------------\n");

	// create variable for hash table for storage
	hash hash_table[27];
	memset(hash_table, 0, sizeof(hash_table));
	char str[20];
	
    int option;
    do
    {
	printf("\nSelect your choice among following operations:\n1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n\nEnter your choice : ");
	__fpurge(stdin);
	scanf("%d", &option);

	switch (option)
	{
	    case 1:
		if(flag1)				// if created database and agin want to create
		{
			printf("Already created!\n");
			break;
		}
		if(after_update==1 || flag1==0)			// clear data base and then store 
		{
			int i=0;
			while(i<27)
			{
				M_node *temp_main=hash_table[i].H_link;
				while(temp_main!=NULL)
				{
					S_node *temp_sub=temp_main->sub_link;
					while(temp_sub!=NULL)
					{
						temp_main->sub_link=temp_sub->sub_link;
						free(temp_sub);
						temp_sub=temp_main->sub_link;
					}
					hash_table[i].H_link=temp_main->main_link;
					free(temp_main);
					temp_main=hash_table[i].H_link;
				}
				i++;
			}
		}
		create_database(hash_table, head);
		printf("Database creeated successfully\n");
		flag1=1;
		break;

	    case 2:
		display_database(hash_table);
		break;

	    case 3:      //save database
		while(1)
		{
			 printf("Enter the file name in which you want to save: ");
			__fpurge(stdin);
			scanf("%[^\n]",str);
			if(validate_backup(str)==0)
			{
				printf("Invalid file name!\n");
				continue;
			}
			break;
		}
		if(save_database(hash_table,str)==FAILURE)
		{
			printf("Saving databse failed!\n");
			bzero(str,sizeof(str));
			break;
		}
		printf("Saved in backup file %s SUCCESSFULLY!",str);
		printf("\n");
		bzero(str,sizeof(str));

		flag1=0;		// after save update can be performed 
		break;

	    case 4:	// search database
		search_database(hash_table);
		bzero(str,sizeof(str));
		break;

	    case 5:
		if(flag1==1)
		{
			printf("Update database cannot be performed\n");
			break;
		}
		update_database(hash_table,head);
		after_update=1;
		break;

	    case 6:
		exit_operation();
		break;

		default:
		printf("INFO : Please enter the valid option\n");
		break;
	}
    }while( option != 6 );

    return 0;
}
