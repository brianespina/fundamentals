#include "stack.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { TOKEN_NUM, TOKEN_OP, TOKEN_LPAREN, TOKEN_RPAREN } TokenType;

typedef struct Token {
  TokenType type;
  int value;
  char operator;
} Token;

typedef struct {
  int size;
  int capacity;
  Token *data;
} TokenList;

void append_token(TokenList *l, Token t) {
  if (l->size == l->capacity) {
    l->capacity *= 2;
    l->data = realloc(l->data, l->capacity * sizeof(Token));
    if (!l->data) {
      perror("realloc");
      exit(EXIT_FAILURE);
    }
  }

  l->data[l->size++] = t;
}

void tokenlist_init(TokenList *l) {
  l->size = 0;
  l->capacity = 8;
  l->data = malloc(sizeof(Token) * l->capacity);
  if (!l->data) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
}
void free_tokenlist(TokenList *l) {
  l->size = 0;
  l->capacity = 0;
  free(l->data);
}

int strleng(char *inf) {
  int count = 0;
  char *inf_head = inf;
  while (*inf_head != '\0') {
    count++;
    inf_head++;
  }

  return count;
}

int is_operator(char c) {
  if (c == '*' || c == '+' || c == '/' || c == '-')
    return 1;
  return 0;
}

Token create_token(TokenType type, int value, char operator) {
  Token new;
  new.type = type;
  new.value = value;
  new.operator = operator;

  return new;
}

int str_to_int(char *s, int *consumed) {
  int val = 0;
  int count = 0;

  while (isdigit(*s)) {
    int digit = *s - '0';
    val = val * 10 + digit;
    s++;
    count++;
  }

  *consumed = count;
  return val;
}

TokenList tokenize(char *inf) {
  TokenList list;
  tokenlist_init(&list);

  int i = 0;
  while (inf[i] != '\0') {

    if (inf[i] == ' ' || inf[i] == '\t') {
      i++;
      continue;
    }

    if (isdigit(inf[i])) {
      int consumed = 0;
      int value = str_to_int(&inf[i], &consumed);

      Token t = create_token(TOKEN_NUM, value, 0);
      append_token(&list, t);

      i += consumed;
      continue;
    }

    if (is_operator(inf[i])) {
      Token t = create_token(TOKEN_OP, 0, inf[i]);
      append_token(&list, t);
      i++;
      continue;
    }

    if (inf[i] == '(') {
      Token t = create_token(TOKEN_LPAREN, 0, inf[i]);
      append_token(&list, t);
      i++;
      continue;
    }
    if (inf[i] == ')') {
      Token t = create_token(TOKEN_RPAREN, 0, inf[i]);
      append_token(&list, t);
      i++;
      continue;
    }

    printf("Unexpectec character: %c \n", inf[i]);
    exit(1);
  }
  return list;
}

void print_tokens(TokenList *list) {
  for (int i = 0; i < list->size; i++) {
    Token t = list->data[i];

    switch (t.type) {
    case TOKEN_NUM:
      printf("NUM(%d)\n", t.value);
      break;
    case TOKEN_OP:
      printf("OP(%c)\n", t.operator);
      break;
    case TOKEN_LPAREN:
      printf("LPAR(%c)\n", t.operator);
      break;
    case TOKEN_RPAREN:
      printf("RPAR(%c)\n", t.operator);
      break;
    }
  }
}

int precedence(char op) {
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

TokenList infix_to_postfix(TokenList *list) {
  TokenList output;
  tokenlist_init(&output);

  Stack ops;
  stack_init(&ops);

  for (int i = 0; i < list->size; i++) {
    if (list->data[i].type == TOKEN_NUM) {
      append_token(&output, list->data[i]);
      continue;
    }

    if (list->data[i].type == TOKEN_OP) {
      char op_list = list->data[i].operator;

      if (stack_size(&ops) == 0) {
        stack_push(&ops, op_list);
        continue;
      }

      while (stack_size(&ops) > 0 &&
             precedence(stack_peek(&ops)) >= precedence(op_list)) {
        Token t = create_token(TOKEN_OP, 0, stack_pop(&ops));
        append_token(&output, t);
      }

      stack_push(&ops, op_list);
    }
  }

  while (stack_size(&ops) > 0) {
    Token t = create_token(TOKEN_OP, 0, stack_pop(&ops));
    append_token(&output, t);
  }

  return output;
}

int eval_single(int a, int b, char op) {
  switch (op) {
  case '+':
    return a + b;
    break;
  case '-':
    return a - b;
    break;
  case '*':
    return a * b;
    break;
  case '/':
    return a / b;
    break;
  default:
    printf("Unknown operator %c\n", op);
    exit(EXIT_FAILURE);
  }
}
int eval_postfix(TokenList *pf) {
  Stack results;
  stack_init(&results);

  for (int i = 0; i < pf->size; i++) {
    if (pf->data[i].type == TOKEN_OP) {
      char op = pf->data[i].operator;
      int b = stack_pop(&results);
      int a = stack_pop(&results);
      int result = eval_single(a, b, op);
      stack_push(&results, result);
      continue;
    }

    stack_push(&results, pf->data[i].value);
  }

  return stack_pop(&results);
}

int main() {
  // initialize token array output
  char *infix = "12 + 45 * 7 - 5";
  TokenList list = tokenize(infix);

  TokenList postfix = infix_to_postfix(&list);
  int result = eval_postfix(&postfix);

  printf("%d\n", result);

  return EXIT_SUCCESS;
}
