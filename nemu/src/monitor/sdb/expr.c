/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <regex.h>
#include <memory/paddr.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */


enum {
  TK_NOTYPE = 256,
  TK_EQ,
  TK_NEQ,
  TK_AND,
  TK_HEX,
  TK_DEC,
  TK_REG,
  TK_NEG,
  TK_DEREF,
};


static struct rule {
  const char *regex;
  int token_type;
} rules[] = {
  {" +", TK_NOTYPE},

  {"==", TK_EQ},
  {"!=", TK_NEQ},
  {"&&", TK_AND},
  {"0[xX][0-9a-fA-F]+", TK_HEX},
  {"[0-9]+", TK_DEC},
  {"\\$[0-9a-zA-Z]+", TK_REG},   // $a0, $t1, $0, $pc(若你这样用)
  {"\\+", '+'},
  {"-", '-'},
  {"\\*", '*'},
  {"/", '/'},
  {"\\(", '('},
  {"\\)", ')'},
};


#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

static Token tokens[32] __attribute__((used)) = {};
static int nr_token __attribute__((used)) = 0;


static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    for (i = 0; i < NR_REGEX; i++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        position += substr_len;

        int type = rules[i].token_type;
        if (type == TK_NOTYPE) break;

        assert(nr_token < (int)ARRLEN(tokens));
        tokens[nr_token].type = type;

        if (type == TK_HEX || type == TK_DEC || type == TK_REG) {
          if (substr_len >= (int)sizeof(tokens[nr_token].str)) {
            printf("token too long at position %d\n", position - substr_len);
            return false;
          }
          strncpy(tokens[nr_token].str, substr_start, substr_len);
          tokens[nr_token].str[substr_len] = '\0';
        } else {
          tokens[nr_token].str[0] = '\0';
        }

        nr_token++;
        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

static bool is_right_operand_end(int t) {
  return (t == TK_HEX || t == TK_DEC || t == TK_REG || t == ')');
}

static void preprocess_unary(void) {
  for (int i = 0; i < nr_token; i++) {
    int t = tokens[i].type;

    if (t == '-') {
      if (i == 0 || !is_right_operand_end(tokens[i-1].type)) {
        tokens[i].type = TK_NEG;
      }
    }

    if (t == '*') {
      if (i == 0 || !is_right_operand_end(tokens[i-1].type)) {
        tokens[i].type = TK_DEREF;
      }
    }
  }
}

static int precedence(int type) {
  switch (type) {
    case TK_AND:   return 0;   // lowest
    case TK_EQ:
    case TK_NEQ:   return 1;
    case '+':
    case '-':      return 2;
    case '*':
    case '/':      return 3;
    case TK_NEG:
    case TK_DEREF: return 4;   // unary highest
    default:       return 100;
  }
}

static bool check_parentheses(int p, int q, bool *ok) {
  *ok = true;
  if (tokens[p].type != '(' || tokens[q].type != ')') return false;

  int bal = 0;
  for (int i = p; i <= q; i++) {
    if (tokens[i].type == '(') bal++;
    else if (tokens[i].type == ')') bal--;
    if (bal < 0) { *ok = false; return false; }
    if (bal == 0 && i < q) return false;
  }
  if (bal != 0) { *ok = false; return false; }
  return true;
}

static int find_main_op(int p, int q) {
  int bal = 0;
  int op = -1;
  int min_prec = 100;

  for (int i = p; i <= q; i++) {
    int t = tokens[i].type;

    if (t == '(') { bal++; continue; }
    if (t == ')') { bal--; continue; }
    if (bal != 0) continue;

    if (t == '+' || t == '-' || t == '*' || t == '/' ||
        t == TK_EQ || t == TK_NEQ || t == TK_AND ||
        t == TK_NEG || t == TK_DEREF) {

      int prec = precedence(t);
      if (prec < min_prec || (prec == min_prec && i > op)) {
        min_prec = prec;
        op = i;
      }
    }
  }
  return op;
}

static word_t eval(int p, int q, bool *success) {
  if (p > q) { *success = false; return 0; }

  if (p == q) {
    if (tokens[p].type == TK_HEX) { *success = true; return (word_t)strtoul(tokens[p].str, NULL, 16); }
    if (tokens[p].type == TK_DEC) { *success = true; return (word_t)strtoul(tokens[p].str, NULL, 10); }

    if (tokens[p].type == TK_REG) {
      bool ok = false;
      const char *name = tokens[p].str;

      // 稳妥处理：$0 保留 $，其他去掉 $
      if (name[0] == '$' && !(name[1] == '0' && name[2] == '\0')) {
        name = name + 1;
      }

      word_t v = isa_reg_str2val(name, &ok);
      *success = ok;
      return ok ? v : 0;
    }

    *success = false;
    return 0;
  }

  bool ok = true;
  if (check_parentheses(p, q, &ok)) return eval(p + 1, q - 1, success);
  if (!ok) { *success = false; return 0; }

  int op = find_main_op(p, q);
  if (op < 0) { *success = false; return 0; }

  if (tokens[op].type == TK_NEG) {
    word_t v = eval(op + 1, q, success);
    if (!*success) return 0;
    return (word_t)(0u - v);
  }

  if (tokens[op].type == TK_DEREF) {
    word_t addr = eval(op + 1, q, success);
    if (!*success) return 0;
    *success = true;
    return paddr_read((paddr_t)addr, 4);
  }

  word_t v1 = eval(p, op - 1, success);
  if (!*success) return 0;
  word_t v2 = eval(op + 1, q, success);
  if (!*success) return 0;

  switch (tokens[op].type) {
    case '+':    return v1 + v2;
    case '-':    return v1 - v2;
    case '*':    return v1 * v2;
    case '/':    if (v2 == 0) { *success = false; return 0; } return v1 / v2;
    case TK_EQ:  return (v1 == v2);
    case TK_NEQ: return (v1 != v2);
    case TK_AND: return (v1 && v2);
    default:     *success = false; return 0;
  }
}

word_t expr(char *e, bool *success) {
  if (!make_token(e)) { *success = false; return 0; }
  if (nr_token == 0) { *success = false; return 0; }
  preprocess_unary();
  return eval(0, nr_token - 1, success);
}

