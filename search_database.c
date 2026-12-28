
#include "inverted.h"

void search_database(M_node *HT[])
{
    char word[25];

    printf("Enter the word to search: ");
    scanf("%24s", word);

    int index = get_index(word);

    M_node *main_temp = HT[index];

    /* Search for the word */
    while(main_temp != NULL)
    {
        if(strcmp(main_temp->word, word) == 0)
        {
            printf("Word %s is present in %d file(s)\n",
                   word, main_temp->file_count);

            S_node *sub_temp = main_temp->sub_link;

            /* Display file details */
            while(sub_temp != NULL)
            {
                printf("In file %s : %d time(s)\n",
                       sub_temp->filename,
                       sub_temp->word_count);

                sub_temp = sub_temp->sub_link;
            }

            return;
        }

        main_temp = main_temp->main_link;
    }

    printf("Word %s is not present in the database\n", word);
}
