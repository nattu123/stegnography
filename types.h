#ifndef TYPES_H
#define TYPES_H

/**
 * @file types.h
 * @brief This file contains user-defined types used across the project.
 */

/**
 * @brief A type definition for an unsigned integer.
 */
typedef unsigned int uint;

/**
 * @brief An enumeration to represent the status of an operation.
 */
typedef enum
{
    e_success, // Represents a successful operation
    e_failure  // Represents a failed operation
} Status;

/**
 * @brief An enumeration to represent the type of operation to be performed.
 */
typedef enum
{
    e_encode,      // Represents an encoding operation
    e_decode,      // Represents a decoding operation
    e_unsupported  // Represents an unsupported operation
} OperationType;

#endif