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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <string.h>

// this should be enough
static char buf[65536] = {};
static char code_buf[65536 + 128] = {}; // a little larger than `buf`
static char *code_format =
"#include <stdio.h>\n"
"int main() { "
"  unsigned result = %s; "
"  printf(\"%%u\", result); "
"  return 0; "
"}";

//定义最大递归深度
#define MAX_DEPTH 100

int offset = 0;

uint32_t choose(uint32_t n){
	return rand() % n; //0~n-1
}

void gen_num(){
	int num = 0;
	while(1){
		num = rand() % 100;
	if(num!=0) break;
	}

	int r=num/10;
	int type = 0;
	char c_num1 = num/10 + '0';
	char c_num2 = num%10 + '0';

	if(r==0) type = 1;
	else type = 2;

	while(type){
		if(type==2){ 
			buf[offset] = c_num1;
		  offset++;
			type--;
		}else{
			buf[offset] = c_num2;
			offset++;
			type--;
		}
	}
}

void gen(char c){
	buf[offset] = c;
	offset++;
}

void gen_rand_op(){
	char op[4] = {'+', '-', '*', '/'};

	int n = rand() % 4;
	buf[offset] = op[n];
	offset++;
}

static void gen_rand_expr(int depth) {
	if(offset > 65000 || depth >= MAX_DEPTH){ 
		gen_num();
		return;
	}

  switch (choose(3)) {
    case 0: gen_num(); break;
    case 1: gen('('); gen_rand_expr(depth + 1); gen(')'); break;
    default: gen_rand_expr(depth + 1); gen_rand_op(); gen_rand_expr(depth + 1); break;
  }
}

int main(int argc, char *argv[]) {
  int seed = time(0);
  srand(seed);
  int loop = 1;
  if (argc > 1) {
    sscanf(argv[1], "%d", &loop);
  }
  int i;
  for (i = 0; i < loop; i ++) {

		offset = 0;
		memset(buf, 0, sizeof(buf));

    gen_rand_expr(0);

    sprintf(code_buf, code_format, buf);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);
    fclose(fp);

    int ret = system("gcc -Wall -Werror -Wdiv-by-zero /tmp/.code.c -o /tmp/.expr >/dev/null 2>&1"); //开启 -Wall -Werror,将除0警告转为编译错误
    if (ret != 0) continue;

    fp = popen("/tmp/.expr", "r");
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);
    pclose(fp);

    printf("%u %s\n", result, buf);
  }
  return 0;
}
