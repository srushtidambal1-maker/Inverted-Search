/*
 * Name: srushti
 * Description: Updates a saved inverted index with the current input files.
 * It clears the in-memory table, loads the selected backup, and adds new data.
 * The merged database is displayed and saved back to the same backup file.
 * Sample Input: backup.txt and a list containing newly added text files
 * Sample Output: BEFORE UPDATE and AFTER UPDATE database tables
 */

#include "inverted.h"

/**
 * @brief Loads a backup, merges current input files, and saves the updated index.
 * @param hash_table Hash table used to reconstruct and update the database.
 * @param head Head of the linked list of input filenames to merge.
 * @return 0 if the user cancels, 1 on success.
 */
int update_database(hash *hash_table, F_node *head)
{ 
    // Clear the existing hash table safely
    for(int i = 0; i < 27; i++)
    {
        M_node *temp_main = hash_table[i].H_link;
        while(temp_main != NULL)
        {
            S_node *temp_sub = temp_main->sub_link;
            while(temp_sub != NULL)
            {
                S_node *next_sub = temp_sub->sub_link;
                free(temp_sub);
                temp_sub = next_sub;
            }
            M_node *next_main = temp_main->main_link;
            free(temp_main);
            temp_main = next_main;
        }
        hash_table[i].H_link = NULL;
    }

    char str[100];
    while(1)
    {
        printf("Enter the backup file you want to update in: ");
        __fpurge(stdin);
        scanf("%[^\n]", str);
        if(str[0] == 27)
        {
            printf("Action Cancelled\n");
            return 0;
        }
        if(validate_backup(str))
        {
            break;
        }
    }

    load_content(hash_table, str);
    printf("BEFORE UPDATE\n");
    display_database(hash_table);
    
    printf("\n\n");

    // Create a temporary pointer to traverse the file list for new entries
    F_node *curr = head;
    F_node *valid_head = NULL;
    F_node *valid_tail = NULL;

    while(curr != NULL)
    {
        int file_exists = 0;
        // Check if curr->f_name already exists in the loaded backup hash table
        for(int i = 0; i < 27 && !file_exists; i++)
        {
            M_node *m_temp = hash_table[i].H_link;
            while(m_temp != NULL && !file_exists)
            {
                S_node *s_temp = m_temp->sub_link;
                while(s_temp != NULL)
                {
                    if(strcmp(s_temp->filename, curr->f_name) == 0)
                    {
                        file_exists = 1;
                        break;
                    }
                    s_temp = s_temp->sub_link;
                }
                m_temp = m_temp->main_link;
            }
        }

        if(file_exists)
        {
            printf("Note: File '%s' is already in the database. Skipping update for this file.\n", curr->f_name);
        }
        else
        {
            // Build a new list containing only genuinely new files to add
            F_node *new_node = malloc(sizeof(F_node));
            strcpy(new_node->f_name, curr->f_name);
            new_node->link = NULL;

            if(valid_head == NULL)
            {
                valid_head = new_node;
                valid_tail = new_node;
            }
            else
            {
                valid_tail->link = new_node;
                valid_tail = new_node;
            }
        }
        curr = curr->link;
    }

    if(valid_head == NULL)
    {
        printf("No new unique files to add for updating!\n");
        save_database(hash_table, str);
        return 1;
    }

    create_database(hash_table, valid_head);
    printf("AFTER UPDATE\n");
    display_database(hash_table);

    save_database(hash_table, str);          // Save merged database back to backup
    printf("Database updated and saved successfully\n");

    return 1;
}