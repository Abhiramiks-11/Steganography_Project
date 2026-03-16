#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    //1:- validate the option if it is encoding or decoding(-e or -d)
    if(check_operation_type(argv) == e_encode)
    {
        EncodeInfo encInfo;
        printf("INFO: Encoding operation selected.\n");

    //2:- Read and validate the input arguments - CLA
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("INFO: Command line arguments validated successfully.\n");
            if (do_encoding(&encInfo) == e_success)
            {
                printf("SUCCESS: Encoding completed successfully.\n");
            }
        }
        else
        {
            printf("ERROR: Encoding process failed.\n");
        }
    }
    else if(check_operation_type(argv) == e_decode)
    {
        DecodeInfo decInfo;
        printf("INFO: Decoding operation selected.\n");

    //3.read and validate decode arguments
        if(read_and_validate_decode_args(argv, &decInfo) == d_success)
        {
            printf("INFO: Command line arguments validated successfully.\n");
            if (do_decoding(&decInfo) == d_success)
            {
                printf("SUCCESS: Decoding completed successfully.\n");
            }
        }
        else 
        {
            printf("ERROR: Failed to read or validate decoding arguments.\n");
        }
    }
    else
    {
        printf("ERROR: Invalid operation selected.\n");
        printf("========================================================\n");
        printf("Usage Instructions:\n");
        printf("Encoding : ./a.out -e <input.bmp> <secret.txt> <stego.bmp>\n");
        printf("Decoding : ./a.out -d <stego.bmp> <output.txt>\n");
        printf("========================================================\n");
    }

    return 0;
}
OperationType check_operation_type(char *argv[])
{
    //./a.out -e beautiful.bmp secret.txt stego.bmp
    if (argv[1] != NULL && strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (argv[1] != NULL && strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}