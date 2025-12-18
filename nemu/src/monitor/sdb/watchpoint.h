#ifndef WATCHPOINT_H 
#define WATCHPOINT_H

#include <stdint.h> 
#include <stdbool.h>
#include <common.h>

typedef struct watchpoint WP;

#define NR_WP 32

void init_wp_pool(void);

WP* new_wp(void);

void free_wp(WP *wp);

void set(char *EXPR,uint32_t val);

void delete_wp(int n);

void display_wp();

void scan(void);

#endif
