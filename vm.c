
#include "vm.h"
#include "vm_objects.h"
#include "objects.h"
#include "stack.h"

VM *vm_new() {
    VM *vm = malloc(sizeof(VM));
    if (vm == NULL) {
        return NULL;
    }
    vm->frames = stack_new(8);
    vm->objects = stack_new(8);
    return vm;
}

void vm_free(VM *vm) {
    for (int i = 0; i < vm->frames->count; i++) {
        frame_free(vm->frames->data[i]);
    }
    stack_free(vm->frames);

    for (int i = 0; i < vm->objects->count; i++) {
        object_free(vm->objects->data[i]);
    }
    stack_free(vm->objects);
    free(vm);
}

void vm_track_object(VM *vm, Object *obj) {
    stack_push(vm->objects, obj);
}

void mark(VM *vm) {
    for (int i = 0; i < vm->frames->count; i++) {
        Frame *f = vm->frames->data[i];
        for(int j = 0; j < f->references->count; i++) {
            Object *obj = f->references->data[j];
            obj->is_marked = true;
        }
    }
}

void trace_mark_object(Stack *gray_objects, Object *obj) {
    if (obj == NULL || obj->is_marked) {
        return;
    }
    obj->is_marked = true;
    stack_push(gray_objects, obj);
}

void trace_blacken_object(Stack *gray_objects, Object *obj) {
    if (obj->kind == VECTOR3) {
        trace_mark_object(gray_objects, obj->data.v_vector3.x);
        trace_mark_object(gray_objects, obj->data.v_vector3.y);
        trace_mark_object(gray_objects, obj->data.v_vector3.z);
    } else if (obj->kind == ARRAY) {
        Array a = obj->data.v_array;
        for (int i = 0; i < a.size; i++) {
            trace_mark_object(gray_objects, array_get(obj, i));
        }
    }
}

void trace(VM *vm) {
    Stack *gray_objects = stack_new(8);
    if (gray_objects == NULL) {
        return;
    }
    for (int i = 0; i < vm->objects->count; i++) {
        Object *obj = vm->objects->data[i];
        if (obj->is_marked) {
            stack_push(gray_objects, obj);
        }
    }
    while(gray_objects->count > 0) {
        Object *obj = (Object *)stack_pop(gray_objects);
        trace_blacken_object(gray_objects, obj);  
    }
    stack_free(gray_objects);
}

void sweep(VM *vm) {
    for (int i = 0; i < vm->objects->count; i++) {
        Object *obj = vm->objects->data[i];
        if (obj->is_marked) {
            obj->is_marked = false;
        } else {
            object_free(obj);
            vm->objects->data[i] = NULL;
        }
    }
    stack_remove_nulls(vm->objects);
}

void vm_collect_garbage(VM *vm) {
    mark(vm);
    trace(vm);
    sweep(vm);
}

void frame_reference_object(Frame *frame, Object *obj) {
    stack_push(frame->references, obj);
}

Frame *vm_new_frame(VM *vm) {
    Frame *f = malloc(sizeof(Frame));
    if (f == NULL) {
        return NULL;
    }
    f->references = stack_new(8);
    if (f->references == NULL) {
        free(f);
        return NULL;
    }
    vm_frame_push(vm, f);
    return f;
}

void frame_free(Frame *frame) {
    free(frame->references);
    free(frame);
}

void vm_frame_push(VM *vm, Frame *frame) {
    stack_push(vm->frames, frame);
}
