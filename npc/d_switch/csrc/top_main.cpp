#include <verilated.h>       // Verilator核心头文件
#include "Vtop.h"           // Verilator生成的顶层模块头文件（Vtop对应RTL顶层模块top）
#include <nvboard.h>        // NVBoard API头文件

void nvboard_bind_all_pins(Vtop* dut);

int main(int argc, char**argv) {
  Verilated::commandArgs(argc, argv);

  Vtop *dut = new Vtop;

  //绑定引脚
  nvboard_bind_all_pins(dut);  

  nvboard_init();

  while (1) {  

    dut->eval();  //更新RTL内部状态和输出端口（L1）

    nvboard_update();  // 刷新窗口显示，处理输入事件

  }

  nvboard_quit();  
  delete dut;     
  return 0;
}
