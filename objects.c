#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "objects.h"

void object_free(Object *obj) {
    switch (obj->kind) {
        case INTEGER:
        case FLOAT:
            break;
        case STRING:
            free(obj->data.v_string);
            break;
        case VECTOR3: {
            break;
        }
        case ARRAY: {
            Array a = obj->data.v_array;
            free(a.elements);
            break;
        }
    }
    free(obj);
}

int obj_len(Object *obj) {
    if (obj == NULL) {
        return -1;
    }
    switch (obj->kind) {
        case INTEGER:
        case FLOAT: 
            return 1;
        case STRING:
            return strlen(obj->data.v_string);
        case VECTOR3:
            return 3;
        case ARRAY:
            return obj->data.v_array.size;
        default:
            return -1;
    }
}

bool array_set(Object *obj, Object *value, size_t idx) {
    if (obj == NULL || value == NULL || obj->kind != ARRAY) {
        return false;
    }
    Array a = obj->data.v_array;
    if (a.size <= idx) {
        return false;
    }
    a.elements[idx] = value;
    return true;
}

Object *array_get(Object *obj, size_t idx) {
    if (obj == NULL || obj->kind != ARRAY) {
        return NULL;
    }
    Array a = obj->data.v_array;
    if (a.size <= idx) {
        return NULL;
    }
    return a.elements[idx];
}

