module encode(  // 8-3高位优先译码器
  input  [7:0] x,
  input  en,//使能
  output reg [2:0]y,
	output reg in,//输入指示灯
	output reg [7:0]seg0
	);

  integer i;
  
	always @(*) begin
		in = 0;
    if (en) begin
      y = 0;
      for( i = 0; i <= 7; i = i+1)//从低位开始
				if(x[i] == 1) begin
				 	y = i[2:0];
					in = 1;
				end
    end
		else begin
			y = 0;	
			if(x!=0) in=1;
		end

		case(y)
			3'd0:seg0 = ~8'b11111101;
			3'd1:seg0 = ~8'b01100000;
			3'd2:seg0 = ~8'b11011010;
			3'd3:seg0 = ~8'b11110010;
			3'd4:seg0 = ~8'b01100110;
			3'd5:seg0 = ~8'b10110110;
			3'd6:seg0 = ~8'b10111110;
			3'd7:seg0 = ~8'b11100000;
		endcase
		
  end

endmodule
