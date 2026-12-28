
#include "inverted.h"

void save_database(M_node *HT[])
{
    char backup_file[30];

    printf("Enter the backup file name: ");
    scanf("%29s", backup_file);

    FILE *fptr = fopen(backup_file, "w");

    if(fptr == NULL)
    {
        printf("ERROR: Unable to create backup file\n");
        return;
    }

    for(int i = 0; i < 27; i++)
    {
        M_node *main_temp = HT[i];

        while(main_temp != NULL)
        {
            fprintf(fptr, "#;%d;%s;%d",
                    i,
                    main_temp->word,
                    main_temp->file_count);

            S_node *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                fprintf(fptr, ";%s;%d",
                        sub_temp->filename,
                        sub_temp->word_count);

                sub_temp = sub_temp->sub_link;
            }

            fprintf(fptr, "\n");

            main_temp = main_temp->main_link;
        }
    }

    fclose(fptr);

    printf("INFO: Database saved successfully\n");
}
