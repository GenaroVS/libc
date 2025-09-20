#include "vm.h"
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
