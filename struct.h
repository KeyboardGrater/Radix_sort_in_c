#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

typedef enum {
    UNKNOWN_TYPE,                           // Default data type
    INT_TYPE = 1,
    CHAR_TYPE = 2,
    ERROR_TYPE = 3
} DATA_TYPE;


typedef struct {
    // Should have Data, Size, Data_type
    
    unsigned int size;
    
    DATA_TYPE data_type;
    
    void * data;

} Custom_Array;


typedef struct {
    // Allows the returning of a single different return type.
    union {
        int int_value;
        char char_value;
    } value;

    DATA_TYPE data_type;
} Generic_Value;