#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
  int c;
  struct _Node *next;
} Node_t;

bool push(Node_t **pPointer, const int c) {
  Node_t *temp = (Node_t *)malloc(sizeof(Node_t));
  if (!temp)
    return false;
  temp->c = c;
  temp->next = *pPointer;
  *pPointer = temp;
  return true;
}

bool pop(Node_t **pPointer, int *c) {
  if (!(*pPointer))
    return false;
  Node_t *temp = *pPointer;
  if (c)
    *c = temp->c;
  *pPointer = temp->next;
  free(temp);
  return true;
}

void printStack(Node_t *pointer) {
  if (!pointer) {
    puts("empty");
    return;
  }
  while (pointer) {
    printf("%c ", pointer->c);
    pointer = pointer->next;
  }
  printf("\n");
}

void freeStack(Node_t *pointer) {
  while (pointer)
    pop(&pointer, NULL);
}

int priority(const char op) {
  switch (op) {
  case '+':
  case '-':
    return 1;
  case '*':
  case '/':
    return 2;
  default:
    return 0;
  }
}

int calc(const int a, const int b, const char op) {
  switch (op) {
  case '+':
    return a + b;
  case '-':
    return a - b;
  case '*':
    return a * b;
  case '/':
    if (b == 0) {
      return -1;
    }
    return a / b;
  default:
    return -1;
  }
}

int eval(unsigned char *expr) {
  int num = 0;
  int a = 0, b = 0;
  int op = 0, tempOp = 0;
  Node_t *numPointer = NULL; // 数字栈
  Node_t *opPointer = NULL;  // 运算符栈

  for (unsigned char *p = expr; *p; ++p) {
    num = 0;
    if (isspace(*p)) // 忽略空格
      continue;
    if (isdigit(*p)) {
      while (isdigit(*p)) {
        num = num * 10 + (*p - '0');
        ++p;
      }
      push(&numPointer, num);
      --p; // 在上面while中p多加了一次1
    } else {
      op = *p;
      if (op == '(') {
        push(&opPointer, op);
      } else if (op == ')') {
        while (opPointer && opPointer->c != '(') {
          pop(&numPointer, &b);
          pop(&numPointer, &a);
          pop(&opPointer, &tempOp);
          push(&numPointer, calc(a, b, tempOp));
        }
        if (!opPointer || opPointer->c != '(') {
          fprintf(stderr, "Invail expression: Missing a left bracket\n");
          exit(1);
        }
        pop(&opPointer, NULL);
      } else {
        while (opPointer && priority(opPointer->c) >= priority(op)) {
          pop(&numPointer, &b);
          pop(&numPointer, &a);
          pop(&opPointer, &tempOp);
          push(&numPointer, calc(a, b, tempOp));
        }
        push(&opPointer, op);
      }
    }
  }
  while (opPointer) {
    if (opPointer->c == '(' || opPointer->c == ')') {
      fprintf(stderr, "Invail expression: Mismatched brackets\n");
      exit(1);
    }

    pop(&numPointer, &b);
    pop(&numPointer, &a);
    pop(&opPointer, &tempOp);
    push(&numPointer, calc(a, b, tempOp));
  }

  if (!numPointer) {
    fprintf(stderr, "Empty expression\n");
    exit(1);
  }

  pop(&numPointer, &a);
  if (opPointer || numPointer) {
    fprintf(stderr, "Invail expression\n");
    exit(1);
  }

  freeStack(numPointer);
  freeStack(opPointer);
  numPointer = NULL;
  opPointer = NULL;
  return a;
}

int main(void) {
  unsigned char expr[50] = "1 + 1";
  printf("%s = %d", expr, eval(expr));
  return 0;
}