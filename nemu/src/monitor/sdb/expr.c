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

#include <isa.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>

#include <memory/vaddr.h>
#include <memory/paddr.h>

enum {
  TK_NOTYPE = 256, TK_EQ,

  /* TODO: Add more token types */
	TK_NEG,TK_POS,TK_DEREF,
	TK_NEQ,
 	TK_G,TK_L,TK_GE,TK_LE,
	TK_AND,TK_OR,
	TK_NUM,
	TK_REG,
};

static struct rule {
  const char *regex;
  int token_type;
} rules[] = {

  /* TODO: Add more rules.
   * Pay attention to the precedence level of different rules.
   */

  {" +", TK_NOTYPE},    // spaces
  {"\\+", '+'},         // plus
  {"==", TK_EQ},        // equal
	
	{"\\-", '-'},{"\\*", '*'},{"\\/", '/'},
	{"!=", TK_NEQ},
	{"\\(", '('}, {"\\)", ')'},
	{"<", TK_L}, {">", TK_G}, {"<=", TK_LE}, {">=", TK_GE},
	{"&&", TK_AND}, {"\\|\\|", TK_OR},

	{"(0[xX][0-9A-Fa-f]+|\\b[0-9]+\\b)", TK_NUM},

	{"\\$\\w+", TK_REG},
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

static Token tokens[1024 * 1024] __attribute__((used)) = {};
static int nr_token __attribute__((used))  = 0;

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);

        position += substr_len;

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */

				if(rules[i].token_type == 256)
				 	break;

				tokens[nr_token].type = rules[i].token_type;

        switch (rules[i].token_type) {
					case TK_NUM: case TK_REG:
						strncpy(tokens[nr_token].str, substr_start, substr_len);
						tokens[nr_token].str[substr_len] = '\0';
						break;

					case '+': case '-': case '*':  
						if(nr_token == 0 || !(tokens[nr_token - 1].type == ')' || tokens[nr_token - 1].type == TK_NUM || tokens[nr_token - 1].type == TK_REG)){
							switch(rules[i].token_type){
								case '+': tokens[nr_token].type = TK_POS; break;//正号
								case '-': tokens[nr_token].type = TK_NEG; break;//负号
								case '*': tokens[nr_token].type = TK_DEREF; break;//指针
							}
						}
					break;
        }
				nr_token++;
        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

int pos(int p,int q){
	int position = 0;
	int f = 0;
	int befor = 0;

	for(int i=p;i<=q;i++){
		if(tokens[i].type == TK_NUM || tokens[i].type == TK_REG)
			continue;
		else if(tokens[i].type == '(')
			f++;
		else if(tokens[i].type == ')'){
			if(f < 1) return -1;
			else f--;
		}
		else{
			if(f >= 1) continue;
			
			int now = 0;

			switch(tokens[i].type){
				case TK_POS: case TK_NEG: case TK_DEREF: 
					now = 1; break;
				case '*': case '/':
				 	now = 2; break;
				case '+': case '-':
				 	now = 3; break;
				case TK_G: case TK_L: case TK_GE: case TK_LE:
				 	now = 4; break;
				case TK_EQ: case TK_NEQ:
				 	now = 5; break;
				case TK_AND:
				 	now = 6; break;
				case TK_OR: 
					now = 7; break;
				default: assert(0);
			}	

			if(now >= befor){
				position = i;
				befor = now;
			}
		}
	}
	if(f!=0) return -1;
	//printf("%d",position);
	return position;
}


bool check_parentheses(int p, int q){
	if(tokens[p].type == '(' && tokens[q].type == ')'){
		int n=0;
		for(int i = p; i <= q; i++){
			if(tokens[i].type == '(') n++;
			else if(tokens[i].type == ')') n--;
			if(n == 0){
				if(i == q) return true;
				else return false;
			}
		}
	}
	return false;
}


uint32_t eval(int p,int q,bool *success) {
	*success = true;
  if (p > q){
    /* Bad expression */
		*success = false;
		return 0;
  }
  else if (p == q){
    /* Single token.
     * For now this token should be a number.
     * Return the value of the number.
     */
		if(tokens[p].type != TK_NUM && tokens[p].type != TK_REG){
			*success = false;
			return 0;
		}else{
			if(tokens[p].type == TK_NUM){
				if(strncmp("0x", tokens[p].str, 2) == 0 || strncmp("0X", tokens[p].str, 2) == 0)// 比较前两个
					return strtol(tokens[p].str, NULL, 16);
				else
					return strtol(tokens[p].str, NULL, 10);
			}else{
				uint32_t reg_val = isa_reg_str2val(tokens[p].str, success);
        if (!(*success)) {
            printf("Error: invalid register name '%s'\n", tokens[p].str);
            return 0;
        }
        return reg_val;
			}
		}
	}
  else if (check_parentheses(p, q) == true) {
    /* The expression is surrounded by a matched pair of parentheses.
     * If that is the case, just throw away the parentheses.
     */
    return eval(p + 1, q - 1, success);
  }
  else {
    int op = pos(p,q);  //the position of 主运算符 in the token expression;

		if(op == -1){
			*success = false;
			return 0;
		}
		
		bool s1,s2;

		uint32_t val1 = eval(p, op - 1, &s1);
    uint32_t val2 = eval(op + 1, q, &s2);

		if(!s2){
			*success = false;
			return 0;
		}
		if(!s1){
			switch(tokens[op].type){
				case TK_POS: return val2;
				case TK_NEG: return -val2;
										 
				case TK_DEREF: return vaddr_read(val2,4);

				default: *success = false; return 0;
			}
		}

    switch (tokens[op].type) {
      case '+': return val1 + val2;
      case '-': return val1 - val2;
			case '*': return val1 * val2;

			case '/': if(val2 == 0){*success = false; return 0;}
								else return val1 / val2;

			case TK_EQ: return val1 == val2;
		  case TK_NEQ: return val1 != val2;
			case TK_G: return val1 > val2;
			case TK_L: return val1 < val2;
			case TK_GE:	return val1 >= val2;
			case TK_LE: return val1 <= val2;
			case TK_AND: return val1 && val2;
			case TK_OR: return val1 || val2;
      default: assert(0);
    }
  }
	return 0;
}	


word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }

	uint32_t result = eval(0,nr_token-1,success);
	return result;

  /* TODO: Insert codes to evaluate the expression. */
}
