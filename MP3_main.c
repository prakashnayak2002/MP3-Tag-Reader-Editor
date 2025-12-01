#include "mp3_header.h"

int main(int argc, char *argv[])
{
    // If no arguments are passed (only ./a.out)
    if (argc < 2) 
    {
        no_argument();
        return 0;
    }

    // Check for -v option (View MP3 tags)
    if (strcmp(argv[1], "-v") == 0)
    {
        // If -v is passed but file name is missing
        if (argc == 2)
        {
            no_file_name(); 
            return 0;
        }

        // Print viewer header
        printf("\n==========================================================================\n");
        printf("                      MP3 TAG VIEWER  |  ID3 v2.3\n");
        printf("==========================================================================\n");

        // Call view function with filename
        view_mp3(argv[2]);
    }

    // Check for -e option (Edit MP3 tags)
    else if (strcmp(argv[1], "-e") == 0)
    {
        // If required edit arguments are missing
        if (argc < 5)
        {
            only_two_arg();
            return 0;
        }

        // Print editor header
        printf("\n==========================================================================\n");
        printf("                    MP3 TAG READER AND [EDITOR]   |   ID3 v2.3\n");
        printf("==========================================================================\n");

        if((strstr(argv[4],".mp3"))==NULL)
        {
            printf("It is not valid file\n");
            return 0;
        }
        //        tag    filename  content      
        edit_mp3(argv[2], argv[4], argv[3]);
    }

    // Check for --help option
    else if (strcmp(argv[1], "--help") == 0)
    {
        help_mp3();
    }

    // Invalid argument case
    else
    {
        no_argument();
        return 0;
    }

    return 0;
}
