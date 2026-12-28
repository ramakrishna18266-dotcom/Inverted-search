
#include "inverted.h"

void display_database(M_node *HT[])
{
    printf("\n");
    printf("Index  Word       File Count  File Name       Word Count\n");

    for(int i = 0; i < 27; i++)
    {
        M_node *main_temp = HT[i];

        while(main_temp != NULL)
        {
            printf("%-6d %-10s %-11d",
                   i,
                   main_temp->word,
                   main_temp->file_count);

            S_node *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                printf(" %-15s %-10d\n",
                       sub_temp->filename,
                       sub_temp->word_count);

                sub_temp = sub_temp->sub_link;

                if(sub_temp != NULL)
                {
                    printf("%-30s", "");
                }
            }

            main_temp = main_temp->main_link;
        }
    }
}
