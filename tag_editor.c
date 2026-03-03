#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"

// Editing tag details 
void edit_tags(const char *filename, const char *tag, const char *new_value)
{
    FILE *fp = fopen(filename, "r+b");
    if(fp == NULL)
    {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }
    unsigned char header[10];
    if(fread(header, 1, 10, fp) != 10) 
    {
        fclose(fp);
        printf("Error: Invalid MP3 header!\n");
        return;
    }
    while(1)
    {
        char frame_id[5] = {0};
        unsigned char size_bytes[4];
        unsigned short flags;
        if(fread(frame_id, 1, 4, fp) != 4) 
        {
            break;
        }
        if(frame_id[0] == 0) 
        {
            break;
        }
        if(fread(size_bytes, 1, 4, fp) != 4) 
        {
            break;
        }
        if(fread(&flags, 1, 2, fp) != 2) 
        {
            break;
        }
        int size = read_size(size_bytes);
        if(size <= 0) 
        {
            break;
        }
        long pos = ftell(fp);
        if(strcmp(frame_id, tag) == 0)
        {
            unsigned char *buffer = (unsigned char*)malloc(size);
            if(!buffer) 
            { 
                fclose(fp); 
                printf("Memory error\n"); 
                return; 
            }
            if(fread(buffer, 1, size, fp) != (size_t)size) 
            { 
                free(buffer);
                break; 
            }
            if(strcmp(frame_id, "COMM") == 0)
            {
                unsigned char encoding = 0;
                char language[3] = {'e','n','g'};
                if(size >= 4) 
                {
                    encoding = buffer[0];
                    language[0] = buffer[1];
                    language[1] = buffer[2];
                    language[2] = buffer[3];
                }
                int desc_end = 4;
                while(desc_end < size && buffer[desc_end] != '\0') 
                {
                    desc_end++;
                }
                if(desc_end >= size) 
                {
                    desc_end = 4;
                }
                int new_comment_len = strlen(new_value);
                int required = 1 + 3 + 1 + new_comment_len;
                if(required > size)
                {
                    printf("Comment too long! (%d > %d)\n", required, size);
                    free(buffer);
                    fclose(fp);
                    return;
                }
                fseek(fp, pos, SEEK_SET);
                fputc(encoding, fp);
                fwrite(language, 1, 3, fp);
                fputc('\0', fp);
                fwrite(new_value, 1, new_comment_len, fp);
                for(int i = required; i < size; i++) 
                {
                    fputc('\0', fp);
                }
                printf("COMM updated successfully to '%s'\n", new_value);
                free(buffer);
                fclose(fp);
                return;
            }
            else
            {
                unsigned char encoding = (size >= 1) ? buffer[0] : 0;
                int new_len = strlen(new_value);
                int required = 1 + new_len;
                if(required > size)
                {
                    printf("New value too long! (%d > %d)\n", required, size);
                    free(buffer);
                    fclose(fp);
                    return;
                }
                fseek(fp, pos, SEEK_SET);
                fputc(encoding, fp);
                fwrite(new_value, 1, new_len, fp);
                for(int i = required; i < size; i++) 
                {
                    fputc('\0', fp);
                }
                printf("%s updated successfully to '%s'\n", frame_id, new_value);
                free(buffer);
                fclose(fp);
                return;
            }
        }
        fseek(fp, size, SEEK_CUR);
    }
    printf("Tag %s not found!\n", tag);
    fclose(fp);
}