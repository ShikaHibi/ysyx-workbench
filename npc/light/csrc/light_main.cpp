#include <verilated.h>
#include "Vlight.h"  // Verilator生成的顶层模块头文件（Vlight对应light模块）
#include <nvboard.h>

// 声明引脚绑定函数（参数为顶层模块指针）
void nvboard_bind_all_pins(Vlight* top);

// 单时钟周期：生成clk的0→1跳变，驱动RTL更新
void single_cycle(Vlight* top) {
  top->clk = 0;  // 时钟低电平
  top->eval();   // 评估低电平状态
  top->clk = 1;  // 时钟高电平
  top->eval();   // 评估高电平状态（触发posedge clk）
}

// 复位函数：高电平复位，持续n个时钟周期
void reset(Vlight* top, int n) {
  top->rst = 1;  // 复位有效
  while (n-- > 0) {
    single_cycle(top);  // 执行n个周期复位
  }
  top->rst = 0;  // 复位释放
}

int main(int argc, char**argv) {
  // 初始化Verilator和NVBoard
  Vlight* top = new Vlight;  // 实例化流水灯模块
  nvboard_init();            // 初始化NVBoard
  nvboard_bind_all_pins(top); // 绑定引脚

  // 复位10个周期（确保模块初始状态正确）
  reset(top, 10);

  // 仿真循环：持续推进时钟，更新NVBoard显示
  while (1) {
    single_cycle(top);  // 推进一个时钟周期（LED状态可能更新）
    nvboard_update();   // 更新NVBoard显示（刷新LED状态）
  }

  nvboard_quit();
  delete top;
  return 0;
}
