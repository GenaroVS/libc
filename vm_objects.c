#include <stdlib.h>
#include <string.h>

#include "vm_objects.h"
#include "objects.h"
#include "vm.h"


Object *new_object(VM *vm) {
    Object *obj = calloc(1, sizeof(Object));
    if (obj == NULL) {
        return NULL;
    }
    obj->is_marked = false;
    vm_track_object(vm, obj);
    return obj;
}

Object *obj_add(VM *vm, Object *a, Object *b) {
    if (a == NULL || b == NULL) {
        return NULL;
    }
    if (a->kind == INTEGER) {
        if (b->kind == INTEGER) {
            return new_integer(vm, a->data.v_int + b->data.v_int);
        } else if (b->kind == FLOAT) {
            return new_float(vm, (float)a->data.v_int + b->data.v_float);
        } else {
            return NULL;
        }
    }
    if (a->kind == FLOAT) {
        if (b->kind == INTEGER) {
            return new_float(vm, a->data.v_float + (float)b->data.v_int);
        } else if (b->kind == FLOAT) {
            return new_float(vm, a->data.v_float + b->data.v_float);
        } else {
            return NULL;
        }
    }
    if(a->kind == STRING) {
        if (b->kind != STRING) {
            return NULL;
        }
        char* a_str = a->data.v_string;
        char* b_str = b->data.v_string;
        char* concated = calloc(strlen(a_str) + strlen(b_str) + 1, 1);
        strcat(concated, a_str);
        strcat(concated, b_str);
        Object *obj = new_string(vm, concated);
        free(concated);
        return obj;
    }
    if (a->kind == VECTOR3) {
        if (b->kind != VECTOR3) {
            return NULL;
        }
        Object *new_x = obj_add(vm, a->data.v_vector3.x, b->data.v_vector3.x);
        Object *new_y = obj_add(vm, a->data.v_vector3.y, b->data.v_vector3.y);
        Object *new_z = obj_add(vm, a->data.v_vector3.z, b->data.v_vector3.z);
        if (new_x == NULL || new_y == NULL || new_z == NULL) {
            return NULL;
        }
        return new_vector3(vm, new_x, new_y, new_z);
    }
    if (a->kind == ARRAY) {
        if (b->kind != ARRAY) {
            return NULL;
        }
        Array a_array = a->data.v_array;
        Array b_array = b->data.v_array;
        Object *array = new_array(vm, a_array.size + b_array.size);
        for (int i = 0; i < a_array.size; i++) {
            Object *val = array_get(a, i);
            array_set(array, val, i);
        }
        for (int i = 0; i < b_array.size; i++) {
            Object *val = array_get(b, i);
            array_set(array, val, i + a_array.size);
        }
        return array;
    }
    return NULL;
}

Object *new_integer(VM *vm, int value) {
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }

    obj->kind = INTEGER;
    obj->data.v_int = value;
    return obj;
}

Object *new_float(VM *vm, float value) {
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }

    obj->kind = FLOAT;
    obj->data.v_float = value;
    return obj;
}

Object *new_string(VM *vm, char *value) {
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }
    // malloc(strlen(value) + 1) works because char in C are always 1 byte
    // chars in C are ASCII which only need 8 bits.
    char *data = malloc(strlen(value) + 1); 
    if (!data) {
        free(obj);
        return NULL;
    }
    strcpy(data, value);
    obj->kind = STRING;
    obj->data.v_string = data;
    return obj;
}

Object *new_vector3(VM *vm, Object *x, Object *y, Object *z) {
    if (x == NULL || y == NULL || z == NULL) {
        return NULL;
    }
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }

    obj->kind = VECTOR3;
    obj->data.v_vector3 = (Vector3){ .x = x, .y = y, .z = z};
    return obj;
}

Object *new_array(VM *vm, size_t size) {
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }

    Object **elements = calloc(size, sizeof(Object *));
    if (elements == NULL) {
        free(obj);
        return NULL;
    }
    Array a = { .size = size, .elements = elements };

    obj->kind = ARRAY;
    obj->data.v_array = a;
    return obj;
}

