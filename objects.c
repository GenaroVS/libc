#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "objects.h"

Object *new_object(VM *vm) {
    Object *obj = calloc(1, sizeof(Object));
    if (obj == NULL) {
        return NULL:
    }
    obj->is_marked = false;
    vm_track_object(vm, obj);
    return obj;
}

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
            Array *a = obj->data.v_array;
            free(a->elements);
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
    vm_track_object(vm, obj);
    return obj;
}

Object *new_float(VM *vm, float value) {
    Object *obj = new_object(vm);
    if (!obj) {
        return NULL;
    }

    obj->kind = FLOAT;
    obj->data.v_float = value;
    vm_track_object(vm, obj);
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
    vm_track_object(vm, obj);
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
   vm_track_object(vm, obj);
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
   vm_track_object(vm, obj);
   return obj;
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



int main(void) {
    VM *vm = vm_new();
    Object *v1 = new_vector3(vm, new_integer(5), new_integer(10), new_integer(15));
    Object *v2 = new_vector3(vm, new_integer(1), new_integer(2), new_integer(3));
    Object *added = obj_add(vm, v1, v2);
    Vector3 vector = added->data.v_vector3;
    printf("X: %d\n", vector.x->data.v_int);
    printf("Y: %d\n", vector.y->data.v_int);
    printf("Z: %d\n", vector.z->data.v_int);

    Object *str1 = new_string(vm, "Hello ");
    Object *str2 = new_string(vm, "World!");
    Object *str3 = obj_add(str1, str2);
    printf("String: %s\n", str3->data.v_string);

    Object *a1 = new_array(vm, 5);
    Object *a2 = new_array(vm, 5);
    for (int i = 0; i < a1->data.v_array.size; i++) {
        array_set(a1, new_integer(vm, i + 1), i);
    }
    for (int i = 0; i < a2->data.v_array.size; i++) {
        array_set(a2, new_integer(vm, i + 6), i);
    }
    Object *a3 = obj_add(vm, a1, a2);
    printf("Array: %ld\n", a3->data.v_array.size);
    for (int i = 0; i < a3->data.v_array.size; i++) {
        Object *val = array_get(a3, i);
        printf("idx: %d, val: %d\n", i, val->data.v_int);
    }
    return 0;
}
