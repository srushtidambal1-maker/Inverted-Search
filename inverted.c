/*
 * Name: srushti
 * Description: Validates input files and manages the filename linked list.
 * It accepts non-empty .txt files and rejects missing or duplicate entries.
 * Helper functions append valid names and display the accepted file list.
 * Sample Input: ./a.out abc.txt text.txt
 * Sample Output: NEW FILES: abc.txt text.txt
 */

#include "inverted.h"
#include<unistd.h>

/**
 * @brief Validates command-line text files and adds valid names to a list.
 * @param argv Null-terminated array of command-line argument strings.
 * @param head Address of the filename-list head pointer.
 * @return SUCCESS when validation completes, or FAILURE if insertion fails.
 */
int validate_files(char *argv[], F_node **head)
{
    //check extension
    char *ptr=NULL;
    for(int i=1;argv[i]!=NULL;i++)
    {
        if(argv[i][0]=='.')
        {
            // printf("%s have no file name\n",argv[i]);
            // printf("------------------------------------\n");
            // fflush(stdout); 
            //sleep(2);
            continue;
        }
        char *ptr=strstr(argv[i],".");
        if(ptr==NULL)
        {
            // printf("%s--> is invalid file name\n",argv[i]);
            // printf("------------------------------------\n");
            // fflush(stdout); 
            //sleep(2);
            continue;
        }
        // else    
        // {
        //     printf("%s has extension %s\n",argv[i],ptr);
        //     fflush(stdout); 
        //     //sleep(2);
        // }
         

        if(strcmp(ptr,".txt")!=0)
        {
            // printf("%s INVALID FILE NAME\n",argv[i]);
            // printf("------------------------------------\n");
            // fflush(stdout);
            //sleep(2);
            continue;
        }
        

        // check file exist or not
        FILE *fp=fopen(argv[i],"r");
        if(fp==NULL)
        {
            printf("%s file not exist\n",argv[i]);
            printf("------------------------------------\n\n");
            // fflush(stdout); 
            //sleep(2);
            continue;
        }
        // printf("%s file exist\n",argv[i]);
        // fflush(stdout);
        //sleep(2);

        // check empty or not
        fseek(fp,0,SEEK_END);
        if(ftell(fp)==0)
        {
            printf("%s file is empty\n",argv[i]);
            printf("------------------------------------\n\n");
            // fflush(stdout); 
           //sleep(2);
            fclose(fp);
            continue;
        }
        // printf("file is not empty\n");
        // fclose(fp);
        // fflush(stdout); 
        //sleep(2);


        //check duplicate or not
        int count=0;
        F_node *temp=*head;
        while(temp!=NULL)
        {
            if(strcmp(temp->f_name,argv[i])==0)         // duplicate is found
            {
                count=1;
                break;
            }  
            temp=temp->link;
        }
        if(count==1)
        {
            printf("Found duplicate file name %s\n",argv[i]);
            printf("\n");
            continue;
        }

        // printf("%s have no duplicates\n",argv[i]);
        // fflush(stdout);
        if(insert_last(head,argv[i])==FAILURE)
        {
            return FAILURE;
        }
        //printf("%s file inserted successfully\n------------------------------------\n",argv[i]);
        printf("\n");
    }
    return SUCCESS;    
}

/**
 * @brief Appends a filename node to the end of the file list.
 * @param head Address of the filename-list head pointer.
 * @param f_name Name of the validated file to append.
 * @return SUCCESS on insertion, or FAILURE if memory allocation fails.
 */
int insert_last(F_node **head, char *f_name)
{
    F_node *new=malloc(sizeof(F_node));
    if(new==NULL)
    {
        printf("File insertioin failed\n");
        return FAILURE;
    }

    strcpy(new->f_name,f_name);
    new->link=NULL;
    if(*head==NULL)         //First file
    {
        *head=new;
        return SUCCESS;
    }

    F_node *temp=*head;
    while(temp->link!=NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;
}

/**
 * @brief Prints every filename stored in the linked list.
 * @param head Head of the filename list to print.
 * @return SUCCESS when names are printed, or FAILURE when the list is empty.
 */
int print_filenames(F_node *head)
{
    if(head==NULL)
    {
        printf("Files list is empty\n");
        return FAILURE;
    }

    
    while(head!=NULL)
    {
        printf("%s\t",head->f_name);
        head=head->link;
    }
    // printf("NULL");
    printf("\n");
    return SUCCESS;
}
