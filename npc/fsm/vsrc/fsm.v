module fsm(
	input clk,
	input rst,
	input ps2_clk,
	input ps2_data,
	output [7:0] seg0,
  output [7:0] seg1,
  output [7:0] seg2,
  output [7:0] seg3,
  output [7:0] seg4,
  output [7:0] seg5
);



ps2_keyboard my_keyboard(
    .clk(clk),
    .resetn(~rst),
    .ps2_clk(ps2_clk),
    .ps2_data(ps2_data),
		.o_seg0(seg0),
		.o_seg1(seg1),
		.o_seg2(seg2),
		.o_seg3(seg3),
		.o_seg4(seg4),
		.o_seg5(seg5)
);





endmodule
