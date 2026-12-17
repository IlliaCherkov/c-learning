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
  Node *head;
  Node *tail;
} Queue;

void queue_init(Queue *q)
{
  q->head = NULL;
  q->tail = NULL;
}

bool queue_is_empty(const Queue *q)
{
  return q->head == NULL;
}

bool enqueue(Queue *q, int value)
{
  Node *new_node = create_node(value);

  if (new_node == NULL)
  {
    return false;
  }
  if (queue_is_empty(q))
  {
    q->head = new_node;
    q->tail = new_node;
    return true;
  }

  q->tail->next = new_node;
  q->tail = new_node;
  return true;
}

void queue_print(const Queue *q)
{
  Node *current = q->head;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}

void queue_free(Queue *head)
{
  Node *current = head->head;
  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  head->head = NULL;
  head->tail = NULL;
}

bool dequeue(Queue *q, int *out)
{
  if (queue_is_empty(q))
  {
    return false;
  }

  Node *old = q->head;
  *out = old->data;
  q->head = old->next;
  if (queue_is_empty(q))
    q->tail = NULL;
  free(old);
  return true;
}
int main(void)
{
  Queue q;
  queue_init(&q);

  enqueue(&q, 1);
  enqueue(&q, 2);
  enqueue(&q, 3);

  queue_print(&q);
  int out;
  for (int i = 0; i < 4; i++)
  {
    if (dequeue(&q, &out))
    {
      printf("%d\n", out);
    }
    else
    {
      printf("Queue is empty\n");
    }
  }
  enqueue(&q, 4);
  queue_print(&q);
  queue_free(&q);
}