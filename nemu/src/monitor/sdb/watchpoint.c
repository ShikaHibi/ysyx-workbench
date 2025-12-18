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

#include "sdb.h"

#define NR_WP 32

typedef struct watchpoint {
  int NO;
  struct watchpoint *next;

  /* TODO: Add more members if necessary */
	char expr[128];
	uint32_t old_val;

} WP;

static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL;

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
  }

  head = NULL;
  free_ = wp_pool;
}

/* TODO: Implement the functionality of watchpoint */
WP* new_wp(){
  if(free_ == NULL){
    assert(0);
  }

  WP* t = free_;
  free_ = free_->next;

  t->next = head;
  head = t;

  return t;
}

void free_wp(WP *wp){  //链表删除改为闲置
  if(wp->next == NULL){  //唯一
    wp->next = free_;
    free_ = wp;
    head = NULL;
    return;
  }
  else if(wp->next != NULL && wp == head){  //头
    head = wp->next;
    wp->next = free_;
    free_ = wp;
    return;
  }

  WP *t = head;
  while(t->next){
    if(t->next == wp) break;
    t = t->next;
  }
  t->next = wp->next;
  wp->next = free_;
  free_ = wp;
}

void set(char *EXPR,uint32_t val){
	WP *n = new_wp();
	n->old_val = val;
	strcpy(n->expr,EXPR); //strcpy要的是指向有效内存的地址！
}

void delete_wp(int n){
	WP *t = head;
  if(t != NULL){
		while(t->NO != n)
      t = t->next;

		if(t == NULL)
			printf("no exist\n");
		else
			free_wp(t);
	}
  else printf("no exist.\n");
}

void display_wp(){
		WP *t = head;
		if(t == NULL)
			printf("No watchpoint\n");
		else{
			while(t != NULL){
				printf("%d\t%s\t%u\n", t->NO, t->expr, t->old_val);
				t = t->next;
			}
		}
}

void scan(){
  WP *t = head;

  while(t != NULL){
    bool success;
    uint32_t  new_val = expr(t->expr,&success);

    if(new_val != t->old_val){
			printf("Watchpoint NO.%d: %s change\n",t->NO,t->expr);
      printf("old_value = %u\n", t->old_val);
      printf("new_value = %u\n", new_val);
      t->old_val = new_val;

      nemu_state.state = NEMU_STOP;
      break;
    }
    t = t->next;
  }
}
