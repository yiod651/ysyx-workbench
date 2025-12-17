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
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <cpu/cpu.h>
#include "sdb.h"          // expr()

#define NR_WP 32          // 如果你工程里已有 NR_WP，就删掉这一行

typedef struct watchpoint {
  int NO;
  struct watchpoint *next;

  char expr[128];
  word_t last_val;
} WP;

// ===== 关键：head/free_/pool 必须在这里定义，且在 new_wp/free_wp 之前 =====
static WP wp_pool[NR_WP];
static WP *head = NULL;
static WP *free_ = NULL;

// ===== 关键：先声明（或把 free_wp 写到 wp_add 前面）避免 implicit declaration =====
static WP *new_wp(void);
static void free_wp(WP *wp);

// 供外部调用（在 sdb.h 里也要有声明）
int  wp_add(const char *e);
bool wp_delete(int no);
void wp_display(void);
bool wp_check_trigger(void);

void init_wp_pool(void) {
  for (int i = 0; i < NR_WP; i++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1) ? NULL : &wp_pool[i + 1];
    wp_pool[i].expr[0] = '\0';
    wp_pool[i].last_val = 0;
  }
  head = NULL;
  free_ = wp_pool;
}

static WP *new_wp(void) {
  assert(free_ != NULL);

  WP *wp = free_;
  free_ = free_->next;

  wp->next = head;
  head = wp;

  wp->expr[0] = '\0';
  wp->last_val = 0;
  return wp;
}

static void free_wp(WP *wp) {
  assert(wp != NULL);

  if (head == wp) {
    head = head->next;
  } else {
    WP *prev = head;
    while (prev != NULL && prev->next != wp) prev = prev->next;
    assert(prev != NULL);
    prev->next = wp->next;
  }

  wp->expr[0] = '\0';
  wp->last_val = 0;

  wp->next = free_;
  free_ = wp;
}

int wp_add(const char *e) {
  if (e == NULL) return -1;

  WP *wp = new_wp();
  strncpy(wp->expr, e, sizeof(wp->expr) - 1);
  wp->expr[sizeof(wp->expr) - 1] = '\0';

  bool success = false;
  wp->last_val = expr(wp->expr, &success);
  if (!success) {
    printf("Bad expression for watchpoint: %s\n", wp->expr);
    free_wp(wp);
    return -1;
  }

  printf("Watchpoint %d set: %s\n", wp->NO, wp->expr);
  printf("Initial value = 0x%08x (%u)\n", wp->last_val, wp->last_val);
  return wp->NO;
}

bool wp_delete(int no) {
  for (WP *p = head; p; p = p->next) {
    if (p->NO == no) {
      free_wp(p);
      printf("Watchpoint %d deleted.\n", no);
      return true;
    }
  }
  return false;
}

void wp_display(void) {
  if (head == NULL) {
    printf("No watchpoints.\n");
    return;
  }

  printf("Num  Type        Expr                          Value\n");
  for (WP *p = head; p; p = p->next) {
    bool success = false;
    word_t cur = expr(p->expr, &success);
    printf("%-4d watchpoint %-28s 0x%08x\n", p->NO, p->expr, success ? cur : 0);
  }
}

bool wp_check_trigger(void) {
  for (WP *p = head; p; p = p->next) {
    bool success = false;
    word_t cur = expr(p->expr, &success);
    if (!success) {
      printf("Watchpoint %d bad expr now: %s\n", p->NO, p->expr);
      return true;
    }
    if (cur != p->last_val) {
      printf("\nWatchpoint %d triggered: %s\n", p->NO, p->expr);
      printf("Old value = 0x%08x (%u)\n", p->last_val, p->last_val);
      printf("New value = 0x%08x (%u)\n", cur, cur);
      p->last_val = cur;
      return true;
    }
  }
  return false;
}

