#include <stdbool.h>
#include "vm.h"

typedef struct Object_t Object;

typedef struct {
    Object *x;
    Object *y;
    Object *z;
} Vector3;

typedef struct {
    size_t size;
    Object **elements;
} Array;

typedef enum {
    INTEGER,
    FLOAT,
    STRING,
    VECTOR3,
    ARRAY
} object_kind;

typedef union {
    int v_int;
    float v_float;
    char *v_string;
    Vector3 v_vector3;
    Array v_array;
} object_data;

typedef struct Object_t {
    object_kind kind;
    object_data data;
    bool is_marked;
} Object;

void object_free(Object *obj);

Object *new_integer(VM *vm, int value);

Object *new_float(VM *vm, float value);

Object *new_string(VM *vm, char *value);

Object *new_vector3(VM *vm, Object *x, Object *y, Object *z);

Object *new_array(VM *vm, size_t size);

bool array_set(Object *elements, Object *value, size_t idx);

Object *array_get(Object *elements, size_t idx);

int obj_len(Object *obj);

Object *obj_add(VM *vm, Object *a, Object *b);
