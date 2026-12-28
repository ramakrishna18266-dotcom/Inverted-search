
#include "inverted.h"

int update_flag;
int first_create;

int main(int argc, char *argv[])
{
    F_node *head = NULL;
    M_node *HT[27];

    // Initialize hash table
    for(int i = 0; i < 27; i++)
    {
        HT[i] = NULL;
    }

    // Check command-line arguments
    if(argc < 2)
    {
        printf("----------------------------------------\n");
        printf("INFO: Insufficient arguments\n");
        printf("----------------------------------------\n");
        return 0;
    }

    // Validate input files
    validate_files(argv, &head);

    int option;

    do
    {
        printf("----------------------------------------\n");
        printf("Select the option:\n");
        printf("1: Create database\n");
        printf("2: Display database\n");
        printf("3: Save database\n");
        printf("4: Search word\n");
        printf("5: Update database\n");
        printf("6: Exit\n");
        printf("----------------------------------------\n");

        printf("Enter your option: ");
        scanf("%d", &option);

        switch(option)
        {
            case 1:
                if(first_create == 0)
                {
                    create_database(HT, head);
                    first_create = 1;
                }
                else
                {
                    printf("Cannot create database multiple times\n");
                }
                break;

            case 2:
                if(first_create == 0)
                {
                    printf("Database is not created\n");
                    break;
                }
                display_database(HT);
                break;

            case 3:
                if(first_create == 0)
                {
                    printf("Cannot save database before creation\n");
                    break;
                }
                save_database(HT);
                break;

            case 4:
                if(first_create == 0)
                {
                    printf("Database is not created\n");
                    break;
                }
                search_database(HT);
                break;

            case 5:
                if(first_create == 0)
                {
                    printf("Database is not created\n");
                    break;
                }
                update_database(HT, &head);
                break;

            case 6:
                printf("Exiting...........\n");
                break;

            default:
                printf("Invalid option\n");
        }

    } while(option != 6);

    return 0;
}
