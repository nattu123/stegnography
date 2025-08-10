#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user-defined types
#include "common.h" // Contains common macros and definitions

/**
 * @brief Structure to store information required for decoding.
 *
 * This structure holds all the necessary information for the decoding process,
 * including steganographed image details and output file details.
 */
typedef struct
{
    // Steganographed image information
    char *stego_image_name;   // Steganographed image file name
    FILE *fptr_stego;         // Pointer to the steganographed image file
    char image_data[MAX_IMAGE_BUFF_SIZE]; // Buffer to store image data

    // Output file information
    char *output_file_name;   // Output file name
    FILE *fptr_output;        // Pointer to the output file
    char magic_string[3];     // Buffer to store the decoded magic string
    unsigned int secret_file_ext_size; // Size of the secret file extension
    char secret_file_ext[5];  // Buffer to store the secret file extension
    unsigned int secret_file_size; // Size of the secret file

} DecodeInfo;

/**
 * @brief Reads and validates the command line arguments for decoding.
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if arguments are valid, e_failure otherwise.
 */
Status read_and_validate_decode_args(int argc, char **argv, DecodeInfo *decode);

/**
 * @brief Performs the decoding process.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if decoding is successful, e_failure otherwise.
 */
Status do_decoding(DecodeInfo *decode);

/**
 * @brief Opens the steganographed image file.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if the file is opened successfully, e_failure otherwise.
 */
Status open_stego_file(DecodeInfo *decode);

/**
 * @brief Decodes the magic string from the steganographed image.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if the magic string is decoded and valid, e_failure otherwise.
 */
Status decode_magic_string(DecodeInfo *decode);

/**
 * @brief Decodes a single byte of data from the LSBs of the image data.
 * @param image The buffer containing the image data.
 * @return The decoded byte of data.
 */
unsigned char decode_from_lsb(char *image);

/**
 * @brief Decodes the size of the secret file extension from the image.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if decoding is successful, e_failure otherwise.
 */
Status decode_secret_ext_size(DecodeInfo *decode);

/**
 * @brief Decodes the secret file extension from the image.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if decoding is successful, e_failure otherwise.
 */
Status decode_secret_ext(DecodeInfo *decode);

/**
 * @brief Decodes the size of the secret file from the image.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if decoding is successful, e_failure otherwise.
 */
Status decode_secret_file_size(DecodeInfo *decode);

/**
 * @brief Decodes the secret file data from the image and writes it to the output file.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if decoding is successful, e_failure otherwise.
 */
Status decode_secret_file(DecodeInfo *decode);

/**
 * @brief Opens the output file for writing the decoded data.
 * @param decode Pointer to the DecodeInfo structure.
 * @return e_success if the file is opened successfully, e_failure otherwise.
 */
Status open_output_files(DecodeInfo *decode);

#endif