#pragma once

#include "objects.h"
#include "vm.h"

Object *new_integer(VM *vm, int value);

Object *new_float(VM *vm, float value);

Object *new_string(VM *vm, char *value);

Object *new_vector3(VM *vm, Object *x, Object *y, Object *z);

Object *new_array(VM *vm, size_t size);

Object *obj_add(VM *vm, Object *a, Object *b);
