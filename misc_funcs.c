#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void swap_strings(char **a, char **b) {
    char *temp = *a;
    *a = *b;
    *b = temp;
}

void swap(void *vp1, void *vp2, size_t size) {
  void *temp = malloc(size);
  if (temp == NULL) {
      return;
  }
  
  memcpy(temp, vp1, size);
  memcpy(vp1, vp2, size);
  memcpy(vp2, temp, size);
  free(temp);
}

int main() {

    int i1 = 1234;
    int i2 = 5678;

    swap(&i1, &i2, sizeof(int));

    printf("a: %d\n",i1);
    printf("b: %d\n",i2);
}

