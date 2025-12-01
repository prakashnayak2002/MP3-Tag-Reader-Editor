#include "mp3_header.h"

void help_mp3()
{
    printf("\n==========================================================================\n");
    printf("                       MP3 TAG READER AND EDITOR\n");
    printf("                           VERSION : ID3 v2.3\n");
    printf("==========================================================================\n\n");

    // Usage menu
    printf("USAGE OPTIONS:\n");
    printf("--------------------------------------------------------------------------\n");
    printf("  VIEW  :  ./a.out -v <file_name>\n");
    printf("  HELP  :  ./a.out --help        (Displays this help menu)\n");
    printf("  EDIT  :  ./a.out -e -[a t A y C c] \"tag_content\" <filename>\n");
    printf("--------------------------------------------------------------------------\n\n");

    // Edit tag options
    printf("EDIT TAG OPTIONS:\n");
    printf(".......................................................................... \n");
    printf("  [-a]  →  Modify Artist Name\n");
    printf("  [-t]  →  Modify Song Title\n");
    printf("  [-A]  →  Modify Album Name\n");
    printf("  [-y]  →  Modify Release Year\n");
    printf("  [-C]  →  Modify Content / Genre\n");
    printf("  [-c]  →  Modify Comment\n");
    printf(".......................................................................... \n");

    printf("\n==========================================================================\n");
}

void no_argument()
{
    printf("\n==========================================================================\n");
    printf("                          ERROR : No arguments found!\n");
    printf("==========================================================================\n");

    // Usage reminder
    printf("USAGE OPTIONS:\n");
    printf("--------------------------------------------------------------------------\n");
    printf("  VIEW  :  ./a.out -v <file_name>\n");
    printf("  HELP  :  ./a.out --help\n");
    printf("  EDIT  :  ./a.out -e -[a t A y C c] \"tag_content\" <filename>\n");
    printf("--------------------------------------------------------------------------\n");
    printf("==========================================================================\n");
}

void no_file_name()
{
    printf("\n==========================================================================\n");
    printf("                       ERROR : Missing MP3 File Name!\n");
    printf("==========================================================================\n");

    // Usage reminder for view
    printf("USAGE OPTION:\n");
    printf("--------------------------------------------------------------------------\n");
    printf("  VIEW  :  ./a.out -v <file_name>\n");
    printf("--------------------------------------------------------------------------\n");
    printf("==========================================================================\n");
}

void only_two_arg()
{
    printf("\n==========================================================================\n");
    printf("                       ERROR : Insufficient Arguments!\n");
    printf("==========================================================================\n");

    // Usage reminder for edit
    printf("USAGE OPTION:\n");
    printf("--------------------------------------------------------------------------\n");
    printf("  EDIT  :  ./a.out -e -[a t A y C c] \"tag_content\" <filename>\n");
    printf("--------------------------------------------------------------------------\n\n");

    // Tag options
    printf("EDIT TAG OPTIONS:\n");
    printf(".......................................................................... \n");
    printf("  [-a]  →  Modify Artist Name\n");
    printf("  [-t]  →  Modify Song Title\n");
    printf("  [-A]  →  Modify Album Name\n");
    printf("  [-y]  →  Modify Release Year\n");
    printf("  [-C]  →  Modify Content / Genre\n");
    printf("  [-c]  →  Modify Comment\n");
    printf(".......................................................................... \n");

    printf("==========================================================================\n");
}
