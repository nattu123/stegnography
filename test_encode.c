/**
 * @file test_encode.c
 * @brief This file contains the main function for the LSB steganography program.
 * It handles the command line arguments and calls the appropriate functions for
 * encoding or decoding.
 */
#include <stdio.h>
#include "types.h"
#include "encode.h"
#include "decode.h"

/**
 * @brief The main function of the program.
 *
 * This function parses the command line arguments to determine whether to perform
 * an encoding or decoding operation. It then calls the appropriate functions
 * to carry out the requested operation.
 *
 * @param argc The number of command line arguments.
 * @param argv An array of strings containing the command line arguments.
 * @return 0 on success, 1 on failure.
 */
int main(int argc, char **argv)
{
    if (argc <= 5)
    {
        // If no arguments are provided, print the usage information.
        if (argc == 1)
        {
            printf("./lsb_steg: Encoding: ./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
            printf("./lsb_steg: Decoding: ./lsb_steg -d <.bmp file> [output file]\n");
            return e_failure;
        }

        // Check the operation type requested by the user.
        if (check_operation_type(argv) == e_encode)
        {
            EncodeInfo encodeinfo;
            // Read and validate the encoding arguments.
            if (read_and_validate_encode_args(argc, argv, &encodeinfo) == e_success)
            {
                // Perform the encoding.
                if (do_encoding(&encodeinfo) == e_failure)
                {
                    fprintf(stderr, "Error in Encoding\n");
                    return 1;
                }
                // Close the files.
                fclose(encodeinfo.fptr_src_img);
                fclose(encodeinfo.fptr_secret);
                fclose(encodeinfo.fptr_stego);
                printf("## Encoding completed ##\n");
            }
            else
            {
                fprintf(stderr, "Failed in validation of encode args\n");
                return e_failure;
            }
        }
        else if (check_operation_type(argv) == e_decode)
        {
            DecodeInfo decode;
            // Read and validate the decoding arguments.
            if (read_and_validate_decode_args(argc, argv, &decode) == e_success)
            {
                printf("Validation of decode args succesfull \n");
                // Perform the decoding.
                if (do_decoding(&decode) == e_success)
                {
                    printf("decoding finished output is stroed in %s\n", decode.output_file_name);
                }
            }
        }
        else
        {
            // If the operation is not supported, print an error message.
            printf("\n --------Invalid option--------- \n ");
            return 1;
        }
    }
}