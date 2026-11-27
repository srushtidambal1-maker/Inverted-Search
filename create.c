/*
 * Name: srushti
 * Description: Builds the inverted-index database from validated text files.
 * It normalizes words to lowercase and groups them by their first character.
 * Each word records the source filenames and its occurrence count per file.
 * Sample Input: File list containing abc.txt and text.txt
 * Sample Output: Hash table entries with words, filenames, and word counts
 */

#include "inverted.h"
#include <ctype.h>

/**
 * @brief Creates inverted-index entries for every word in the file list.
 * @param hash_table Hash table that receives the generated index entries.
 * @param head Head of the linked list of validated input filenames.
 */
void create_database(hash *hash_table, F_node *head)
{
    FILE *fp;
    char word[20];
    int index, count, found;

    while (head != NULL)
    {
        fp = fopen(head->f_name, "r");
        if (fp == NULL)
        {
            printf("File cannot be opened\n");
            return;
        }

        // FIXED: Added width specifier %19s to prevent buffer overflow / stack smashing
        while (fscanf(fp, "%19s", word) == 1)      // read 1 word
        {
            found = count = 0;
            for (int i = 0; word[i]; i++)            // convert any uppercase characters to lowercase
            {
                if (isalpha(word[i]))
                    word[i] = tolower(word[i]);
            }

            if (isalpha(word[0]) == 0)            // find index of that word
            {
                index = 26;
            }
            else
            {
                index = (word[0] - 'a') % 26;
            }

            if (hash_table[index].H_link == NULL)      // no main node exist
            {
                // create main node and sub node and fill the details
                M_node *new_main = malloc(sizeof(M_node));
                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->sub_link = NULL;
                new_main->main_link = NULL;
                
                // after creating a main node it shoud have sub node details
                S_node *sub = malloc(sizeof(S_node));
                strcpy(sub->filename, head->f_name);
                sub->sub_link = NULL;
                sub->word_count = 1;

                new_main->sub_link = sub;

                hash_table[index].H_link = new_main;
            }
            else            // if already that index contains any content 
            {
                M_node *temp_main = hash_table[index].H_link;
                while (temp_main->main_link != NULL)       //checks untill last but one node
                {
                    if (strcmp(temp_main->word, word) == 0)
                    {
                        found = 1;
                        break;
                    }
                    else    
                        temp_main = temp_main->main_link;
                }
                // check last node also 
                if (strcmp(temp_main->word, word) == 0)
                {
                    found = 1;
                }

                if (found)           // word already exist update in existed main node
                {
                    S_node *temp_sub = temp_main->sub_link;
                    while (temp_sub->sub_link != NULL)
                    {
                        if (strcmp(temp_sub->filename, head->f_name) == 0)
                        {
                            break;
                        }
                        else
                        {
                            temp_sub = temp_sub->sub_link;
                        }
                    }
                    // check last file name
                    if (strcmp(temp_sub->filename, head->f_name) == 0)
                    {
                        temp_sub->word_count++;
                        count = 1;
                    }
                    if (count == 0)          // file with same name not found
                    {
                        S_node *new_sub = malloc(sizeof(S_node));
                        new_sub->word_count = 1;
                        strcpy(new_sub->filename, head->f_name);
                        new_sub->sub_link = NULL;
                        temp_main->file_count++;
                        temp_sub->sub_link = new_sub;
                    }
                }
                else                        // if word is not found in the existing main nodes
                {                           // create new main node and attach at last
                    M_node *new_main = malloc(sizeof(M_node));
                    strcpy(new_main->word, word);
                    new_main->file_count = 1;
                    new_main->sub_link = NULL;
                    new_main->main_link = NULL;

                    // create sub node of it
                    S_node *sub = malloc(sizeof(S_node));
                    strcpy(sub->filename, head->f_name);
                    sub->sub_link = NULL;
                    sub->word_count = 1;
                    new_main->sub_link = sub;
                    temp_main->main_link = new_main;
                }
            }
        }
        fclose(fp);
        head = head->link;
    }
}