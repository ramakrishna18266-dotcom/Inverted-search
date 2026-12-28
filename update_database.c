
#include "inverted.h"

int update_database(M_node *HT[], F_node **head)
{
    char backup_file[30];
    char line[1024];

    printf("Enter the backup file name: ");
    scanf("%29s", backup_file);

    FILE *fptr = fopen(backup_file, "r");

    if(fptr == NULL)
    {
        printf("ERROR: Unable to open backup file\n");
        return FAILURE;
    }

    while(fgets(line, sizeof(line), fptr) != NULL)
    {
        /* Get the first four fields */
        char *token = strtok(line, ";");

        if(token == NULL || strcmp(token, "#") != 0)
            goto invalid;

        token = strtok(NULL, ";");
        if(token == NULL)
            goto invalid;

        int index = atoi(token);

        token = strtok(NULL, ";");
        if(token == NULL)
            goto invalid;

        char word[25];
        if(strlen(token) >= sizeof(word))
            goto invalid;

        strcpy(word, token);

        token = strtok(NULL, ";");
        if(token == NULL)
            goto invalid;

        int file_count = atoi(token);

        if(index < 0 || index >= 27 ||
           get_index(word) != index || file_count <= 0)
            goto invalid;

        /* Create the main node */
        M_node *new_main = malloc(sizeof(M_node));

        if(new_main == NULL)
            goto invalid;

        strcpy(new_main->word, word);
        new_main->file_count = file_count;
        new_main->main_link = NULL;
        new_main->sub_link = NULL;

        S_node *sub_tail = NULL;

        /* Read filename and word_count pairs */
        for(int i = 0; i < file_count; i++)
        {
            token = strtok(NULL, ";");

            if(token == NULL || strlen(token) >= 20)
            {
                free(new_main);
                goto invalid;
            }

            S_node *new_sub = malloc(sizeof(S_node));

            if(new_sub == NULL)
            {
                free(new_main);
                goto invalid;
            }

            strcpy(new_sub->filename, token);

            token = strtok(NULL, ";");

            if(token == NULL || atoi(token) <= 0)
            {
                free(new_sub);
                free(new_main);
                goto invalid;
            }

            new_sub->word_count = atoi(token);
            new_sub->sub_link = NULL;

            if(new_main->sub_link == NULL)
            {
                new_main->sub_link = new_sub;
            }
            else
            {
                sub_tail->sub_link = new_sub;
            }

            sub_tail = new_sub;

            /* Add filename to the file list if it is new */
            if(check_duplicates(*head, new_sub->filename) == SUCCESS)
            {
                if(insert_last(head, new_sub->filename) == FAILURE)
                {
                    free(new_sub);
                    free(new_main);
                    goto invalid;
                }
            }
        }

        /* Reject extra fields */
        if(strtok(NULL, ";") != NULL)
        {
            free(new_main);
            goto invalid;
        }

        /* Insert the main node at its hash index */
        M_node *temp = HT[index];

        if(temp == NULL)
        {
            HT[index] = new_main;
        }
        else
        {
            while(temp->main_link != NULL)
                temp = temp->main_link;

            temp->main_link = new_main;
        }
    }

    fclose(fptr);

    printf("INFO: Database updated successfully\n");
    return SUCCESS;

invalid:
    fclose(fptr);
    printf("ERROR: Invalid backup file format\n");
    return FAILURE;
}
