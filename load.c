/*
 * Name: srushti
 * Description: Loads a previously saved inverted index from a backup file.
 * It reconstructs main word nodes and their associated filename subnodes.
 * It also validates backup filenames and creates them when they are absent.
 * Sample Input: backup.txt containing serialized database records
 * Sample Output: Content Loaded Successfully
 */

#include"inverted.h"

/**
 * @brief Reconstructs the hash-table database from a backup file.
 * @param hash_table Hash table that receives the loaded records.
 * @param str Name of the backup file to read.
 */
void load_content(hash *hash_table,char *str)
{
    //check the existing content of the hash table
    // for(int i=0;i<27;i++)
    // {
    //     if(hash_table[i].H_link!=NULL)
    //     {
    //         char ch;
    //         __fpurge(stdin);
    //         printf("There is a content in the buffer! DO YOU WANT TO SAVE IT? [y/n]: ");
    //         scanf("%c",&ch);
    //         if(ch=='y' || ch=='Y')
    //         {
    //             char store[100];
        
    //             while(1)
    //             {
    //                 printf("Enter the backup file name you want to save in: ");
    //                 __fpurge(stdin);
    //                 scanf("%[^\n]",store);
    //                 if(validate_backup(store))
    //                 {
    //                     save_database(hash_table,store);
    //                     break;
    //                 }
    //             }
    //             break;
    //         }
    //         else if(ch=='n' || ch=='N')
    //         {
    //             break;
    //         }
    //     }
    // }
    
    char word[30],file_name[30];
    int file_count,index,word_count;

    FILE *fp=fopen(str,"r");
    if(fp==NULL)
    {
        printf("Reading backup file failed\n");
        return;
    }

    M_node *last_main[27];
    bzero(last_main,sizeof(last_main));
    while(fscanf(fp,"#%d;%[^;];%d;",&index,word,&file_count)==3)
    {
        //printf("index---> %d word--->%s file count---> %d",index,word,file_count);
        M_node *new_main=malloc(sizeof(M_node));
        strcpy(new_main->word,word);
        new_main->file_count=file_count;
        new_main->main_link=NULL;
        new_main->sub_link=NULL;

        S_node *last_sub=NULL;              // create subnodes of that main node
        for(int i=0;i<file_count;i++)
        {
            fscanf(fp,"%[^;];%d;",file_name,&word_count);
            //printf("filename--->%s word count--->%d",file_name,word_count);
            S_node *new_sub=malloc(sizeof(S_node));
            strcpy(new_sub->filename,file_name);
            new_sub->word_count=word_count;
            new_sub->sub_link=NULL;

            
            if(last_sub==NULL)
            {
                new_main->sub_link=new_sub;
                last_sub=new_sub;
                continue;                           // continues reading nextsublink details
            }
            last_sub->sub_link=new_sub;
            last_sub=new_sub;
        }
        //printf("\n");
        fscanf(fp,"# ");        // nullifies # and \n in the end of line
        if(hash_table[index].H_link==NULL)      // if index is empty
        {
            hash_table[index].H_link=new_main;
            last_main[index]=new_main;
            continue;
        }
        last_main[index]->main_link=new_main;
        last_main[index]=new_main;
    }

    printf("Content Loaded Successfully\n");

    // display data base 
    // display_database(hash_table);
}

/**
 * @brief Checks that a backup name is a valid .txt file and opens or creates it.
 * @param str Backup filename supplied by the user.
 * @return 1 for a valid backup filename, otherwise 0.
 */
int validate_backup(char *str)
{
    if(str[0]=='.')
    {
        printf("INVALID BACKUP FILE\n");
        return 0;
    }
    char *ptr=strstr(str,".");
    if(ptr==NULL)
    {
        printf("INVALID BACKUP FILE\n");
        return 0;
    }
    if(strcmp(ptr,".txt"))
    {
        printf("INVALID BACKUP FILE\n");
        return 0;
    }

    // if exist or not
    FILE *fp=fopen(str,"r");
    if(fp==NULL)        //if dont exist create new backup file
    {
        fp=fopen(str,"w+");
        return 1;
    }
    else{
        fp=fopen(str,"r+");
        return 1;
    }
}
