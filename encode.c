/**
 * @file encode.c
 * @brief This file contains the implementation of the encoding functions
 * for the LSB steganography program.
 */
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

/**
 * @brief Checks the operation type based on command line arguments.
 * @param argv Array of command line arguments.
 * @return The type of operation (e_encode, e_decode, or e_unsupported).
 */
OperationType check_operation_type(char **argv)
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

/**
 * @brief Gets the size of a file.
 * @param fptr Pointer to the file.
 * @return The size of the file in bytes.
 */
uint get_secret_file_size(FILE *fptr)
{
    uint size;
    fseek(fptr, 0, SEEK_END);
    size = ftell(fptr);
    rewind(fptr);
    return size;
}

/**
 * @brief Opens the source, secret, and steganographed image files.
 * @param encinfo Pointer to the EncodeInfo structure.
 * @return e_success if files are opened successfully, e_failure otherwise.
 */
Status open_encode_file(EncodeInfo *encinfo)
{
    static int opencount = 0;
    if (opencount == 0)
    {
        opencount++;

        // Open source image file
        encinfo->fptr_src_img = fopen(encinfo->src_image_fname, "rb");
        if (encinfo->fptr_src_img == NULL)
        {
            perror("fopen");
            fprintf(stderr, "error unable to open file %s\n", encinfo->src_image_fname);
            return e_failure;
        }
        else
        {
            printf("INFO: Opened the file %s\n", encinfo->src_image_fname);
        }

        // Open secret file
        encinfo->fptr_secret = fopen(encinfo->secret_fname, "rb");
        if (encinfo->fptr_secret == NULL)
        {
            perror("fopen");
            fprintf(stderr, "error unable to open file %s\n", encinfo->secret_fname);
            return e_failure;
        }
        else
        {
            printf("INFO: Opened the file %s\n", encinfo->secret_fname);
        }
    }
    else
    {
        // Open steganographed image file
        encinfo->fptr_stego = fopen(encinfo->stego_fname, "wb");
        if (encinfo->fptr_stego == NULL)
        {
            perror("fopen : ");
            fprintf(stderr, "cannot open file %s\n", encinfo->stego_fname);
            return e_failure;
        }
        else
        {
            printf("INFO: Opened the file %s\n", encinfo->stego_fname);
        }
    }
    return e_success;
}

/**
 * @brief Reads and validates the command line arguments for encoding.
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if arguments are valid, e_failure otherwise.
 */
Status read_and_validate_encode_args(int argc, char **argv, EncodeInfo *encodeinfo)
{
    if (argc < 4)
    {
        printf("./lsb_steg: Encoding: ./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    // Validate source image file
    if (strstr(argv[2], ".") && strcmp(strstr(argv[2], "."), ".bmp") == 0)
    {
        encodeinfo->src_image_fname = argv[2];
    }
    else
    {
        printf("\nsource image should be in .bmp format\n");
        return e_failure;
    }

    // Get secret file name and extension
    char *p = strstr(argv[3], ".");
    if (p)
        strcpy(encodeinfo->ext_secret_file, p);
    encodeinfo->secret_fname = argv[3];

    // Validate secret file extension
    char str[3][5] = {".txt", ".c", ".sh"};
    int flag = 0;
    for (int i = 0; i < 3; i++)
    {
        if (strcmp(encodeinfo->ext_secret_file, str[i]) == 0)
            flag++;
    }
    if (!flag)
    {
        printf("not a valid extension ");
        return e_failure;
    }

    // Validate output image file
    if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".") && strcmp(strstr(argv[4], "."), ".bmp") == 0)
        {
            encodeinfo->stego_fname = argv[4];
        }
        else
        {
            printf("\n Output image should be in .bmp format\n");
            return e_failure;
        }
    }
    else
    {
        printf("INFO: Output file not mentioned. Creating steged_img.bmp as default\n");
        encodeinfo->stego_fname = "steged_img.bmp";
    }
    return e_success;
}

/**
 * @brief Main function to perform the encoding process.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success if encoding is successful, e_failure otherwise.
 */
Status do_encoding(EncodeInfo *encodeinfo)
{
    printf("INFO: Opening input file \n");
    if (open_encode_file(encodeinfo) == e_success)
    {
        printf("\n## Encoding started ##\n");
        printf("INFO: Getting the file size of secret file \n");
        encodeinfo->size_secret_file = get_secret_file_size(encodeinfo->fptr_secret);
        if (encodeinfo->size_secret_file)
        {
            printf("INFO : File not empty \n");
            printf("INFO : Checking for capacity of %s, to handle %s\n", encodeinfo->src_image_fname, encodeinfo->secret_fname);
            encodeinfo->image_capacity = get_image_size_for_bmp(encodeinfo->fptr_src_img);
            if (check_capacity(encodeinfo) == e_success)
            {
                printf("INFO: Capacity of %s is enough to store %s\n", encodeinfo->src_image_fname, encodeinfo->secret_fname);
                printf("INFO: Opening output file  \n");
                if (open_encode_file(encodeinfo) == e_failure)
                {
                    fprintf(stderr, "Error in opening output file \n");
                    return e_failure;
                }

                // Copying image header
                printf("INFO : copying image header \n");
                if (copy_bmp_header(encodeinfo->fptr_src_img, encodeinfo->fptr_stego))
                {
                    printf("INFO : COPIED BMP HEADDER \n");
                    printf("INFO : Encoding Magic string\n");
                    if (encode_magic_string(encodeinfo) == e_success)
                    {
                        printf("INFO : Magic string encoded \n");
                        printf("INFO : Encoding secret file extension \n");
                        if (encode_secret_file_extn_size(encodeinfo) == e_success)
                        {
                            printf("INFO: Secret file extension size encoded\n");
                            printf("INFO: Encoding secret file extension \n");
                            if (encode_secret_file_extn(encodeinfo) == e_success)
                            {
                                printf("INFO: Encoded secret file extension \n");
                                printf("INFO: Encoding secret file size \n");
                                if (encode_secret_file_size(encodeinfo) == e_success)
                                {
                                    printf("INFO: Encoded secret file size\n");
                                    printf("INFO: Encoding secret file \n");
                                    if (encode_secret_file(encodeinfo) == e_success)
                                    {
                                        printf("INFO: Encoded secret file \n");
                                        printf("INFO: Copying remaining data \n");
                                        if (copy_remaining_data(encodeinfo) == e_success)
                                        {
                                            printf("INFO: Copied remaining data \n");
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return e_success;
}

/**
 * @brief Checks if the image has enough capacity to hide the secret file.
 * @param encInfo Pointer to the EncodeInfo structure.
 * @return e_success if capacity is sufficient, e_failure otherwise.
 */
Status check_capacity(EncodeInfo *encInfo)
{
    // The total capacity needed is the size of all metadata plus the secret file itself.
    // Each piece of metadata (magic string, extension size, extension, file size) and each byte of the secret file
    // requires 8 bytes of image data to be encoded.
    if (encInfo->image_capacity > (14 + encInfo->size_secret_file) * 8)
    {
        return e_success;
    }
    return e_failure;
}

/**
 * @brief Gets the size of the image data in a BMP file.
 * @param fptr_image Pointer to the BMP image file.
 * @return The size of the image data in bytes.
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to the 18th byte of the BMP header to read the width and height.
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (4 bytes).
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (4 bytes).
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Rewind the file pointer to the beginning of the file.
    rewind(fptr_image);

    // Return the total number of bytes in the image data (width * height * 3 bytes per pixel).
    return width * height * 3;
}

/**
 * @brief Copies the 54-byte BMP header from the source image to the steganographed image.
 * @param fptr_src_image Pointer to the source image file.
 * @param fptr_stego Pointer to the steganographed image file.
 * @return e_success.
 */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego)
{
    char buffer[54];
    fread(buffer, 1, 54, fptr_src_image);
    fwrite(buffer, 1, 54, fptr_stego);
    return e_success;
}

/**
 * @brief Encodes the magic string into the LSBs of the image data.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status encode_magic_string(EncodeInfo *encodeinfo)
{
    for (int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        fread(encodeinfo->image_data, 1, MAX_IMAGE_BUFF_SIZE, encodeinfo->fptr_src_img);
        encodeinfo->secret_data[0] = *(MAGIC_STRING + i);
        if (encode_byte_to_lsb(encodeinfo->secret_data[0], encodeinfo->image_data) == e_success)
        {
            fwrite(encodeinfo->image_data, 1, MAX_IMAGE_BUFF_SIZE, encodeinfo->fptr_stego);
        }
    }
    return e_success;
}

/**
 * @brief Encodes the size of the secret file extension into the LSBs of the image data.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status encode_secret_file_extn_size(EncodeInfo *encodeinfo)
{
    uint mask = 0x80000000;
    uint len;
    for (len = 0; (len < max_file_suffix) && (encodeinfo->ext_secret_file[len] != '\0'); len++);

    char ch[1];
    for (int i = 0; i < MAX_IMAGE_BUFF_SIZE * sizeof(int); i++)
    {
        fread(ch, sizeof(char), 1, encodeinfo->fptr_src_img);
        if (mask & len)
        {
            ch[0] = ch[0] | 0x01;
        }
        else
        {
            ch[0] = ch[0] & (~(0x01));
        }
        fwrite(ch, sizeof(char), 1, encodeinfo->fptr_stego);
        mask >>= 1;
    }
    return e_success;
}

/**
 * @brief Encodes the size of the secret file into the LSBs of the image data.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status encode_secret_file_size(EncodeInfo *encodeinfo)
{
    uint mask = 0x80000000;
    char ch[1];
    for (int i = 0; i < MAX_IMAGE_BUFF_SIZE * sizeof(int); i++)
    {
        fread(ch, sizeof(char), 1, encodeinfo->fptr_src_img);
        if (mask & encodeinfo->size_secret_file)
        {
            ch[0] = ch[0] | (0x01);
        }
        else
        {
            ch[0] = ch[0] & (~(0x01));
        }
        fwrite(ch, sizeof(char), 1, encodeinfo->fptr_stego);
        mask >>= 1;
    }
    return e_success;
}

/**
 * @brief Encodes the secret file extension into the LSBs of the image data.
 * @param encodeinfo Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status encode_secret_file_extn(EncodeInfo *encodeinfo)
{
    uint len;
    for (len = 0; (len < max_file_suffix) && (encodeinfo->ext_secret_file[len] != '\0'); len++);

    for (int i = 0; i < len; i++)
    {
        fread(encodeinfo->image_data, sizeof(char), MAX_IMAGE_BUFF_SIZE, encodeinfo->fptr_src_img);
        if (ferror(encodeinfo->fptr_src_img))
        {
            printf(" error \n");
        }

        if (encode_byte_to_lsb(encodeinfo->ext_secret_file[i], encodeinfo->image_data) == e_success)
        {
            fwrite(encodeinfo->image_data, 1, MAX_IMAGE_BUFF_SIZE, encodeinfo->fptr_stego);
        }
    }
    return e_success;
}

/**
 * @brief Encodes a single byte of data into the LSBs of an 8-byte image buffer.
 * @param data The byte to encode.
 * @param image_buffer The 8-byte image buffer.
 * @return e_success.
 */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned char mask = 0x80;
    for (int i = 0; i < MAX_IMAGE_BUFF_SIZE; i++)
    {
        if (data & mask)
        {
            image_buffer[i] = image_buffer[i] | 0x01;
        }
        else
        {
            image_buffer[i] = image_buffer[i] & (~0x01);
        }
        mask >>= 1;
    }
    return e_success;
}

/**
 * @brief Encodes the entire secret file into the LSBs of the image data.
 * @param encode Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status encode_secret_file(EncodeInfo *encode)
{
    char ch;
    for (int i = 0; i < encode->size_secret_file; i++)
    {
        ch = fgetc(encode->fptr_secret);
        fread(encode->image_data, sizeof(char), MAX_IMAGE_BUFF_SIZE, encode->fptr_src_img);
        encode_byte_to_lsb(ch, encode->image_data);
        fwrite(encode->image_data, sizeof(char), MAX_IMAGE_BUFF_SIZE, encode->fptr_stego);
    }
    return e_success;
}

/**
 * @brief Copies the remaining data from the source image to the steganographed image after encoding.
 * @param encode Pointer to the EncodeInfo structure.
 * @return e_success.
 */
Status copy_remaining_data(EncodeInfo *encode)
{
    char ch[1];
    while (fread(ch, sizeof(char), MAX_SECRET_BUFF_SIZE, encode->fptr_src_img) > 0)
    {
        fwrite(ch, sizeof(char), MAX_SECRET_BUFF_SIZE, encode->fptr_stego);
    }
    return e_success;
}