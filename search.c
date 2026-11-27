/*
 * Name: srushti 
 * Description: Searches the inverted index for a word entered by the user.
 * It selects the matching hash bucket and compares the stored word records.
 * Matching filenames and occurrence counts are displayed in a formatted table.
 * Sample Input: hello
 * Sample Output: The files containing "hello" and its count in each file
 */

#include "inverted.h"

/**
 * @brief Repeatedly searches for user-supplied words in the database.
 * @param hash_table Hash table containing the inverted-index records.
 */
void search_database(hash *hash_table)
{
    int count = 0;
    for(int i = 0; i < 27; i++)
    {
        if(hash_table[i].H_link != NULL)           // content is there in hash table
        {
            count = 1;
            break;
        }
    }
    if(count == 0)
    {
        printf("There is no content in the database to SEARCH!\n");
        printf("Do you want to search from any backup file?[Y/N] ");
        char ch;
        __fpurge(stdin);
        scanf("%c", &ch);
        if(ch == 'y' || ch == 'Y')
        {
            char store[100];
    
            while(1)
            {
                printf("Enter the backup file name you want to search in: ");
                __fpurge(stdin);
                scanf("%[^\n]", store);
                if(validate_backup(store))
                {
                    load_content(hash_table, store);
                    search_database(hash_table);
                    return;
                }
            }
        }
        else
        {
            printf("-----------------------EMPTY DATABASE!-----------------------\n");
            return;
        }
    }

    
    while(1)
    {
        printf("\nEnter word you want to search (or type 'exit' to go back): ");
        char search[100];
        __fpurge(stdin);
        scanf("%s", search);            // read until space only 

        // Check if user wants to exit the search loop
        if(strcmp(search, "exit") == 0 || strcmp(search, "q") == 0)
        {
            printf("Exiting search...\n");
            return;
        }

        for(int i = 0; search[i]; i++)
        {
            search[i] = tolower(search[i]);
        }

        int index;
        if(isalpha(search[0]) == 0)          // not alphabet
        {
            index = 26;
        }
        else
        {
            index = (search[0] - 'a') % 26;
        }

        if(hash_table[index].H_link == NULL)
        {
            printf("No words found in this bucket!\n");
            continue; 
        }

        int got = 0;
        M_node *temp_main = hash_table[index].H_link;
        while(temp_main != NULL)
        {
            if(strcmp(temp_main->word, search) == 0)
            {
                got = 1;
                printf("|------------------------------------------------------------------|\n");
                printf("|%-10s %-10s %-15s %-15s %-10s|\n", "INDEX", "WORD", "FILE COUNT", "FILE NAME", "WORD COUNT  ");
                printf("|------------------------------------------------------------------|\n");
                printf("|%-10d %-10s %-15d ", index, temp_main->word, temp_main->file_count);

                S_node *temp_sub = temp_main->sub_link;
                int sub_count = 0;
                for(int j = 0; j < temp_main->file_count; j++)
                {
                    if(sub_count)
                    {
                        printf("|%38s", " ");
                    }
                    printf(" %-15s %-10d |\n", temp_sub->filename, temp_sub->word_count);
                    sub_count = 1;
                    temp_sub = temp_sub->sub_link;
                }
                printf("|------------------------------------------------------------------|\n");
                break;
            }
            else
            {
                temp_main = temp_main->main_link;
            }
        }

        if(got == 0)
        {
            printf("Word Not Found in the database\n");
        }
    }
}