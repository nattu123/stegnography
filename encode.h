#ifndef ENCODE_H
#define ENCODE_H

#include "types.h" // Contains user-defined types
#include "common.h" // Contains common macros and definitions

/**
 * @brief Structure to store information required for encoding.
 *
 * This structure holds all the necessary information for the encoding process,
 * including source image details, secret file details, and steganographed image details.
 */
typedef struct
{
    // Source image information
    char *src_image_fname;    // Source image file name
    FILE *fptr_src_img;       // Pointer to the source image file
    uint image_capacity;      // Capacity of the source image in bytes
    uint bits_per_pixel;      // Bits per pixel of the source image
    char image_data[MAX_IMAGE_BUFF_SIZE]; // Buffer to store image data

    // Secret file information
    char *secret_fname;       // Secret file name
    char ext_secret_file[max_file_suffix]; // Extension of the secret file
    FILE *fptr_secret;        // Pointer to the secret file
    uint size_secret_file;    // Size of the secret file in bytes
    char secret_data[MAX_SECRET_BUFF_SIZE]; // Buffer to store secret data

    // Steganographed image information
    char *stego_fname;        // Steganographed image file name
    FILE *fptr_stego;         // Pointer to the steganographed image file

} EncodeInfo;

/**
 * @brief Checks the operation type requested by the user.
 * @param argv Command line arguments.
 * @return The operation type (e_encode, e_decode, or e_unsupported).
 */
OperationType check_operation_type(char **argv);

/**
 * @brief Reads and validates the command line arguments for encoding.
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if arguments are valid, e_failure otherwise.
 */
Status read_and_validate_encode_args(int argc, char **argv, EncodeInfo *encodeinfo);

/**
 * @brief Performs the encoding process.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status do_encoding(EncodeInfo *encodeinfo);

/**
 * @brief Gets the size of the secret file.
 * @param fptr Pointer to the secret file.
 * @return The size of the secret file in bytes.
 */
uint get_secret_file_size(FILE *fptr);

/**
 * @brief Checks if the source image has enough capacity to hold the secret data.
 * @param encInfo Pointer to the EncodeInfo structure.
 * @return e_success if there is enough capacity, e_failure otherwise.
 */
Status check_capacity(EncodeInfo *encInfo);

/**
 * @brief Gets the image size of a BMP file.
 * @param fptr_image Pointer to the BMP image file.
 * @return The size of the image data in bytes.
 */
uint get_image_size_for_bmp(FILE *fptr_image);

/**
 * @brief Copies the BMP header from the source image to the steganographed image.
 * @param fptr_src_image Pointer to the source image file.
 * @param fptr_stego Pointer to the steganographed image file.
 * @return e_success if the header is copied successfully, e_failure otherwise.
 */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego);

/**
 * @brief Encodes the size of the secret file extension into the image.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_secret_file_extn_size(EncodeInfo *encodeinfo);

/**
 * @brief Encodes the secret file extension into the image.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_secret_file_extn(EncodeInfo *encodeinfo);

/**
 * @brief Encodes a magic string to identify the steganographed image.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_magic_string(EncodeInfo *encodeinfo);

/**
 * @brief Encodes a single byte of data into the LSBs of the image data.
 * @param data The byte of data to encode.
 * @param image_buffer The buffer containing the image data.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_byte_to_lsb(char data, char *image_buffer);

/**
 * @brief Encodes the size of the secret file into the image.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_secret_file_size(EncodeInfo *encodeinfo);

/**
 * @brief Encodes the secret file data into the image.
 * @param encode Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status encode_secret_file(EncodeInfo *encode);

/**
 * @brief Copies the remaining image data from the source to the steganographed image.
 * @param encode Pointer to the EncodeInfo structure.
 * @return e_success if copying is successful, e_failure otherwise.
 */
Status copy_remaining_data(EncodeInfo *encode);

#endif