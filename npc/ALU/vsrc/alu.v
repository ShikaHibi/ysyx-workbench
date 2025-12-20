module alu (//操作数是补码！
    input  wire [3:0]  a,
    input  wire [3:0]  b,
    input  wire [2:0]  s,
    output reg [3:0]   y,
    output reg         zero,//结果为零
    output reg         over,//溢出
    output reg         c  //进位
);

	wire [3:0] b_neg;
	assign b_neg = ~b + 1'b1;//补码
	
	always@(*)begin
		case(s)
			3'b000:begin
				{c,y}=a+b;
				over=(a[3]==b[3] && y[3]!=a[3]);
				zero=(y==0);
			end
			3'b001:begin
				{c, y} = a + b_neg;
				c = ~c;
				over = (a[3] != b[3]) && (y[3] != a[3]);  
				zero = (y == 4'b0000);
			end
			3'b010:begin
				y=~a;
				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
			3'b011:begin
				y=a&b;
				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
			3'b100:begin
				y=a|b;
				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
			3'b101:begin
				y=a^b;
				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
			3'b110:begin
				if(a[3] & ~b[3]) y=4'b0001;//a>b-->1
				else if(a[3]^~b[3])
					y=((a[3]==1)? b[2:0]<a[2:0]:b[2:0]>a[2:0])? 4'b0001:4'b0000;
				else y=4'b000;

				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
			3'b111:begin
				y=(a==b)? 4'b0001 : 4'b0000;
				over=0;
				c=0;
				zero = (y == 4'b0000);
			end
		endcase
	end

	endmodule

