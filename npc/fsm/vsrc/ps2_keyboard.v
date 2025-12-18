module ps2_keyboard(clk,resetn,ps2_clk,ps2_data,o_seg0,o_seg1,o_seg2,o_seg3,o_seg4,o_seg5);
    input clk,resetn,ps2_clk,ps2_data;
		output reg [7:0] o_seg0,o_seg1,o_seg2,o_seg3,o_seg4,o_seg5;

    reg [9:0] buffer;        // ps2_data bits
    reg [3:0] count;  // count ps2_data bits
    reg [2:0] ps2_clk_sync;

		reg [7:0] scan_code;
		reg [7:0] ascii_code;
		reg [7:0] count8;
		reg f;

    always @(posedge clk) begin
        ps2_clk_sync <=  {ps2_clk_sync[1:0],ps2_clk};
    end

    wire sampling = ps2_clk_sync[2] & ~ps2_clk_sync[1];

    always @(posedge clk) begin
        if (resetn == 0) begin // reset
            count <= 0;
        end
        else begin
            if (sampling) begin
              if (count == 4'd10) begin
                if ((buffer[0] == 0) &&  // start bit
                    (ps2_data)       &&  // stop bit
                    (^buffer[9:1])) begin      // odd  parity
                    $display("receive %x", buffer[8:1]);

										if(buffer[8:1]==8'hf0)begin
											scan_code<=0;
											f<=1;
											count8 <= count8 + 8'b1;
										end else if(f==1)begin
											scan_code<=0;
											f<=0;
										end else
										scan_code <= buffer[8:1];

                end
                count <= 0;     // for next
              end else begin
                buffer[count] <= ps2_data;  // store ps2_data
                count <= count + 3'b1;
              end
            end
        end
    end

		always@(*)begin
			case(scan_code)
				8'h45: ascii_code = 8'h30; // 0
        8'h16: ascii_code = 8'h31; // 1
        8'h1E: ascii_code = 8'h32; // 2
        8'h26: ascii_code = 8'h33; // 3
        8'h25: ascii_code = 8'h34; // 4
        8'h2E: ascii_code = 8'h35; // 5
        8'h36: ascii_code = 8'h36; // 6
        8'h3D: ascii_code = 8'h37; // 7
        8'h3E: ascii_code = 8'h38; // 8
        8'h46: ascii_code = 8'h39; // 9
        // 字母键（扫描码→ASCII：0x41-0x5A）
        8'h1C: ascii_code = 8'h41; // A
        8'h32: ascii_code = 8'h42; // B
        8'h21: ascii_code = 8'h43; // C
        8'h23: ascii_code = 8'h44; // D
        8'h24: ascii_code = 8'h45; // E
        8'h2B: ascii_code = 8'h46; // F
        8'h34: ascii_code = 8'h47; // G
        8'h33: ascii_code = 8'h48; // H
        8'h43: ascii_code = 8'h49; // I
        8'h3B: ascii_code = 8'h4A; // J
        8'h42: ascii_code = 8'h4B; // K
        8'h4B: ascii_code = 8'h4C; // L
        8'h3A: ascii_code = 8'h4D; // M
        8'h31: ascii_code = 8'h4E; // N
        8'h44: ascii_code = 8'h4F; // O
        8'h4D: ascii_code = 8'h50; // P
        8'h15: ascii_code = 8'h51; // Q
        8'h2D: ascii_code = 8'h52; // R
        8'h1B: ascii_code = 8'h53; // S
        8'h2C: ascii_code = 8'h54; // T
        8'h3C: ascii_code = 8'h55; // U
        8'h2A: ascii_code = 8'h56; // V
        8'h1D: ascii_code = 8'h57; // W
        8'h22: ascii_code = 8'h58; // X
        8'h35: ascii_code = 8'h59; // Y
        8'h1A: ascii_code = 8'h5A; // Z
        default: ascii_code = 8'd0; // 其他键ASCII为0（显示灭）
      endcase
		end

		always @(*) begin
			case (scan_code/16)
        8'h0:o_seg1 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg1 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg1 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg1 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg1 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg1 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg1 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg1 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg1 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg1 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg1 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg1 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg1 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg1 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg1 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg1 = ~8'b10001110;  // F：a,e~g亮
    endcase

		case (scan_code%16)
        8'h0:o_seg0 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg0 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg0 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg0 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg0 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg0 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg0 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg0 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg0 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg0 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg0 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg0 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg0 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg0 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg0 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg0 = ~8'b10001110;  // F：a,e~g亮
    endcase

		case(ascii_code/16)
				8'h0:o_seg3 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg3 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg3 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg3 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg3 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg3 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg3 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg3 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg3 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg3 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg3 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg3 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg3 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg3 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg3 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg3 = ~8'b10001110;  // F：a,e~g亮
    endcase

		case(ascii_code%16)
				8'h0:o_seg2 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg2 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg2 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg2 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg2 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg2 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg2 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg2 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg2 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg2 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg2 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg2 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg2 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg2 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg2 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg2 = ~8'b10001110;  // F：a,e~g亮
    endcase
	
		case(count8/16)
				8'h0:o_seg5 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg5 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg5 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg5 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg5 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg5 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg5 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg5 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg5 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg5 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg5 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg5 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg5 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg5 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg5 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg5 = ~8'b10001110;  // F：a,e~g亮
    endcase

		case(count8%16)
				8'h0:o_seg4 = ~8'b11111101;  // 0：a~f亮，g灭
        8'h1:o_seg4 = ~8'b01100000;  // 1：b~c亮
        8'h2:o_seg4 = ~8'b11011010;  // 2：a~b,d~e,g亮
        8'h3:o_seg4 = ~8'b11110010;  // 3：a~b,c~d,g亮
        8'h4:o_seg4 = ~8'b01100110;  // 4：b~c,f~g亮
        8'h5:o_seg4 = ~8'b10110110;  // 5：a,c~d,f~g亮
        8'h6:o_seg4 = ~8'b10111110;  // 6：a,c~g亮
        8'h7:o_seg4 = ~8'b11100000;  // 7：a~c亮
        8'h8:o_seg4 = ~8'b11111110;  // 8：全亮
        8'h9:o_seg4 = ~8'b11110110;  // 9：a~d,f~g亮
        8'ha:o_seg4 = ~8'b11101110;  // A：a~c,e~g亮
        8'hb:o_seg4 = ~8'b00111110;  // B：c~g亮
        8'hc:o_seg4 = ~8'b10011100;  // C：a,d~f亮
        8'hd:o_seg4 = ~8'b01111010;  // D：b~e,g亮
        8'he:o_seg4 = ~8'b10011110;  // E：a,d~g亮
        8'hf:o_seg4 = ~8'b10001110;  // F：a,e~g亮
    endcase


	 
		if(scan_code==0)begin
			 	o_seg0 = ~8'b00000000;
			 	o_seg1 = ~8'b00000000;
			 	o_seg2 = ~8'b00000000;
			 	o_seg3 = ~8'b00000000;
			end
end


endmodule
