#pragma once

#include "objects.h"
#include "stack.h"

typedef struct {
  Stack *frames;
  Stack *objects;
} VM;

typedef struct {
  Stack *references;
} Frame;

VM *vm_new();
void vm_free(VM *vm);
void vm_track_object(VM *vm, Object *obj);
void mark(VM *vm);
void trace(VM *vm);
void sweep(VM *vm);
void vm_collect_garbage(VM *vm);

void vm_frame_push(VM *vm, Frame *frame);
Frame *vm_new_frame(VM *vm);
void frame_free(Frame *frame);
void frame_reference_object(Frame *frame, Object *obj);
