#ifndef INVERTED_H
#define INVERTED_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<ctype.h>
#include<stdio_ext.h>


#define SUCCESS		1
#define FAILURE		0

typedef struct file
{
    char f_name[20];
    struct file *link;
}F_node;

typedef struct Sub
{
    int word_count;
    char filename[20];
    struct Sub *sub_link;
}S_node;

typedef struct Main
{
    char word[25];
    int file_count;
    S_node *sub_link;
    struct Main *main_link;
}M_node;

typedef struct Hashtable
{
    int index;
    M_node *H_link;
}hash;

void create_database(hash *HT, F_node *head);
void display_database(hash *HT);
void search_database(hash *HT);
int save_database(hash *HT,char *);
int update_database(hash *HT,F_node *head);

int validate_files(char *argv[], F_node **head);
int insert_last(F_node **head, char *f_name);
int print_filenames(F_node *head);
void load_content(hash *hash_table,char *str);
int validate_backup(char *str);
void exit_operation();


#endif
