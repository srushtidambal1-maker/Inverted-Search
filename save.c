/*
 * Name: srushti
 * Description: Saves the in-memory inverted index to a text backup file.
 * It serializes every word together with its file count and occurrence details.
 * The saved format can later be parsed to reconstruct the complete database.
 * Sample Input: Populated hash table and backup.txt
 * Sample Output: Serialized records written to backup.txt
 */

#include "inverted.h"

/**
 * @brief Serializes all inverted-index records to a backup file.
 * @param hash_table Hash table containing the database to save.
 * @param backup Name of the destination backup file.
 * @return SUCCESS after saving, or FAILURE when the database is empty.
 */
int save_database(hash *hash_table,char *backup)
{
    int count=0;
    for(int i=0;i<27;i++)
    {
        if(hash_table[i].H_link!=NULL)          // content is there in hash table
        {
            count=1;
            break;
        }
    }
    if(count==0)
    {
        printf("There is no content in the database to save!\n");
        return FAILURE;
    }


    FILE *fp=fopen(backup,"w");

    for(int i=0;i<27;i++)
    {
        if(hash_table[i].H_link==NULL)
            continue;
        
        M_node *temp_main=hash_table[i].H_link;
        while(temp_main!=NULL)
        {
            fprintf(fp,"#%d;%s;%d;",i,temp_main->word,temp_main->file_count);

            S_node *temp_sub=temp_main->sub_link;
            for(int j=0;j<temp_main->file_count;j++)
            {
                fprintf(fp,"%s;%d;",temp_sub->filename,temp_sub->word_count);
                temp_sub=temp_sub->sub_link;
            }
            fprintf(fp,"#");
            fprintf(fp,"\n");
            temp_main=temp_main->main_link;
        }
    }
    fclose(fp);
    return SUCCESS;
    
    // clear database after saving in the backupfile
    // int i=0;
    // while(i<27)
    // {
    //     M_node *temp_main=hash_table[i].H_link;
    //     while(temp_main!=NULL)
    //     {
    //         S_node *temp_sub=temp_main->sub_link;
    //         while(temp_sub!=NULL)
    //         {
    //             temp_main->sub_link=temp_sub->sub_link;
    //             free(temp_sub);
    //             temp_sub=temp_main->sub_link;
    //         }
    //         hash_table[i].H_link=temp_main->main_link;
    //         free(temp_main);
    //         temp_main=hash_table[i].H_link;
    //     }
    //     i++;
    // }

}   
