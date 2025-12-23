#include "struct.h"

Custom_Array * create_empty_array (unsigned int size, DATA_TYPE data_type) {
    Custom_Array * custom_array = malloc(sizeof(Custom_Array));           // Allocates the minimum needed for information
    unsigned int data_type_size;

    // Find the size of data_type
    switch (data_type) {
        case INT_TYPE:
            data_type_size = sizeof(int);
            break;
        case CHAR_TYPE:
            data_type_size = sizeof(char);
            break;
        default:
            // TODO
            break;
    }

    // Update the size and data_type
    custom_array->size = size;
    custom_array->data_type = data_type;

    // Allocate space for the data
    custom_array->data = malloc (size * data_type_size);

    return custom_array;
}

void fill_in_custom_array (Custom_Array * custom_array, void * array_ptr) {
    unsigned int element_size;
    
    // Check to see if the custom_array size is the same as array_ptr

    switch (custom_array->data_type) {
        case INT_TYPE:
            element_size = sizeof(int);
            break;
        case CHAR_TYPE:
            element_size = sizeof(char);
            break;
        // TODO
    }

    // Copy everything from the source array to custom array
    memcpy(custom_array->data, array_ptr, custom_array->size * element_size);

}

Generic_Value get_value (Custom_Array * custom_array, const int index) {
    Generic_Value result;

    // Check and catch out-of-bounds erros
    if (index < 0 || custom_array->size <= index) {
        printf("The index is out-of-bounds\n");
        result.data_type = ERROR_TYPE;
    }
    else {
        if (custom_array->data_type == INT_TYPE) {
            result.data_type = INT_TYPE;
            int * int_ptr = (int *) custom_array->data;                     // Cast the data section to int
            result.value.int_value = int_ptr[index];                        // Get the value at the offset from int_ptr address and store in result struct
        }
        else if (custom_array->data_type == CHAR_TYPE) {
            result.data_type = CHAR_TYPE;
            char * char_ptr = (char *) custom_array->data;
            result.value.char_value = char_ptr[index];
        }
    }
    return result;
}   

void * go_to_index (Custom_Array * custom_array, const unsigned int index) {
    int * address;
    int temp;
    // Find out which type the custom_array is
    switch (custom_array->data_type) {
        case INT_TYPE:
            int * int_ptr = custom_array->data;
            address = int_ptr + index;          // Apparently, the + overloads when pointer + int, it automatically does ptr_addr + (index * sizeof(ptr))
            break;
        case CHAR_TYPE:
            char * char_ptr = custom_array->data;
            address = char_ptr + index;
            break;
        }
    
    return address;
} 

void modify_array (Custom_Array * custom_array, int index, Generic_Value * generic_value) {
    // The generic value is passed into a structure, then it is translated into a value appropriate
    
    // Check if the array and value types are compatible (This might be)
    if (custom_array->data_type != generic_value->data_type) {
        printf("The array type and value type do not match");
        return;
    }
    // Check if the index is out-of-bounds
    else if (index < 0 || custom_array->size <= index) {
        printf("Index is out-of-bounds");
        return;
    }

    if (custom_array->data_type == INT_TYPE) {
        int * data_ptr = (int *) custom_array->data;
        data_ptr[index] = generic_value->value.int_value;
    }
    else if (custom_array->data_type == CHAR_TYPE) {
        char * data_ptr = (char *) custom_array->data;
        data_ptr[index] = generic_value->value.char_value;
    }
}

void radix_sort (Custom_Array * custom_array) {
    unsigned int i;
    unsigned int index_of_largest;
    Generic_Value largest;
    const unsigned int array_size = custom_array->size - 1 ;
    unsigned int largest_slots;

    // First, find out which is the largest number of the bunch, so we know max looping
    if (custom_array->data_type == INT_TYPE) {
        int * data_ptr = (int *) custom_array->data;
        largest.value.int_value = data_ptr[0];
        
        for (i = 1; i < array_size; ++i) {
            if (largest.value.int_value < data_ptr[i]) {largest.value.int_value = data_ptr[i];} 
        }

        largest_slots = (largest.value.int_value == 0) ? 1 : log10(largest.value.int_value) + 1;
    }
    // else if (custom_array->data_type == CHAR_TYPE) {
    //     char * data_ptr = (char *) custom_array->data;
    //     largest.value.char_value = data_ptr[0];

    //     for (i = 1; i < array_size; ++i) {
    //         if (largest.value.char_value < data_ptr[i]) {largest.value.char_value = data_ptr[i];}
    //     }

    //     largest_slots = (largest.value.int_value == 0) ? 1
    // }
    
    // Sub the largest number into the top slot and then dont touch it.
}



int main () {
    char string [] = "c2345";
    int int_array [] = {6057,6913,204,4295,6572};
    Custom_Array * custom_array = NULL;
    unsigned int index = 3;
    Generic_Value input;


    // Create a custom array, and update the local one
    custom_array = create_empty_array(sizeof(int_array)/sizeof(int_array[0]), INT_TYPE);


    // Fill in the array
    fill_in_custom_array(custom_array, int_array);

    // Get an element from the custom_array based of the index
    // char returned_value = get_value(custom_array, index).value.char_value;
    int returned_value = get_value(custom_array, index).value.int_value;

    printf("The value at index %u, is %i\n", index, returned_value);

    // Modify the last value of the array
    index = custom_array->size - 1;
    modify_array(custom_array, index, &(Generic_Value) {.data_type = custom_array->data_type, .value = 1});

    returned_value = get_value(custom_array, custom_array->size - 1).value.int_value;
    printf("%i", returned_value);

    radix_sort(custom_array);

    return 0;
}

/* Potential issues: 
    Compound literal for modifying array

*/