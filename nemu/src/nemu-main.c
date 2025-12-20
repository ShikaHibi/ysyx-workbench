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

#include <common.h>



#include "monitor/sdb/sdb.h"



void init_monitor(int, char *[]);
void am_init_monitor();
void engine_start();
int is_exit_status_bad();


int main(int argc, char *argv[]) {	
  /* Initialize the monitor. */
#ifdef CONFIG_TARGET_AM
  am_init_monitor();
#else
  init_monitor(argc, argv);
#endif	





	const char *input_path = "/home/hibi/ysyx-workbench/nemu/tools/gen-expr/input";
  FILE *fp = fopen(input_path, "r");
  
  size_t buf_size = 1024 * 1024;
  char *line = malloc(buf_size);

  int test_count = 0;    // 总测试用例数
	int fail_count = 0;

  //逐行读取测试用例
  while (fgets(line, buf_size, fp)) {
    //清理换行符
    line[strcspn(line, "\n\r")] = '\0';
    if (strlen(line) == 0) continue;

    test_count++;

    char *result_str = strtok(line, " ");
   

    char *expr_str = strtok(NULL, "");
    

    char *endptr;
    unsigned long expected = strtoul(result_str, &endptr, 10);
    

    bool success;
    word_t actual_val = expr(expr_str, &success);
    unsigned int actual = (unsigned int)actual_val;

    if (!success || actual != (unsigned int)expected) {
			fail_count++;
      printf("【失败】第 %d 个用例\n", test_count);
      printf("  预期结果：%u\n", (unsigned int)expected);
      printf("  实际结果：%u\n", actual);
      printf("  表达式：%s\n\n", expr_str);
    }
  }

  printf("========== 测试结果 ==========\n");
  printf("总测试用例数：%d\n", test_count);
  printf("失败用例数：%d\n", fail_count);
  printf("成功率：%.2f%%\n", test_count == 0 ? 0.0 : (test_count - fail_count)*100.0 / test_count);

  free(line);
  fclose(fp);












  /* Start engine. */
  engine_start();

  return is_exit_status_bad();
}
