#include "stack.h"

typedef struct VirtualMachine {
  Stack *frames;
  Stack *objects;
} VM;

typedef struct {
  Stack *references;
} Frame;

VM *vm_new();
void vm_free(VM *vm);
void vm_track_object(vm_t *vm, snek_object_t *obj);
void mark(VM *vm);
void trace(VM *vm);
void sweep(VM *vm);
void vm_collect_garbage(vm_t *vm);

void vm_frame_push(VM *vm, Frame *frame);
Frame *vm_new_frame(VM *vm);
void frame_free(Frame *frame);
void frame_reference_object(Frame *frame, Object *obj);
