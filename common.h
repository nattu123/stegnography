#ifndef COMMON_H
#define COMMON_H

/**
 * @file common.h
 * @brief This file contains common macro definitions used across the project.
 */

#define MAGIC_STRING "#*"  // A magic string to identify steganographed images.
#define MAX_IMAGE_BUFF_SIZE 8 // The number of bytes from the image data used to encode one byte of secret data.
#define MAX_SECRET_BUFF_SIZE 1 // The size of the buffer for reading the secret data.
#define max_file_suffix 4 // The maximum length of a file suffix (e.g., ".txt").

#endif