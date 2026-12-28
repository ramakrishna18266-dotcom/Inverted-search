#include "inverted.h"

int get_index(char *word)
{
    if(word[0] >= 'A' && word[0] <= 'Z')
    {
        return word[0] - 'A';
    }
    else if(word[0] >= 'a' && word[0] <= 'z')
    {
        return word[0] - 'a';
    }
    else{
        return 26;
    }
}

int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->f_name, f_name) ==0)
        {
            return FAILURE;
        }

        temp = temp->link;
    }

    return SUCCESS;
}

int insert_last(F_node **head, char *f_name)
{
    F_node *newnode = malloc(sizeof(F_node));

    if(newnode == NULL)
    {
        return FAILURE;
    }

    strcpy(newnode->f_name, f_name);
    newnode->link = NULL;

    if(*head == NULL)
    {
        *head = newnode;
        return SUCCESS;
    }

    F_node *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = newnode;

    return SUCCESS;
}

void validate_files(char *argv[], F_node **head)
{
    int i=1;
    while(argv[i] != NULL)
    {
        FILE *fptr = fopen(argv[i], "r");

        if(fptr ==NULL)
        {
            printf("ERROR: %s is not available\n", argv[i]);
            i++;
            continue;
        }
        fclose(fptr);

        if(check_duplicates(*head, argv[i]) == SUCCESS)
        {
            if(insert_last(head, argv[i]) == SUCCESS)
            {
                printf("INFO: %s is added to list\n", argv[i]);
            }
            else{
                printf("ERROR: Memory allocation Failed\n");
            }
        }
        else
        {
            printf("INFO: %s is already present\n", argv[i]);
        }
        i++;
    }
}

int print_filename(F_node *head)
{
    if(head == NULL)
    {
        return FAILURE;
    }

    F_node *temp = head;
    while(temp != NULL)
    {
        printf("%s\n", temp->f_name);
        temp = temp->link;

    }

    return SUCCESS;
}