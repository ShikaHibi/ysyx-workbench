#include <verilated.h>       // Verilator核心头文件
#include "Vselect.h"           // Verilator生成的顶层模块头文件（Vtop对应RTL顶层模块top）
#include <nvboard.h>        // NVBoard API头文件

void nvboard_bind_all_pins(Vselect* top);

int main(int argc, char**argv) {
  Verilated::commandArgs(argc, argv);

  Vselect* top= new Vselect;

  // 3. 绑定引脚（关键：必须在nvboard_init前执行，将RTL信号与NVBoard引脚关联）
  nvboard_bind_all_pins(top);  // 调用自动生成的绑定函数（或手动绑定函数）

  nvboard_init();

  while (1) {  

    top->eval();  // Verilator的评估函数，更新RTL内部状态和输出端口（L1）

    nvboard_update();  // 核心：刷新窗口显示，处理输入事件（如鼠标点击开关）

  }

  nvboard_quit();  // 销毁NVBoard窗口和资源
  delete top;      // 释放RTL模块实例
  return 0;
}

