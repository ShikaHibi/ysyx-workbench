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
  if (!fp) {
    fprintf(stderr, "错误：无法打开 input 文件（路径：%s）\n", input_path);
    perror("fopen failed"); // 打印系统错误（如文件不存在）
    return 1; // 终止程序，避免后续崩溃
  }

  // ========== 关键修改3：堆分配line缓冲区（避免栈溢出） ==========
  size_t buf_size = 1024 * 1024; // 1MB缓冲区
  char *line = malloc(buf_size);
  if (!line) {
    fprintf(stderr, "错误：内存分配失败！\n");
    fclose(fp);
    return 1;
  }

  int test_count = 0;    // 总测试用例数
  int fail_count = 0;    // 失败用例数

  // ========== 逐行读取测试用例 ==========
  while (fgets(line, buf_size, fp)) {
    // 清理换行符（兼容Windows/Linux）
    line[strcspn(line, "\n\r")] = '\0';
    if (strlen(line) == 0) continue;

    test_count++;

    // 分割预期结果
    char *result_str = strtok(line, " ");
    if (!result_str) {
      fprintf(stderr, "第 %d 行：无预期结果，跳过\n", test_count);
      fail_count++;
      continue;
    }

    // 分割表达式（保留所有剩余内容）
    char *expr_str = strtok(NULL, "");
    if (!expr_str || strlen(expr_str) == 0) {
      fprintf(stderr, "第 %d 行：无表达式，跳过\n", test_count);
      fail_count++;
      continue;
    }

    // 转换预期结果（检查有效性）
    char *endptr;
    unsigned long expected = strtoul(result_str, &endptr, 10);
    if (*endptr != '\0') { // 非纯数字，转换失败
      fprintf(stderr, "第 %d 行：预期结果 '%s' 不是有效数字，跳过\n", test_count, result_str);
      fail_count++;
      continue;
    }

    // ========== 调用expr()求值（此时ISA已初始化，不会段错） ==========
    bool success;
    word_t actual_val = expr(expr_str, &success);
    unsigned int actual = (unsigned int)actual_val;

    // 对比结果并输出
    if (!success || actual != (unsigned int)expected) {
      fail_count++;
      printf("【失败】第 %d 个用例\n", test_count);
      printf("  预期结果：%u\n", (unsigned int)expected);
      printf("  实际结果：%u\n", actual);
      printf("  表达式：%s\n\n", expr_str);
    }
  }

  // ========== 测试统计 & 资源清理 ==========
  printf("========== 测试结果 ==========\n");
  printf("总测试用例数：%d\n", test_count);
  printf("失败用例数：%d\n", fail_count);
  printf("成功率：%.2f%%\n", test_count == 0 ? 0.0 : (test_count - fail_count)*100.0 / test_count);

  // 释放堆内存（避免内存泄漏）
  free(line);
  // 关闭文件
  fclose(fp);












  /* Start engine. */
  engine_start();

  return is_exit_status_bad();
}
