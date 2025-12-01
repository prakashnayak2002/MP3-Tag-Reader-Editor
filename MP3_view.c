#include "mp3_header.h"

char *frames[6] = {"Title", "Artist", "Album", "Year", "Content", "Comment"};

void view_mp3(char *song)
{
    // Open file in read mode
    FILE *fp = fopen(song, "rb");
    if (fp == NULL)
    {
        printf("==========================================================================\n");
        printf("                          ERROR : File does not exist!\n");
        printf("==========================================================================\n\n");
        return;
    }

    // Read first 3 bytes ("ID3")
    char ID3[4];
    fread(ID3, sizeof(ID3) - 1, 1, fp);
    ID3[3] = '\0';

    // Check ID3 header
    if (strcmp(ID3, "ID3") == 0)
    {
        printf("==========================================================================\n");
        printf("                          MP3 TAG INFORMATION\n");
        printf("==========================================================================\n");
    }
    else
    {
        printf("==========================================================================\n");
        printf("                     ERROR : Not a valid MP3 file!\n");
        printf("==========================================================================\n\n");
        fclose(fp);
        return;
    }

    // Skip remaining header bytes
    fseek(fp, 7, SEEK_CUR);

    // Read 6 frames (Title, Artist, Album, Year, Content, Comment)
    for (int i = 0; i < 6; i++)
    {
        // Read Frame ID (e.g., TIT2)
        char TAG[5];
        fread(TAG, sizeof(TAG) - 1, 1, fp);
        TAG[4] = '\0';

        // Read 4-byte size
        int size;
        fread(&size, sizeof(size), 1, fp);
        size = convert(size);

        // Skip 2 flag bytes + 1 null/encoding byte
        fseek(fp, 3, SEEK_CUR);

        // Read content bytes
        char content[size];
        fread(content, size - 1, 1, fp);
        content[size - 1] = '\0';

        // Print frame name + content
        printf("%-10s : %s\n", frames[i], content);
    }

    printf("==========================================================================\n");

    // Close file
    fclose(fp);
}

int convert(int size)
{
    // Byte swap for endianness conversion
    char *ptr = (char *)&size;

    for (int i = 0; i < sizeof(int) / 2; i++)
    {
        char temp = ptr[i];
        ptr[i] = ptr[sizeof(int) - i - 1];
        ptr[sizeof(int) - i - 1] = temp;
    }

    return size;
}
