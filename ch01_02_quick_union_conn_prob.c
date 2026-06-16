#include <stdio.h>

#define N 10

int main(void) {
  int i, j, p, q, t, id[N];

  for (i = 0; i < N; i++)
    id[i] = i;

  while (scanf(" %d %d", &p, &q) == 2) {
    for (i = p; i != id[i]; i = id[i])
      ;
    for (j = q; j != id[j]; j = id[j])
      ;

    if (i == j)
      continue;

    id[i] = j;

    for (int k = 0; k < N; k++) {
      printf("%2d ", id[k]);

      if ((k + 1) % 10 == 0)
        printf("\n");
    }

    printf("** %d %d\n", p, q);
  }
  return 0;
}
