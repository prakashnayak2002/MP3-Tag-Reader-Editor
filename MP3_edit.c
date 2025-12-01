#include "mp3_header.h"

void edit_mp3(char *tag, char *mp3_file_name, char *content)
{
    char edittag[5];

    // Match user tag option with corresponding ID3 frame
    if (strcmp(tag, "-a") == 0)
        strcpy(edittag, "TPE1");       // Artist
    else if (strcmp(tag, "-t") == 0)
        strcpy(edittag, "TIT2");       // Title
    else if (strcmp(tag, "-A") == 0)
        strcpy(edittag, "TALB");       // Album
    else if (strcmp(tag, "-y") == 0)
        strcpy(edittag, "TYER");       // Year
    else if (strcmp(tag, "-C") == 0)
        strcpy(edittag, "TCON");       // Content / Genre
    else if (strcmp(tag, "-c") == 0)
        strcpy(edittag, "COMM");       // Comment
    else
    {
        printf("Invalid tag option!\n");
        return;
    }

    // Create temp file to store edited output
    FILE *tp = fopen("temp.mp3", "w");

    // Open original file
    FILE *fp = fopen(mp3_file_name, "r");
    if (fp == NULL || tp == NULL)
    {
        printf("File not found in the folder!!\n");
        return;
    }

    // Copy the 10-byte ID3 header to temp file
    char id3[10];
    fread(id3, sizeof(id3), 1, fp);
    fwrite(id3, sizeof(id3), 1, tp);

    // Loop through all 6 frames and edit the matching one
    for (int i = 0; i < 6; i++)
    {
        char TAG[5];

        // Read 4-byte frame ID like TIT2, TPE1, etc.
        fread(TAG, sizeof(TAG) - 1, 1, fp);
        TAG[4] = '\0';

        // Write the same frame ID to temp file
        fwrite(TAG, sizeof(TAG) - 1, 1, tp);

        // Check if current frame matches the target frame
        if (strcmp(TAG, edittag) == 0)
        {
            // Calculate new size (content length + null byte)
            int size = strlen(content) + 1;
            int temp_size = size - 1;

            // Convert size to big-endian and write to temp file
            size = convert(size);
            fwrite(&size, sizeof(size), 1, tp);

            // Read old frame size and flags from original file
            char flag[2];
            int og_size;

            fread(&og_size, sizeof(og_size), 1, fp);
            fread(flag, 2, 1, fp);

            // Write the same flag bytes
            fwrite(flag, 2, 1, tp);

            // Write encoding byte and new content
            char null = '\0';
            fwrite(&null, 1, 1, tp);
            fwrite(content, temp_size, 1, tp);

            // Skip old content in original file
            og_size = convert(og_size);
            fseek(fp, og_size, SEEK_CUR);
            break;
        }
        else
        {
            // Copy original frame size and data unchanged
            int size;
            fread(&size, 4, 1, fp);
            fwrite(&size, 4, 1, tp);

            size = convert(size);

            char flag[2];
            fread(flag, 2, 1, fp);
            fwrite(flag, 2, 1, tp);

            char content2[size];
            fread(content2, size, 1, fp);
            fwrite(content2, size, 1, tp);
        }
    }

    // Copy remaining bytes (audio section)
    char buffer[1];
    while (fread(buffer, 1, 1, fp))
    {
        fwrite(buffer, 1, 1, tp);
    }

    // Close files
    fclose(fp);
    fclose(tp);

    // Replace old file with edited file
    remove(mp3_file_name);
    rename("temp.mp3", mp3_file_name);

    printf("File edited successfully.\n");
}
