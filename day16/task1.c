#include <stdbool.h>
#include <stdio.h>

#define STACK_CAPACITY 5

typedef struct
{
  int data[STACK_CAPACITY];
  int top;
} Stack;

void stack_init(Stack *s)
{
  s->top = 0;
}

bool stack_push(Stack *s, int value)
{
  if (s->top == STACK_CAPACITY)
  {
    return false;
  }

  s->data[s->top] = value;
  s->top++;
  return true;
}

void stack_print(Stack *s)
{
    for(int i = 0; i <= s->top - 1 ; i++)
    {
        printf("%d\n",s->data[i]);
    }
}


int main(void)
{
    Stack f;
    stack_init(&f);
    /*stack_push(&f,1);
    stack_push(&f,2);
    stack_push(&f,3);
    stack_push(&f,4);
    stack_push(&f,5);
    stack_push(&f,6);
*/
     for (int i = 1; i <= 6; i++)
    {
        printf("push %d: %d\n", i, stack_push(&f, i));
    }


    stack_print(&f);
}