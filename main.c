#include <stdio.h>
#include <strings.h>
#include <string.h>
#include "mp3.h"

// Main Command Line Interface (CLI) handling
int main(int argc, char *argv[])
{
    if(argc < 3)
    {
        printf("Usage:\n");
        printf("View : %s -v <file.mp3>\n", argv[0]);
        printf("Edit : %s -e -t - Title|-a - Artist|-l - Album|-y - year|-c - comment|-g - Music <new_value> <file.mp3>\n", argv[0]);
        return 1;
    }
    if(strcasecmp(argv[1], "-v") == 0)
    {
        if(!validate_mp3(argv[2])) 
        {
            return 1;
        }
        view_tags(argv[2]);
    }
    else if(strcasecmp(argv[1], "-e") == 0)
    {
        if(argc < 5)
        {
            printf("Error: Missing tag value or filename for edit option!\n");
            return 1;
        }
        char *tag = NULL;
        if (strcasecmp(argv[2], "-t") == 0) 
        {
            tag = "TIT2";
        }
        else if (strcasecmp(argv[2], "-a") == 0) 
        {
            tag = "TPE1";
        }
        else if (strcasecmp(argv[2], "-l") == 0) 
        {
            tag = "TALB";
        }
        else if (strcasecmp(argv[2], "-y") == 0) 
        {
            tag = "TDRC";
        }
        else if (strcasecmp(argv[2], "-c") == 0) 
        {
            tag = "COMM";
        }
        else if (strcasecmp(argv[2], "-g") == 0) 
        {
            tag = "TCON";
        }
        else
        {
            printf("Invalid tag! Use -t -a -l -y -c -g\n");
            return 1;
        }
        if(!validate_mp3(argv[4])) 
        {
            return 1;
        }
        edit_tags(argv[4], tag, argv[3]);
        printf("\nUpdated Details:\n");
        view_tags(argv[4]);
    }
    else
    {
        printf("Invalid option. Use -v to view or -e to edit.\n");
    }
    return 0;
}