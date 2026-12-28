
#include "inverted.h"

/* Insert one word into the database */
static int insert_word(M_node *HT[], char *word, char *filename)
{
    int index = get_index(word);

    M_node *temp = HT[index];

    /* Search for the word in the main node list */
    while(temp != NULL)
    {
        if(strcmp(temp->word, word) == 0)
        {
            S_node *sub_temp = temp->sub_link;

            /* Check whether this file already exists */
            while(sub_temp != NULL)
            {
                if(strcmp(sub_temp->filename, filename) == 0)
                {
                    sub_temp->word_count++;
                    return SUCCESS;
                }

                sub_temp = sub_temp->sub_link;
            }

            /* Word exists, but this is a new file */
            S_node *new_sub = malloc(sizeof(S_node));

            if(new_sub == NULL)
                return FAILURE;

            strcpy(new_sub->filename, filename);
            new_sub->word_count = 1;
            new_sub->sub_link = NULL;

            sub_temp = temp->sub_link;

            while(sub_temp->sub_link != NULL)
            {
                sub_temp = sub_temp->sub_link;
            }

            sub_temp->sub_link = new_sub;
            temp->file_count++;

            return SUCCESS;
        }

        temp = temp->main_link;
    }

    /* Word does not exist: create a new main node */
    M_node *new_main = malloc(sizeof(M_node));

    if(new_main == NULL)
        return FAILURE;

    S_node *new_sub = malloc(sizeof(S_node));

    if(new_sub == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->main_link = NULL;
    new_main->sub_link = new_sub;

    strcpy(new_sub->filename, filename);
    new_sub->word_count = 1;
    new_sub->sub_link = NULL;

    /* Insert the main node at the end of the hash index list */
    if(HT[index] == NULL)
    {
        HT[index] = new_main;
    }
    else
    {
        temp = HT[index];

        while(temp->main_link != NULL)
        {
            temp = temp->main_link;
        }

        temp->main_link = new_main;
    }

    return SUCCESS;
}


/* Create the complete database */
void create_database(M_node *HT[], F_node *head)
{
    F_node *file_temp = head;
    char word[25];

    while(file_temp != NULL)
    {
        FILE *fptr = fopen(file_temp->f_name, "r");

        if(fptr == NULL)
        {
            printf("ERROR: Unable to open %s\n", file_temp->f_name);
            file_temp = file_temp->link;
            continue;
        }

        while(fscanf(fptr, "%24s", word) == 1)
        {
            if(insert_word(HT, word, file_temp->f_name) == FAILURE)
            {
                printf("ERROR: Memory allocation failed\n");
                fclose(fptr);
                return;
            }
        }

        fclose(fptr);

        file_temp = file_temp->link;
    }

    printf("INFO: Database created successfully\n");
}
