module lfsr(
	input clk,
	output reg [7:0] seg0,
  output reg [7:0] seg1
);
	reg [7:0] s=8'h1;

	always@(posedge clk)begin
		if(s==0) s=8'h1;
	  else s={(^s[4:2]^s[0]),s[7:1]};
	end

	always @(*) begin
    case (s/16)
        8'h0: seg1 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1: seg1 = ~8'b01100000;  // 1：b~c亮
        8'h2: seg1 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3: seg1 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4: seg1 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5: seg1 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6: seg1 = ~8'b10111110;  // 6：a,c~g亮
        8'h7: seg1 = ~8'b11100000;  // 7：a~c亮
        8'h8: seg1 = ~8'b11111110;  // 8：全亮
        8'h9: seg1 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha: seg1 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb: seg1 = ~8'b00111110;  // B：c~g亮
        8'hc: seg1 = ~8'b10011100;  // C：a,d~f亮
        8'hd: seg1 = ~8'b01111010;  // D：b~e,g亮
        8'he: seg1 = ~8'b10011110;  // E：a,d~g亮
        8'hf: seg1 = ~8'b10001110;  // F：a,e~g亮
    endcase
    
		case (s%16)
        8'h0: seg0 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1: seg0 = ~8'b01100000;  // 1：b~c亮
        8'h2: seg0 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3: seg0 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4: seg0 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5: seg0 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6: seg0 = ~8'b10111110;  // 6：a,c~g亮
        8'h7: seg0 = ~8'b11100000;  // 7：a~c亮
        8'h8: seg0 = ~8'b11111110;  // 8：全亮
        8'h9: seg0 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha: seg0 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb: seg0 = ~8'b00111110;  // B：c~g亮
        8'hc: seg0 = ~8'b10011100;  // C：a,d~f亮
        8'hd: seg0 = ~8'b01111010;  // D：b~e,g亮
        8'he: seg0 = ~8'b10011110;  // E：a,d~g亮
        8'hf: seg0 = ~8'b10001110;  // F：a,e~g亮
    endcase
end

endmodule
