#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
  int data;
  struct Node *next;
} Node;

Node *create_node(int value)
{
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL)
    return NULL;

  new_node->data = value;
  new_node->next = NULL;

  return new_node;
}

typedef struct
{
  Node *top;
} Stack;

void stack_init(Stack *s)
{
  s->top = NULL;
}

bool stack_is_empty(const Stack *s)
{
  return s->top == NULL;
}

bool stack_push(Stack *s, int value)
{
  Node *new_node = create_node(value);

  if (new_node == NULL)
  {
    return false;
  }

  new_node->next = s->top;
  s->top = new_node;
  return true;
}

void stack_print(const Stack *s)
{
  Node *current = s->top;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}

void free_list(Stack *head)
{
  Node *current = head->top;
  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  head->top = NULL;
}

bool stack_pop(Stack *s, int *out)
{
  if (stack_is_empty(s))
  {
    return false;
  }

  Node *old = s->top;
  *out = old->data;
  s->top = old->next;
  free(old);
  return true;
}
int main(void)
{
  Stack f;
  stack_init(&f);

  stack_push(&f, 1);
  stack_push(&f, 2);
  stack_push(&f, 3);

  stack_print(&f);

  while (!stack_is_empty(&f))
  {
    int pop_number;

    stack_pop(&f, &pop_number);
    printf("\n");
    printf("Pop_number : %d\n", pop_number);
  }
  free_list(&f);
}