#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"    
#include "types.h"

//open decode the file 
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Failed to open the file %s\n", decInfo->stego_image_fname);
        return d_failure;
    }
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if(decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Failed to open the file %s\n", decInfo->output_fname);
        return d_failure;
    }
    return d_success;
}/*read and validate CLA*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2] != NULL && strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else 
    {
        return d_failure;
    }
    if(argv[3] != NULL)
    {
        strcpy(decInfo->output_fname , argv[3]);
    }
    else 
    {
        strcpy(decInfo->output_fname , "decode");
    }
    return d_success;
}
/*decode 1byte */
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    unsigned char ch = 0;
    for(int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 0x01);
    }
    *data = ch;
    return d_success;
}
/* decode size from lsb*/
Status decode_size_from_lsb(char *image_buffer, int *size)
{
    int val = 0;
    for(int i = 0; i < 32; i++)
    {
        val = (val << 1) | (image_buffer[i] & 1);
    }
    *size = val;
    return d_success;
}
// decode magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    for(int i = 0; i < 2; i++)
    {
        fread(image_buffer, sizeof(char), 8, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&ch, image_buffer);
        decInfo->magic_string[i] = ch;
    }
    decInfo->magic_string[2] = '\0';
    if(strcmp(decInfo->magic_string, MAGIC_STRING) == 0)
    {
        printf("INFO: Magic string verified successfully.\n");
        return d_success;
    }
    else
    {
        printf("ERROR: Magic string verification failed.\n");
        return d_failure;
    }
}
// decode secret file extn 
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    unsigned char mask;
    char ch;

    for(int i = 0; i < decInfo->extn_size; i++)
    {
        fread(image_buffer, sizeof(char), 8, decInfo->fptr_stego_image);
        ch = 0; mask = 1 << 7;
        for(int j = 0; j < 8; j++)
        {
            if(image_buffer[j] & 1)
            {
                ch |= mask;
            }
            mask = mask >> 1;
        }
        decInfo->extn_secret_file[i] = ch;
    }
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';
    strcat(decInfo->output_fname, decInfo->extn_secret_file);
    
    fclose(decInfo->fptr_output);
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if(decInfo->fptr_output == NULL)
    {
        printf("ERROR: Unable to open the output file.\n");
        return d_failure;
    }
    return d_success;
}
//decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    unsigned int mask = 1 << 31;
    decInfo->extn_size = 0;
    fread(image_buffer, sizeof(char), 32, decInfo->fptr_stego_image);
    for(int i = 0; i < 32; i++)
    {
        if(image_buffer[i] & 1)
        {
            decInfo->extn_size |= mask;
        }
        mask = mask >> 1;
    }
    return d_success;
}
//decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    decInfo->size_secret_file = 0;
    fread(image_buffer, sizeof(char), 32, decInfo->fptr_stego_image);
    for(int i = 0; i < 32; i++)
    {
        decInfo->size_secret_file <<= 1;
        if(image_buffer[i] & 1)
        {
            decInfo->size_secret_file |= 1;
        }
    }
    return d_success;
}
//decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;
    unsigned char mask;
    for(int i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
        ch = 0;
        mask = 1 << 7;
        for(int j = 0; j < 8; j++)
        {
            if(image_buffer[j] & 1)
            {
                ch |= mask;
            }
            mask = mask >> 1;
        }
        fwrite(&ch, sizeof(char), 1, decInfo->fptr_output);
    }
    return d_success;
}
// main decoding 
Status do_decoding(DecodeInfo *decInfo)
{
    /* Open stego and output files */
    if (open_decode_files(decInfo) != d_success)
    {
        printf("ERROR: Unable to open required files.\n");
        return d_failure;
    }
    printf("INFO: Input and output files opened successfully.\n");
    printf("INFO: Decoding process started.\n");
    /* Decode magic string (it already does fseek inside) */
    if (decode_magic_string(decInfo) != d_success)
    {
        printf("ERROR: Magic string mismatch detected.\n");
        return d_failure;
    }
    /* Decode extension size */
    if (decode_secret_file_extn_size(decInfo) != d_success)
    {
        printf("ERROR: Failed to decode secret file extension size.\n");
        return d_failure;
    }
    printf("INFO: Secret file extension size decoded successfully.\n");
    /* Decode extension */
    if (decode_secret_file_extn(decInfo) != d_success)
    {
        printf("ERROR: Failed to decode secret file extension.\n");
        return d_failure;
    }
    printf("INFO: Secret file extension decoded successfully.\n");
    /* Decode secret file size */
    if (decode_secret_file_size(decInfo) != d_success)
    {
        printf("ERROR: Failed to decode secret file size.\n");
        return d_failure;
    }
    printf("INFO: Secret file size decoded successfully.\n");
    /* Decode secret file data */
    if (decode_secret_file_data(decInfo) != d_success)
    {
        printf("ERROR: Failed to decode secret file data.\n");
        return d_failure;
    }
    printf("INFO: Secret file data decoded successfully.\n");
    printf("SUCCESS: Decoding completed successfully.\n");
    /* Close files */
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);
    return d_success;
}