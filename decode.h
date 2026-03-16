#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Structure definitions */
typedef struct DecodeInfo
{
    /* file image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output file */
    char output_fname[100];
    FILE *fptr_output;

    /* Magic string */
    char magic_string[3];

    /* Decoded file extension */
    int extn_size;
    char extn_secret_file[10];

    /* Secret file size */
    int size_secret_file;

} DecodeInfo;

/* Function declarations */

/* read and validate CLA */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* open the files */
Status open_decode_files(DecodeInfo *decInfo);

/* Decoding controller */
Status do_decoding(DecodeInfo *decInfo);

/* Decode the Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode the extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode the extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode the secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode 1 byte from LSBs */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode size from lsb */
Status decode_size_from_lsb(char *image_buffer, int *size);

#endif