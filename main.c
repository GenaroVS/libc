#include <stdio.h>
#include <stdlib.h>

#include "vm_objects.h"
#include "objects.h"
#include "vm.h"

int main(void) {
    VM *vm = vm_new();
    Object *v1 = new_vector3(vm, new_integer(vm, 5), new_integer(vm, 10), new_integer(vm, 15));
    Object *v2 = new_vector3(vm, new_integer(vm, 1), new_integer(vm, 2), new_integer(vm, 3));
    Object *added = obj_add(vm, v1, v2);
    Vector3 vector = added->data.v_vector3;
    printf("X: %d\n", vector.x->data.v_int);
    printf("Y: %d\n", vector.y->data.v_int);
    printf("Z: %d\n", vector.z->data.v_int);

    Object *str1 = new_string(vm, "Hello ");
    Object *str2 = new_string(vm, "World!");
    Object *str3 = obj_add(vm, str1, str2);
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

