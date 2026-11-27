/*
 * Name: srushti
 * Description: Displays the current inverted-index database as a table.
 * It visits every populated hash bucket and each word stored in that bucket.
 * For every word, it prints all filenames and their occurrence counts.
 * Sample Input: A populated hash table containing the word "hello"
 * Sample Output: Index, hello, file count, filename, and word count
 */

#include "inverted.h"

/**
 * @brief Prints all populated database entries in tabular form.
 * @param hash_table Hash table whose word and file records are displayed.
 */
void display_database(hash *hash_table)
{
    printf("|------------------------------------------------------------------|\n");
    printf("|%-10s %-10s %-15s %-15s %-10s|\n","INDEX","WORD","FILE COUNT","FILE NAME","WORD COUNT  ");
    printf("|------------------------------------------------------------------|\n");
    
    for(int i=0;i<27;i++)
    {
        if(hash_table[i].H_link==NULL)
            continue;
        
        M_node *temp_main=hash_table[i].H_link;
        while(temp_main!=NULL)
        {
            printf("|%-10d %-10s %-15d ",i,temp_main->word,temp_main->file_count);

            S_node *temp_sub=temp_main->sub_link;
            int count=0;
            for(int j=0;j<temp_main->file_count;j++)
            {
                if(count)
                {
                    printf("|%38s"," ");
                }
                printf(" %-15s %-10d |\n",temp_sub->filename,temp_sub->word_count);
                count=1;
                temp_sub=temp_sub->sub_link;
            }
            printf("|------------------------------------------------------------------|\n");
            temp_main=temp_main->main_link;
        }
    }
}
