#include <verilated.h>       // Verilator核心头文件
#include "Vencode.h"           // Verilator生成的顶层模块头文件（Vtop对应RTL顶层模块top）
#include <nvboard.h>        // NVBoard API头文件

void nvboard_bind_all_pins(Vencode* top);

int main(int argc, char**argv) {
  Verilated::commandArgs(argc, argv);

  Vencode* top= new Vencode;

  nvboard_bind_all_pins(top);  // 调用自动生成的绑定函数（或手动绑定函数）

  nvboard_init();

  while (1) {  

    top->eval();  

    nvboard_update();

  }

  nvboard_quit();  
  delete top;     
  return 0;
}
