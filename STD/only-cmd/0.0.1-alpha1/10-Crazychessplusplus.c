/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chess_main_h
#define chess_main_h
#include<time.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define Crazyhouseplusplus_Use_ANSI 1
#define Crazyhouseplusplus_Input_end '\n'
#define Crazyhouseplusplus_file_name_lenth 69
#define Crazyhouseplusplus_file_name \
	"Crazyhouseplusplus_save[%Y-%m-%d+%H-%M-%S].Crazyhouseplusplus_file"
#define __DEBUG__ 0
enum Chesspiece
{
	C=0,
	K=+1,Q=+2,R=+3,N=+4,B=+5,P=+6,
	k=-1,q=-2,r=-3,n=-4,b=-5,p=-6
};
enum Auto_Check_Cmate_check
{
	White_C=+1,Black_C=-1,
	both_iC=+2,both_uC=-2,
	Give_UP=+1,GetHalf=+2,
	isCheck=+3
};
FILE*Crazyhouseplusplus_file=NULL;
size_t Step=0,Step_n=10,Step_now=0,MODE=0;
unsigned char Pawn=255,only_save_Coding=0;
unsigned char (*Step_Save)[75];
signed char Chessboard[8][8]={0},Cheak_Chessboard[8][8];
signed char Crazyhouse_piece_W[5]={0},Crazyhouse_piece_B[5]={0};
const signed char const_Chessboard[8][8]=
{
	{r,n,b,q,k,b,n,r},
	{p,p,p,p,p,p,p,p},
	{C,C,C,C,C,C,C,C},
	{C,C,C,C,C,C,C,C},
	{C,C,C,C,C,C,C,C},
	{C,C,C,C,C,C,C,C},
	{P,P,P,P,P,P,P,P},
	{R,N,B,Q,K,B,N,R}
};
static inline void clear()
{
	Pawn=255,Step=0,Step_n=10,Step_now=0,MODE=0,only_save_Coding=0;
	memset(Crazyhouse_piece_W,0,sizeof(Crazyhouse_piece_W));
	memset(Crazyhouse_piece_B,0,sizeof(Crazyhouse_piece_B));
	memcpy(Chessboard,const_Chessboard,sizeof(const_Chessboard));
}
void which_chesspiece(unsigned char line,unsigned char row)
{
	switch(Chessboard[line][row])
	{
		case Q: ++Crazyhouse_piece_B[0];break;
		case R: ++Crazyhouse_piece_B[1];break;
		case N: ++Crazyhouse_piece_B[2];break;
		case B: ++Crazyhouse_piece_B[3];break;
		case P: ++Crazyhouse_piece_B[4];break;
		case q: ++Crazyhouse_piece_W[0];break;
		case r: ++Crazyhouse_piece_W[1];break;
		case n: ++Crazyhouse_piece_W[2];break;
		case b: ++Crazyhouse_piece_W[3];break;
		case p: ++Crazyhouse_piece_W[4];break;
		default:break;
	}
}
void include_Chessboard_Coding_fun(unsigned char*input)
{
	clear();
	for(signed char i=0;i<8;++i)
	{
		for(signed char j=0;j<8;++j)
		{
			switch(input[i*8+j])
			{
				case'K': Chessboard[i][j]=K;break;
				case'Q': Chessboard[i][j]=Q;break;
				case'R': Chessboard[i][j]=R;break;
				case'N': Chessboard[i][j]=N;break;
				case'B': Chessboard[i][j]=B;break;
				case'P': Chessboard[i][j]=P;break;
				case'k': Chessboard[i][j]=k;break;
				case'q': Chessboard[i][j]=q;break;
				case'r': Chessboard[i][j]=r;break;
				case'n': Chessboard[i][j]=n;break;
				case'b': Chessboard[i][j]=b;break;
				case'p': Chessboard[i][j]=p;break;
				default: Chessboard[i][j]=C;break;
			}
		}
	}
	for(unsigned char i=0;i<5;++i) Crazyhouse_piece_W[i]=input[64+i];
	for(unsigned char i=0;i<5;++i) Crazyhouse_piece_B[i]=input[69+i];
}
unsigned char*output_Chessboard_Coding_fun()
{
	static unsigned char output_Chessboard_Coding[75]={0};
	for(unsigned char i=0;i<8;++i)
	{
		for(unsigned char j=0;j<8;++j)
		{
			switch(Chessboard[i][j])
			{
				case K:  output_Chessboard_Coding[i*8+j]='K';break;
				case Q:  output_Chessboard_Coding[i*8+j]='Q';break;
				case R:  output_Chessboard_Coding[i*8+j]='R';break;
				case N:  output_Chessboard_Coding[i*8+j]='N';break;
				case B:  output_Chessboard_Coding[i*8+j]='B';break;
				case P:  output_Chessboard_Coding[i*8+j]='P';break;
				case k:  output_Chessboard_Coding[i*8+j]='k';break;
				case q:  output_Chessboard_Coding[i*8+j]='q';break;
				case r:  output_Chessboard_Coding[i*8+j]='r';break;
				case n:  output_Chessboard_Coding[i*8+j]='n';break;
				case b:  output_Chessboard_Coding[i*8+j]='b';break;
				case p:  output_Chessboard_Coding[i*8+j]='p';break;
				default: output_Chessboard_Coding[i*8+j]='#';break;
			}
		}
	}
	for(unsigned char i=0;i<5;++i) output_Chessboard_Coding[64+i]=Crazyhouse_piece_W[i];
	for(unsigned char i=0;i<5;++i) output_Chessboard_Coding[69+i]=Crazyhouse_piece_B[i];
	output_Chessboard_Coding[74]='\0';
	return output_Chessboard_Coding;
}
void SAVE_STEP()
{
	if(Step_now==Step_n||Step_now==0)
		Step_Save=(unsigned char(*)[75])realloc(Step_Save,(Step_n*=2)*sizeof(*Step_Save));
	if(!Step_Save)exit(1);
	memcpy(Step_Save[Step_now++],output_Chessboard_Coding_fun(),75);
}
void Undo_Step(size_t input)
{
	if(input>Step_now)return;
	include_Chessboard_Coding_fun(Step_Save[Step_now-input]);
}
void DELT_STEP()
{
	free(Step_Save);
	Step_Save=NULL;
	Step_n=0,Step_now=0;
}
unsigned char is_check(unsigned char DPP)
{
	#define C(x,y) (DPP?x:y)
	signed char i,j;
	for(i=0;i<=7;++i)
		for(j=0;j<=7;++j)
			if(Chessboard[i][j]==C(K,k))
			{
				if( DPP)if(Cheak_Chessboard[i][j]==Black_C||Cheak_Chessboard[i][j]==both_iC)return 1;
				if(!DPP)if(Cheak_Chessboard[i][j]==White_C||Cheak_Chessboard[i][j]==both_iC)return 1;
			}
	return 0;
	#undef C
}
static inline char*get_time(char*output)
{
	time_t time_v;
	struct tm*S_time;
	time(&time_v);
	S_time=localtime(&time_v);
	strftime(output,Crazyhouseplusplus_file_name_lenth,Crazyhouseplusplus_file_name,S_time);
	return output;
}
static inline unsigned char is_Y_N(unsigned char*input)
{
	switch(*input)
	{
		case'Y':case'y':case'1':*input='Y';return 1;
		case'N':case'n':case'0':*input='N';return 2;
		default:return 0;
	}
}
static inline void open_file()
{
	char*output=(char*)malloc(sizeof(char)*Crazyhouseplusplus_file_name_lenth);
	Crazyhouseplusplus_file=fopen(get_time(output),"a");
	free(output);
	output=NULL;
	if(!Crazyhouseplusplus_file)
	{perror("__Can not open FILE__");exit(404);}
}
static inline void flushfile()
{
	if(Crazyhouseplusplus_file)
		fflush(Crazyhouseplusplus_file);
	fflush(stdout);
}
static inline void closefile()
{
	if(!Crazyhouseplusplus_file)return;
	fclose(Crazyhouseplusplus_file);
	Crazyhouseplusplus_file=NULL;
}
unsigned char repare()
{
	unsigned char input,output;
	size_t lenth=75;
	#define YN "(Y;y;1/N;n;0):"
	unsigned char*inputs=(unsigned char*)malloc(sizeof(unsigned char)*lenth),*winputs;(void)winputs;
	printf("fast begin?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y')
	{
		#if __DEBUG__==0
		open_file();
		clear();
		while(getchar()!='\n');
		return 0;
		#elif __DEBUG__==1
		clear();
		while(getchar()!='\n');
		return 1;
		#endif
	}
	printf("save?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y')
	{
		#if 0
		printf("input Storage Address:");fflush(stdout);
		for(size_t i=0;i!=(size_t)-1;++i)
		{
			input=getchar();
			if(input!='\n')inputs[i]=input;
			else           inputs[i]='\0',i=-2;
			if(i==lenth-1&&inputs[i]!='\0')
			{
				lenth*=1.5;
				winputs=(unsigned char*)realloc(inputs,lenth*sizeof(unsigned char));
				if(!winputs)exit(1);
				inputs=winputs;
			}
		}
		#endif
		open_file();
	}
	printf("only save Coding?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y') only_save_Coding=1;
	printf("Change the board direction?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='N')
	{
		printf("Use the white pieces board?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')output=1;else output=2;
	}
	output=0;
	printf("New begin?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	clear();
	if(input=='N')
	{
		#if 0
		lenth=75;
		winputs=(unsigned char*)realloc(inputs,lenth*sizeof(unsigned char));
		if(!winputs)exit(1);
		inputs=winputs;
		#endif
		scanf("%74s",inputs);
		include_Chessboard_Coding_fun(inputs);
	}
	#undef YN
	free(inputs);inputs=NULL;
	while(getchar()!='\n');
	return output;
}
void GG()
{
	unsigned char input;
	#define YN "(Y;y;1/N;n;0):"
	if(!Crazyhouseplusplus_file)
	{
		printf("save(only Coding)?" YN);
		fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')
		{
			open_file();
			for(size_t i=0;i<Step_now;++i)
				fprintf(Crazyhouseplusplus_file,"%s\n",Step_Save[i]);
			closefile();
		}
	}
	closefile();
	DELT_STEP();
	#undef YN
}
unsigned end(unsigned char input)
{
	if(!input)return 0;
	printf("input 'A'again or 'E'end:");fflush(stdout);
	do{input=getchar();}while(input!='A'&&input!='E'&&input!='a'&&input!='e');
	if(input=='E'||input=='e')return 1;
	GG();return 2;
}
#endif
#ifndef chess_main_buffer_h
#define chess_main_buffer_h
static char input_buffer[32]={0};
void clear_chessin()
{
	memset(input_buffer,0,sizeof(input_buffer));
}
static inline unsigned char isLetter(unsigned char input)
{
	if(input<'A'||(input<'a'&&input>'Z')||input>'z')
		return 0;
	return 1;
}
static inline unsigned char isChessboardLetter(unsigned char input,unsigned char mode)
{
	if(mode=='A')
		if((input>='1'&&input<='9')||(input>='a'&&input<='h'))
			return 1;
	if(mode=='N')
		if(input>='1'&&input<='9')return 1;
	if(mode=='L')
		if(input>='a'&&input<='h')return 1;
	return 0;
}
static inline unsigned char isChessLetter(unsigned char input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':case'P':return 1;
		default:                                        return 0;
	}
}
static inline unsigned char isOtherLetter(unsigned char input)
{
	switch(input)
	{
		case'O':case'G':case'1':case'x':return 1;
		default:                        return 0;
	}
}
void getchar_to_input_buffer()
{
	clear_chessin();
	unsigned char input,i=0;
	do{input=getchar();}while(!isChessLetter(input)&&!isChessboardLetter(input,'L')&&!isOtherLetter(input));
	if(isChessboardLetter(input,'L'))
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		input=getchar();
		if(input!=Crazyhouseplusplus_Input_end)
		{
			if(input!='-')
				do{input=getchar();}while(input!='-'&&input!=Crazyhouseplusplus_Input_end);
			if(input==Crazyhouseplusplus_Input_end)return;
			input_buffer[i++]=input;
			do{input=getchar();}while(input!='R'&&input!='Q'&&input!='r'&&input!='q');
			input_buffer[i++]=input;
		}
		else ungetc(input,stdin);
	}
	else if(isChessLetter(input))
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='@'&&input!='x'&&!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
	}
	else if(input=='G')
	{
		#if 0
		static unsigned char GiveUP[6]={'i','v','e',' ','u','p'};
		input_buffer[i++]=input;
		for(signed char j=0;i<=5;++j)
		{
			do{input=getchar();}while
			(input!=GiveUP[j]&&input!=GiveUP[j]+'A'-'a');
			input_buffer[i++]=input;
		}
		#else
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='G'&&input!='g');
		input_buffer[i++]=input;
		#endif
	}
	else if(input=='1')
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='/');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='2');
	}
	#if 0
	else if(input=='O')
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='-');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='O');
		input_buffer[i++]=input;
		input=getchar();
		if(input=='\n')return;
		do{input=getchar();}while(input!='-');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='O');
		input_buffer[i++]=input;
	}
	#endif
}
char getchar_()
{
	char output;
	output=input_buffer[0];
	memmove(input_buffer,input_buffer+1,sizeof(input_buffer)-1);
	return output;
}
void ungetc_(char input)
{
	memmove(input_buffer+1,input_buffer,sizeof(input_buffer)-1);
	input_buffer[0]=input;
}
#endif
#ifndef chessk_h
#define chessk_h
#define C(x,y) (DPP?x:y)
void Check_check();
unsigned char KR_castling(unsigned char DPP,unsigned char Kposition,unsigned char Rposition)
{
	const unsigned char Kline=7-Kposition%10,Krow=Kposition/10;
	const unsigned char Rline=7-Rposition%10,Rrow=Rposition/10;
	#define AC_check(x,y) (Cheak_Chessboard[x][y]==C(Black_C,White_C)||Cheak_Chessboard[x][y]==both_iC)
	if(Chessboard[Kline][Krow]!=C(K,k)||Chessboard[Rline][Rrow]!=C(R,r))goto ERROR;
	Chessboard[Rline][Rrow]=C;
	if(Kline==Rline)
	{
		if(Krow>Rrow)
		{
			if(Krow-2<0||AC_check(0,-2)||AC_check(0,-1))goto ERROR;
			else if(Chessboard[Kline][Krow-1]==C&&Chessboard[Kline][Krow-2]==C)
			{
				Chessboard[Kline][Krow+0]=C;
				Chessboard[Kline][Krow-2]=C(K,k);
				Chessboard[Rline][Krow-1]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Krow<Rrow)
		{
			if(Krow+2>7||AC_check(0,+2)||AC_check(0,+1))goto ERROR;
			else if(Chessboard[Kline][Krow+1]==C&&Chessboard[Kline][Krow+2]==C)
			{
				Chessboard[Kline][Krow+0]=C;
				Chessboard[Kline][Krow+2]=C(K,k);
				Chessboard[Rline][Krow+1]=C(R,r);
			}
			else goto ERROR;
		}
	}
	else if(Krow==Rrow)
	{
		if(Kline>Rline)
		{
			if(Kline-2<0||AC_check(-1,0)||AC_check(-2,0))goto ERROR;
			else if(Chessboard[Kline-1][Krow]==C&&Chessboard[Kline-2][Krow]==C)
			{
				Chessboard[Kline+0][Krow]=C;
				Chessboard[Kline-2][Krow]=C(K,k);
				Chessboard[Kline-1][Rrow]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Kline<Rline)
		{
			if(Kline+2>7||AC_check(+1,0)||AC_check(2,0))goto ERROR;
			else if(Chessboard[Kline+1][Krow]==C&&Chessboard[Kline+2][Krow]==C)
			{
				Chessboard[Kline+0][Krow]=C;
				Chessboard[Kline+2][Krow]=C(K,k);
				Chessboard[Kline+1][Rrow]=C(R,r);
			}
			else goto ERROR;
		}
	}
	else if(abs(Kline-Rline)==abs(Krow-Rrow))
	{
		if(Kline>Rline&&Krow>Rrow)
		{
			if(Kline-2<0||Krow-2<0||AC_check(-1,-1)||AC_check(-2,-2))goto ERROR;
			else if(Chessboard[Kline-1][Krow-1]==C&&Chessboard[Kline-2][Krow-2]==C)
			{
				printf("ok");
				Chessboard[Kline+0][Krow+0]=C;
				Chessboard[Kline-2][Krow-2]=C(K,k);
				Chessboard[Kline-1][Krow-1]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Kline>Rline&&Krow<Rrow)
		{
			if(Kline-2<0||Krow+2>7||AC_check(-1,+1)||AC_check(-2,+2))goto ERROR;
			else if(Chessboard[Kline-1][Krow+1]==C&&Chessboard[Kline-2][Krow+2]==C)
			{
				Chessboard[Kline+0][Krow+0]=C;
				Chessboard[Kline-2][Krow+2]=C(K,k);
				Chessboard[Kline-1][Krow+1]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Kline<Rline&&Krow>Rrow)
		{
			if(Kline+2>7||Krow-2<0||AC_check(+1,-1)||AC_check(+2,-2))goto ERROR;
			else if(Chessboard[Kline+1][Krow-1]==C&&Chessboard[Kline+2][Krow-2]==C)
			{
				Chessboard[Kline+0][Krow+0]=C;
				Chessboard[Kline+2][Krow-2]=C(K,k);
				Chessboard[Kline+1][Krow-1]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Kline<Rline&&Krow<Rrow)
		{
			if(Kline+2>7||Krow+2>7||AC_check(+1,+1)||AC_check(+2,+2))goto ERROR;
			else if(Chessboard[Kline+1][Krow+1]==C&&Chessboard[Kline+2][Krow+2]==C)
			{
				Chessboard[Kline+0][Krow+0]=C;
				Chessboard[Kline+2][Krow+2]=C(K,k);
				Chessboard[Kline+1][Krow+1]=C(R,r);
			}
			else goto ERROR;
		}
	}
	else if(abs(Kline-Rline)>abs(Krow-Rrow))
	{
		if(Krow>Rrow)
		{
			if(Krow-2<0||AC_check(0,-1)||AC_check(0,-2))goto ERROR;
			if(Chessboard[Kline][Krow-1]==C&&Chessboard[Kline][Krow-2]==C)
			{
				Chessboard[Kline][Krow+0]=C;
				Chessboard[Kline][Krow-2]=C(K,k);
				Chessboard[Rline][Krow-1]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Krow<Rrow)
		{
			if(Krow+2>7||AC_check(0,+1)||AC_check(0,+2))goto ERROR;
			else if(Chessboard[Kline][Krow+1]==C&&Chessboard[Kline][Krow+2]==C)
			{
				Chessboard[Kline][Krow+0]=C;
				Chessboard[Kline][Krow+2]=C(K,k);
				Chessboard[Rline][Krow+1]=C(R,r);
			}
			else goto ERROR;
		}
	}
	else if(abs(Kline-Rline)<abs(Krow-Rrow))
	{
		if(Kline>Rline)
		{
			if(Kline-2<0||AC_check(0,-1)||AC_check(0,-2))goto ERROR;
			else if(Chessboard[Kline-1][Krow]==C&&Chessboard[Kline-2][Krow]==C)
			{
				Chessboard[Kline+0][Krow]=C;
				Chessboard[Kline-2][Krow]=C(K,k);
				Chessboard[Kline-1][Rrow]=C(R,r);
			}
			else goto ERROR;
		}
		else if(Kline<Rline)
		{
			if(Kline+2>7||AC_check(+1,0)||AC_check(+2,0))goto ERROR;
			else if(Chessboard[Kline+1][Krow]==C&&Chessboard[Kline+2][Krow]==C)
			{
				Chessboard[Kline+0][Krow]=C;
				Chessboard[Kline+2][Krow]=C(K,k);
				Chessboard[Kline+1][Rrow]=C(R,r);
			}
			else goto ERROR;
		}
	}
	else goto ERROR;
	#undef AC_check
	Check_check();if(is_check(DPP)){Undo_Step(1);goto ERROR;}
	return 0;ERROR: Chessboard[Rline][Rrow]=C(R,r);return 1;
}
unsigned char KQ_castling(unsigned char DPP,unsigned char Kposition,unsigned char Qposition)
{
	const unsigned char Kline=7-Kposition%10,Krow=Kposition/10;
	const unsigned char Qline=7-Qposition%10,Qrow=Qposition/10;
	const signed char cPosition[12]={-20,-11,-10,-9,-2,-1,+1,+2,+9,+10,+11,+20};
	#define AC_check(x,y) Cheak_Chessboard[x][y]==C(Black_C,White_C)||Cheak_Chessboard[x][y]==both_iC
	if(Chessboard[Kline][Krow]!=C(K,k)||Chessboard[Qline][Qrow]!=C(Q,q)||AC_check(Qline,Qrow))goto ERROR;
	#undef AC_check
	if(Kposition+cPosition[ 0]!=Qposition)
	if(Kposition+cPosition[ 1]!=Qposition)
	if(Kposition+cPosition[ 2]!=Qposition)
	if(Kposition+cPosition[ 3]!=Qposition)
	if(Kposition+cPosition[ 4]!=Qposition)
	if(Kposition+cPosition[ 5]!=Qposition)
	if(Kposition+cPosition[ 6]!=Qposition)
	if(Kposition+cPosition[ 7]!=Qposition)
	if(Kposition+cPosition[ 8]!=Qposition)
	if(Kposition+cPosition[ 9]!=Qposition)
	if(Kposition+cPosition[10]!=Qposition)
	if(Kposition+cPosition[11]!=Qposition)
	goto ERROR;
	Chessboard[Kline][Krow]=C(Q,q);
	Chessboard[Qline][Qrow]=C(K,k);
	Check_check();if(is_check(DPP)){Undo_Step(1);goto ERROR;}
	return 0;ERROR:return 1;
}
void auto_Check_Cmate_check_K(unsigned char line,unsigned char row)
{
	#define thisPosition Cheak_Chessboard[line+forline[i]][row+forrow[i]]
	#define Cf(x,y,z) (thisPosition==x||thisPosition==both_iC?y:z)
	const signed char    forline[8]={-1,+0,+1,-1,+1,-1,+0,+1};
	const signed char    forrow [8]={-1,-1,-1,+0,+0,+1,+1,+1};
	for(signed char i=0;i<=7;++i)
	{
		if(line+forline[i]>7||line+forline[i]<0||row+forrow[i]>7||row+forrow[i]<0)continue;
		thisPosition=
		(
			Chessboard[line][row]>0
				?Cf(Black_C,both_iC,White_C)
				:Cf(White_C,both_iC,Black_C)
		);
	}
	#undef Cf
	#undef thisPosition
}
unsigned char Move_K(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	const signed char cfPosition[8]={-11,-10,- 9,-01,+01,+ 9,+10,+11};
	const signed char cjPosition[8]={-22,-20,-18,-02,+02,+18,+20,+22};
	const signed char    forline[8]={ -1, +0, +1, -1, +1, -1, +0, +1};
	const signed char    forrow [8]={ -1, -1, -1, +0, +0, +1, +1, +1};
	if(DPP?Chessboard[toline][torow]>0:Chessboard[toline][torow]<0)goto ERROR;
	if(Cheak_Chessboard[toline][torow]==C(Black_C,White_C))        goto ERROR;
	#define Condition(x,y,z) (frPosition+c##x##Position[y]==toPosition&&z)goto CONTINUE
	#define I(x,y) (y+(((y+x>7)||(y+x<0))?0:x))
	#define Check(x,y) (DPP?Chessboard[I(x,frline)][I(y,toline)]>0:Chessboard[I(x,frline)][I(y,toline)]<0)
	for(signed char i=0;i<=7;++i)if Condition(f,i,1);
	for(signed char i=0;i<=7;++i)if Condition(j,i,Check(forline[i],forrow[i]));
	#undef Check
	#undef I
	#undef Condition
	ERROR:return 1;CONTINUE:
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(K,k);
	Check_check();if(is_check(DPP)){Undo_Step(1);goto ERROR;}
	return 0;
}
#undef C
#endif
#ifndef chessQ_h
#define chessQ_h
#define C(x,y) (DPP?x:y)
void Check_check();
void auto_Check_Cmate_check_Q(unsigned char line,unsigned char row)
{
	#define Cf(x,y,z) (Cheak_Chessboard[i][j]==x||Cheak_Chessboard[i][j]==both_iC?y:z)
	#define RUN Cheak_Chessboard[i][j]=\
				(Chessboard[line][row]>0?Cf(Black_C,both_iC,White_C):Cf(White_C,both_iC,Black_C))
	#define DO if(Chessboard[i][j]!=C){RUN;break;}else RUN;
	for(signed char i=line+1,j=row+0;i<=7;      ++i    ) DO;
	for(signed char i=line-1,j=row+0;i>=0;      --i    ) DO;
	for(signed char i=line+0,j=row+1;      j<=7;    ++j) DO;
	for(signed char i=line+0,j=row-1;      j>=0;    --j) DO;
	for(signed char i=line+1,j=row+1;i<=7&&j<=7;++i,++j) DO;
	for(signed char i=line-1,j=row+1;i>=0&&j<=7;--i,++j) DO;
	for(signed char i=line+1,j=row-1;i<=7&&j>=0;++i,--j) DO;
	for(signed char i=line-1,j=row-1;i>=0&&j>=0;--i,--j) DO;
	#undef DO
	#undef RUN
	#undef Cf
}
unsigned char Move_Q(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	if(frline!=toline&&frrow==torow)
	{
		#define IF if(Chessboard[i][frrow])\
			if(i!=toline||(DPP?Chessboard[i][frrow]>0:Chessboard[i][frrow]<0))goto ERROR;
		if     (frline>toline){for(signed char i=frline-1;i>=toline;--i) IF;}
		else if(frline<toline){for(signed char i=frline+1;i<=toline;++i) IF;}
		#undef IF
	}
	else if(frline==toline&&frrow!=torow)
	{
		#define IF if(Chessboard[frline][i])\
			if(i!=torow||(DPP?Chessboard[frline][i]>0:Chessboard[frline][i]<0))goto ERROR;
		if     (frrow>torow){for(signed char i=frrow-1;i>=torow;--i) IF;}
		else if(frrow<torow){for(signed char i=frrow+1;i<=torow;++i) IF;}
		#undef IF
	}
	else if(abs(toline-frline)==abs(torow-frrow))
	{
		#define IF if(Chessboard[i][j])\
			if(i!=toline||j!=torow||(DPP?Chessboard[i][j]>0:Chessboard[i][j]<0))goto ERROR;
		signed char i=frline,j=frrow;
		if     (frline>toline&&frrow>torow){for(--i,--j;i>=toline&&j>=torow;--i,--j) IF;}
		else if(frline>toline&&frrow<torow){for(--i,++j;i>=toline&&j<=torow;--i,++j) IF;}
		else if(frline<toline&&frrow>torow){for(++i,--j;i<=toline&&j>=torow;++i,--j) IF;}
		else if(frline<toline&&frrow<torow){for(++i,++j;i<=toline&&j<=torow;++i,++j) IF;}
		else goto ERROR;
		#undef IF
	}
	else goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(Q,q);
	Check_check();if(is_check( DPP)){Undo_Step(1);goto ERROR;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
#ifndef chessR_h
#define chessR_h
#define C(x,y) (DPP?x:y)
void Check_check();
void auto_Check_Cmate_check_R(unsigned char line,unsigned char row)
{
	#define Cf(x,y,z) (Cheak_Chessboard[i][j]==x||Cheak_Chessboard[i][j]==both_iC?y:z)
	#define RUN Cheak_Chessboard[i][j]=\
				(Chessboard[line][row]>0?Cf(Black_C,both_iC,White_C):Cf(White_C,both_iC,Black_C))
	#define DO if(Chessboard[i][j]!=C){RUN;break;}else RUN;
	for(signed char i=line+1,j=row+0;i<=7;      ++i    ) DO;
	for(signed char i=line-1,j=row+0;i>=0;      --i    ) DO;
	for(signed char i=line+0,j=row+1;      j<=7;    ++j) DO;
	for(signed char i=line+0,j=row-1;      j>=0;    --j) DO;
	#undef DO
	#undef RUN
	#undef Cf
}
unsigned char Move_R(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	if(frline!=toline&&frrow==torow)
	{
		#define IF if(Chessboard[i][frrow])\
			if(i!=toline||(DPP?Chessboard[i][frrow]>0:Chessboard[i][frrow]<0))goto ERROR;
		if     (frline>toline){for(signed char i=frline-1;i>=toline;--i) IF;}
		else if(frline<toline){for(signed char i=frline+1;i<=toline;++i) IF;}
		#undef IF
	}
	else if(frline==toline&&frrow!=torow)
	{
		#define IF if(Chessboard[frline][i])\
			if(i!=torow||(DPP?Chessboard[frline][i]>0:Chessboard[frline][i]<0))goto ERROR;
		if     (frrow>torow){for(signed char i=frrow-1;i>=torow;--i) IF;}
		else if(frrow<torow){for(signed char i=frrow+1;i<=torow;++i) IF;}
		#undef IF
	}
	else goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(R,r);
	Check_check();if(is_check( DPP)){Undo_Step(1);goto ERROR;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
#ifndef chessN_h
#define chessN_h
#define C(x,y) (DPP?x:y)
void Check_check();
void auto_Check_Cmate_check_N(unsigned char line,unsigned char row)
{
	#define thisPosition Cheak_Chessboard[line+forline[i]][row+forrow[i]]
	#define Cf(x,y,z) (thisPosition==x||thisPosition==both_iC?y:z)
	const signed char forline[8]={-2,-2,-1,-1,+1,+1,+2,+2};
	const signed char forrow [8]={-1,+1,-2,+2,-2,+2,-1,+1};
	for(signed char i=0;i<=7;++i)
	{
		if(line+forline[i]>7||line+forline[i]<0||row+forrow[i]>7||row+forrow[i]<0)continue;
			thisPosition=
			(
				Chessboard[line][row]>0
					?Cf(Black_C,both_iC,White_C)
					:Cf(White_C,both_iC,Black_C)
			);
	}
	#undef Cf
	#undef thisPosition
}
unsigned char Move_N(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	const signed char cPosition[8]={-21,-19,-12,-8,+8,+12,+19,+21};
	if(DPP?Chessboard[toline][torow]>0:Chessboard[toline][torow]<0)goto ERROR;
	if(frPosition+cPosition[0]!=toPosition)
	if(frPosition+cPosition[1]!=toPosition)
	if(frPosition+cPosition[2]!=toPosition)
	if(frPosition+cPosition[3]!=toPosition)
	if(frPosition+cPosition[4]!=toPosition)
	if(frPosition+cPosition[5]!=toPosition)
	if(frPosition+cPosition[6]!=toPosition)
	if(frPosition+cPosition[7]!=toPosition)
	goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(N,n);
	Check_check();if(is_check( DPP)){Undo_Step(1);goto ERROR;};
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
#ifndef chessB_h
#define chessB_h
#define C(x,y) (DPP?x:y)
void Check_check();
void auto_Check_Cmate_check_B(unsigned char line,unsigned char row)
{
	#define Cf(x,y,z) (Cheak_Chessboard[i][j]==x||Cheak_Chessboard[i][j]==both_iC?y:z)
	#define RUN Cheak_Chessboard[i][j]=\
				(Chessboard[line][row]>0?Cf(Black_C,both_iC,White_C):Cf(White_C,both_iC,Black_C))
	#define DO if(Chessboard[i][j]!=C){RUN;break;}else RUN;
	for(signed char i=line+1,j=row+1;i<=7&&j<=7;++i,++j) DO;
	for(signed char i=line-1,j=row+1;i>=0&&j<=7;--i,++j) DO;
	for(signed char i=line+1,j=row-1;i<=7&&j>=0;++i,--j) DO;
	for(signed char i=line-1,j=row-1;i>=0&&j>=0;--i,--j) DO;
	#undef DO
	#undef RUN
	#undef Cf
}
unsigned char Move_B(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	if(abs(toline-frline)==abs(torow-frrow))
	{
		#define IF if(Chessboard[i][j])\
			if(i!=toline||j!=torow||(DPP?Chessboard[i][j]>0:Chessboard[i][j]<0))goto ERROR;
		signed char i=frline,j=frrow;
		if     (frline>toline&&frrow>torow){for(--i,--j;i>=toline&&j>=torow;--i,--j) IF;}
		else if(frline>toline&&frrow<torow){for(--i,++j;i>=toline&&j<=torow;--i,++j) IF;}
		else if(frline<toline&&frrow>torow){for(++i,--j;i<=toline&&j>=torow;++i,--j) IF;}
		else if(frline<toline&&frrow<torow){for(++i,++j;i<=toline&&j<=torow;++i,++j) IF;}
		else goto ERROR;
		#undef IF
		which_chesspiece(toline,torow);
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(B,b);
	}
	else goto ERROR;
	Check_check();if(is_check( DPP)){Undo_Step(1);goto ERROR;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
#ifndef chessP_h
#define chessP_h
#define C(x,y) (DPP?x:y)
#define PAWN \
	do{{unsigned char input;do{input=getchar();}\
	while(!isChessLetter_Pawn(input));ungetc(input,stdin);}\
	switch(getchar())\
	{\
		case'Q':Chessboard[toline][torow]=Q;break;\
		case'R':Chessboard[toline][torow]=R;break;\
		case'N':Chessboard[toline][torow]=N;break;\
		case'B':Chessboard[toline][torow]=B;break;\
		case'P':Chessboard[toline][torow]=P;break;\
		case'q':Chessboard[toline][torow]=q;break;\
		case'r':Chessboard[toline][torow]=r;break;\
		case'n':Chessboard[toline][torow]=n;break;\
		case'b':Chessboard[toline][torow]=b;break;\
		case'p':Chessboard[toline][torow]=p;break;\
		default:return 1;\
	}}while(0)
void Check_check();
static inline unsigned char isChessLetter_Pawn(unsigned char input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':case'P':
		case'k':case'q':case'r':case'n':case'b':case'p':
			return 1;
		default:return 0;
	}
}
void auto_Check_Cmate_check_P(unsigned char line,unsigned char row)
{
	#define thisPosition(x,y) Cheak_Chessboard[line+x][row+y]
	#define Cf(t,x,y,z) t=(t==x||t==both_iC?y:z)
	if(Chessboard[line][row]>0)
	{
		if(row!=0) Cf(thisPosition(-1,-1),Black_C,both_iC,White_C);
		if(row!=7) Cf(thisPosition(-1,+1),Black_C,both_iC,White_C);
	}
	else if(Chessboard[line][row]<0)
	{
		if(row!=0) Cf(thisPosition(+1,-1),White_C,both_iC,Black_C);
		if(row!=7) Cf(thisPosition(+1,+1),White_C,both_iC,Black_C);
	}
	#undef Cf
	#undef thisPosition
}
unsigned char Move_P(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=7-toPosition%10,torow=toPosition/10;
	const unsigned char frline=7-frPosition%10,frrow=frPosition/10;
	if
	(
		frPosition+(DPP?+1:-1)==toPosition
		&&Chessboard[toline][torow]==C
	)
	{
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
		if(toline==(DPP?0:7)) PAWN;
	}
	else if
	(
		frPosition+(DPP?+2:-2)==toPosition
		&&(DPP?frline==6:frline==1)
		&&Chessboard[toline+(DPP?+1:-1)][torow]==C
		&&Chessboard[toline            ][torow]==C
	)
	{
		Pawn=toPosition;
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
	}
	else if
	(
		frPosition+(DPP?- 9:+ 9)==toPosition
		||
		frPosition+(DPP?+11:-11)==toPosition
	)
	{
		if(DPP?Chessboard[toline][torow]<C:Chessboard[toline][torow]>C)
		{
			which_chesspiece(toline,torow);
			Chessboard[frline][frrow]=C;
			Chessboard[toline][torow]=C(P,p);
			if(toline==(DPP?0:7)) PAWN;
		}
		else if(toPosition+(DPP?-1:+1)==Pawn&&Chessboard[toline][torow]==C)
		{
			which_chesspiece(toline+(DPP?+1:-1),torow);
			Chessboard[frline            ][frrow]=C;
			Chessboard[toline            ][torow]=C(P,p);
			Chessboard[toline+(DPP?+1:-1)][torow]=C;
			if(toline==(DPP?0:7)) PAWN;
		}
	}
	else return 1;
	Check_check();if(is_check( DPP)){Undo_Step(1);return 0;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;
}
#undef PAWN
#undef C
#endif
#ifndef chess_main_fun_h
#define chess_main_fun_h
#if Crazyhouseplusplus_Use_ANSI
	#define col_fg(r,g,b) "\033[38;2;"#r";"#g";"#b"m"
	#define col_bg(r,g,b) "\033[48;2;"#r";"#g";"#b"m"
	#define cls_col       "\033[0m\033[K"
#else
	#define col_fg(r,g,b) ""
	#define col_bg(r,g,b) ""
	#define cls_col       ""
#endif
#define bool flag
static void fputc_(FILE*input_file,char input_char)
{
	if(!input_file&&!only_save_Coding)return;
	fputc(input_char,input_file);
}
static void fprintf_str(FILE*input_file,const char*input_char,const char*input_)
{
	if(!input_file&&!only_save_Coding)return;
	fprintf(input_file,input_char,input_);
}
static void fprintf_lstr(FILE*input_file,const char*input_char,const char*input_,size_t in)
{
	if(!input_file&&!only_save_Coding)return;
	fprintf(input_file,input_char,input_,in);
}
static void fprintf_d(FILE*input_file,const char*input_char,signed char input_)
{
	if(!input_file&&!only_save_Coding)return;
	fprintf(input_file,input_char,input_);
}
static unsigned char check_chesspiece_is_true(unsigned char chesspiece,unsigned char line,unsigned char row)
{
	unsigned char bool=0;
	if(chesspiece=='P'&&(line==0||line==7))goto ERROR;
	if(Step>6)
	{
		if(line<=7&&row<=7&&!Chessboard[line+0][row+0])++bool;
		if(line!=7&&row<=7&&!Chessboard[line+1][row+0])++bool;
		if(line!=0&&row<=7&&!Chessboard[line-1][row+0])++bool;
		if(line<=7&&row!=7&&!Chessboard[line+0][row+1])++bool;
		if(line<=7&&row!=0&&!Chessboard[line+0][row-1])++bool;
		if(line!=7&&row!=0&&!Chessboard[line+1][row-1])++bool;
		if(line!=7&&row!=7&&!Chessboard[line+1][row+1])++bool;
		if(line!=0&&row!=7&&!Chessboard[line-1][row+1])++bool;
		if(line!=0&&row!=0&&!Chessboard[line-1][row-1])++bool;
	}
	if(bool!=9)
	{
		if(Chessboard[line][row]!=C)goto ERROR;
		switch(chesspiece)
		{
			case'Q':if(!Crazyhouse_piece_W[0])goto ERROR;--Crazyhouse_piece_W[0];break;
			case'R':if(!Crazyhouse_piece_W[1])goto ERROR;--Crazyhouse_piece_W[1];break;
			case'N':if(!Crazyhouse_piece_W[2])goto ERROR;--Crazyhouse_piece_W[2];break;
			case'B':if(!Crazyhouse_piece_W[3])goto ERROR;--Crazyhouse_piece_W[3];break;
			case'P':if(!Crazyhouse_piece_W[4])goto ERROR;--Crazyhouse_piece_W[4];break;
			case'q':if(!Crazyhouse_piece_B[0])goto ERROR;--Crazyhouse_piece_B[0];break;
			case'r':if(!Crazyhouse_piece_B[1])goto ERROR;--Crazyhouse_piece_B[1];break;
			case'n':if(!Crazyhouse_piece_B[2])goto ERROR;--Crazyhouse_piece_B[2];break;
			case'b':if(!Crazyhouse_piece_B[3])goto ERROR;--Crazyhouse_piece_B[3];break;
			case'p':if(!Crazyhouse_piece_B[4])goto ERROR;--Crazyhouse_piece_B[4];break;
			default:goto ERROR;
		}
	}
	return 1;ERROR:return 0;
}
static inline void clear_check()
{
	memset(Cheak_Chessboard,both_uC,sizeof(Cheak_Chessboard));
}
void Check_check()
{
	clear_check();
	for(unsigned char i=0;i<=7;++i)
		for(unsigned char j=0;j<=7;++j)
			switch(Chessboard[i][j])
			{
				case K:case k:auto_Check_Cmate_check_K(i,j);break;
				case Q:case q:auto_Check_Cmate_check_Q(i,j);break;
				case R:case r:auto_Check_Cmate_check_R(i,j);break;
				case N:case n:auto_Check_Cmate_check_N(i,j);break;
				case B:case b:auto_Check_Cmate_check_B(i,j);break;
				case P:case p:auto_Check_Cmate_check_P(i,j);break;
				default:break;
			}
}
unsigned char Cmate_check(unsigned char DPP)
{
	clear_check();
	if(!is_check(DPP))return 0;
}
static unsigned char input(unsigned char DPP)
{
	getchar_to_input_buffer();
	signed char chesspiece=getchar_(),move;
	unsigned char frPosition=0,toPosition=0;
	if(isChessLetter(chesspiece)||isOtherLetter(chesspiece))
	{
		if(chesspiece=='G'){MODE=Give_UP;goto END;}
		if(chesspiece=='1'){MODE=GetHalf;goto END;}
		move=chesspiece;
		chesspiece=getchar_();
		if(chesspiece=='x')
		{
			move='P';
		}
		else if(chesspiece=='@')
		{
			Check_check();if(is_check(DPP))goto ERROR;
			toPosition =(getchar_()-'a')*10;
			toPosition+=(getchar_()-'1');
			switch(move)
			{
				#define C(x,y) (DPP?x:y)
				case'Q':if(check_chesspiece_is_true(DPP?'Q':'q',7-toPosition%10,toPosition/10))
						{Chessboard[7-toPosition%10][toPosition/10]=C(Q,q);break;}goto ERROR;
				case'R':if(check_chesspiece_is_true(DPP?'R':'r',7-toPosition%10,toPosition/10))
						{Chessboard[7-toPosition%10][toPosition/10]=C(R,r);break;}goto ERROR;
				case'N':if(check_chesspiece_is_true(DPP?'N':'n',7-toPosition%10,toPosition/10))
						{Chessboard[7-toPosition%10][toPosition/10]=C(N,n);break;}goto ERROR;
				case'B':if(check_chesspiece_is_true(DPP?'B':'b',7-toPosition%10,toPosition/10))
						{Chessboard[7-toPosition%10][toPosition/10]=C(B,b);break;}goto ERROR;
				case'P':if(check_chesspiece_is_true(DPP?'P':'p',7-toPosition%10,toPosition/10))
						{Chessboard[7-toPosition%10][toPosition/10]=C(P,p);break;}goto ERROR;
				default:goto ERROR;
				#undef C
			}
			if(MODE==isCheck)goto END;
		}
		else
		{
			ungetc_(chesspiece);
			switch(move)
			{
				case'K':
				case'Q':
				case'R':
				case'N':
				case'B':
				case'P':
				case'k':
				case'q':
				case'r':
				case'n':
				case'b':
				case'p':
				default:goto ERROR;
			}
		}
	}
	else
	{
		ungetc_(chesspiece);
		frPosition =(getchar_()-'a')*10;
		frPosition+=(getchar_()-'1');
		toPosition =(getchar_()-'a')*10;
		toPosition+=(getchar_()-'1');
		if(frPosition>77||toPosition>77||frPosition==toPosition)goto ERROR;
		if( DPP&&Chessboard[7-frPosition%10][frPosition/10]<=0) goto ERROR;
		if(!DPP&&Chessboard[7-frPosition%10][frPosition/10]>=0) goto ERROR;
		chesspiece=getchar_();
		#define MOVE frPosition/10+'a',frPosition%10+'1',toPosition/10+'a',toPosition%10+'1'
		if(chesspiece=='-')
		{
			chesspiece=getchar_();
			if(chesspiece=='R'||chesspiece=='r')
			{
				if(Crazyhouseplusplus_file&&!only_save_Coding)
					fprintf(Crazyhouseplusplus_file,"InputMove:%c%c-%c%c-R\n",MOVE);
				if(KR_castling(DPP,frPosition,toPosition))goto ERROR;
			}
			else if(chesspiece=='Q'||chesspiece=='q')
			{
				if(Crazyhouseplusplus_file&&!only_save_Coding)
					fprintf(Crazyhouseplusplus_file,"InputMove:%c%c-%c%c-Q\n",MOVE);
				if(KQ_castling(DPP,frPosition,toPosition))goto ERROR;
			}
			goto CONTINUE;
		}
		if(Crazyhouseplusplus_file&&!only_save_Coding)
			fprintf(Crazyhouseplusplus_file,"InputMove:%c%c->%c%c\n",MOVE);
		#undef MOVE
		switch(Chessboard[7-frPosition%10][frPosition/10])
		{
			#define MOVE(x) \
				if(Move_##x(DPP,frPosition,toPosition))goto ERROR;break
			case K:case k:MOVE(K);
			case Q:case q:MOVE(Q);
			case R:case r:MOVE(R);
			case N:case n:MOVE(N);
			case B:case b:MOVE(B);
			case P:case p:MOVE(P);
			default:break;
			#undef MOVE
		}
	}
	CONTINUE:
	clear_chessin();
	printf(cls_col "\n");
	return 0;
	ERROR:
	printf(cls_col col_bg(255,0,0) "Error Move" cls_col);
	fprintf_str(Crazyhouseplusplus_file,"%s","Error Move");
	clear_chessin();
	printf(cls_col "\n");
	return 1;
	END:
	clear_chessin();
	printf(cls_col);
	return 0;
}
static void print_Chesspiece_point(signed char i,signed char j)
{
	#define Putchar(x) \
		putchar(x);\
		fputc_(Crazyhouseplusplus_file,x);
	Putchar(' ');
	switch(Chessboard[i][j])
	{
		case K:  Putchar('K');                                   break;
		case Q:  Putchar('Q');                                   break;
		case R:  Putchar('R');                                   break;
		case N:  Putchar('N');                                   break;
		case B:  Putchar('B');                                   break;
		case P:  Putchar('P');                                   break;
		case k:  Putchar('k');                                   break;
		case q:  Putchar('q');                                   break;
		case r:  Putchar('r');                                   break;
		case n:  Putchar('n');                                   break;
		case b:  Putchar('b');                                   break;
		case p:  Putchar('p');                                   break;
		default: putchar(' ');fputc_(Crazyhouseplusplus_file,'#');break;
	}
	#undef Putchar
}
#define Print_unline(x) \
	do{\
		printf(col_bg(50,150,255) col_fg(000,000,000));\
		if(BD){printf("%s",x?" B":" W");fprintf_str(Crazyhouseplusplus_file,"%s",x?" B":" W");}\
		else  {printf("%s",x?" W":" B");fprintf_str(Crazyhouseplusplus_file,"%s",x?" W":" B");}\
		printf(col_bg(120,255,120) col_fg(000,000,000));\
		if(BD){printf(" a b c d e f g h" col_bg(50,150,255) col_fg(000,000,000) " %zu",Step);\
				fprintf_lstr(Crazyhouseplusplus_file,"%s%zu\n"," a b c d e f g h ",Step);}\
		else  {printf(" h g f e d c b a" col_bg(50,150,255) col_fg(000,000,000) " %zu",Step);\
				fprintf_lstr(Crazyhouseplusplus_file,"%s%zu\n"," h g f e d c b a ",Step);}\
		printf(cls_col "\n");\
	}while(0)
#define Print_QR(x,y) \
	do{\
		printf("     " y "  ");fprintf_str(Crazyhouseplusplus_file,"%s","     " y "  ");\
		printf("Q:%d ",x[0]);  fprintf_d(Crazyhouseplusplus_file,"Q:%d ",x[0]);\
		printf("R:%d ",x[1]);  fprintf_d(Crazyhouseplusplus_file,"R:%d ",x[1]);\
	}while(0)
#define Print_NBP(x) \
	do{\
		printf("    ");        fprintf_str(Crazyhouseplusplus_file,"%s","    ");\
		printf("N:%d ",x[2]);  fprintf_d(Crazyhouseplusplus_file,"N:%d ",x[2]); \
		printf("B:%d ",x[3]);  fprintf_d(Crazyhouseplusplus_file,"B:%d ",x[3]); \
		printf("P:%d ",x[4]);  fprintf_d(Crazyhouseplusplus_file,"P:%d ",x[4]); \
	}while(0)
unsigned char BoardDirection_DirectionPlacePiece(unsigned char BD,unsigned char DPP)
{
	SAVE_STEP();
	static unsigned char bool=0;
	++Step;
	if     (BD=='W')BD=1;
	else if(BD=='B')BD=0;
	else            exit(1);
	Print_unline(1);
	unsigned char bool_piece=1,input_;
	for(signed char i=(BD?0:7);(BD?i<8:i>=0);(BD?++i:--i))
	{
		printf(cls_col col_bg(255,255,255) col_fg(000,000,000) " %d" cls_col,8-i);
		for(signed char j=(BD?0:7);(BD?j<8:j>=0);(BD?++j:--j))
		{
			if(!bool_piece)printf(cls_col col_bg(160,110,065));
			else     printf(cls_col col_bg(250,210,150));
			bool_piece=!bool_piece;
			if(Chessboard[i][j]<0)printf(col_fg(000,000,000));
			if(Chessboard[i][j]>0)printf(col_fg(255,255,255));
			print_Chesspiece_point(i,j);
		}
		bool_piece=!bool_piece;
		printf(cls_col col_bg(255,255,255) col_fg(000,000,000) " %d" cls_col,8-i);
		if(BD)
		{
			if(i==1) Print_QR (Crazyhouse_piece_B,"B");
			if(i==2) Print_NBP(Crazyhouse_piece_B    );
			if(i==5) Print_QR (Crazyhouse_piece_W,"W");
			if(i==6) Print_NBP(Crazyhouse_piece_W    );
		}
		else
		{
			if(i==6) Print_QR (Crazyhouse_piece_W,"W");
			if(i==5) Print_NBP(Crazyhouse_piece_W    );
			if(i==2) Print_QR (Crazyhouse_piece_B,"B");
			if(i==1) Print_NBP(Crazyhouse_piece_B    );
		}
		fputc_(Crazyhouseplusplus_file,'\n');
		printf(cls_col "\n");
	}
	Print_unline(0);
	if     (DPP=='W')DPP=1;
	else if(DPP=='B')DPP=0;
	else            exit(1);
	#define YN "(Y;y;1/N;n;0):"
	if(MODE==isCheck)printf(col_bg(255,150,40) col_fg(0,0,0) "...is Checking...\n" cls_col);
	do{
		printf(cls_col col_bg(150,150,000) "InputMove:" cls_col);
		if(!Crazyhouseplusplus_file)
			fprintf(Crazyhouseplusplus_file,"%s\n",output_Chessboard_Coding_fun());
		fflush(stdout);flushfile();
	}while(input(DPP));
	if(Pawn!=255)
	{
		if(!bool)bool=1;
		else
			if((DPP&&Chessboard[7-Pawn%10][Pawn/10]<0)||(!DPP&&Chessboard[7-Pawn%10][Pawn/10]>0))
			{bool=0;Pawn=255;}
	}
	if(MODE==Give_UP)
	{
		printf(col_bg(170,100,100) col_fg(0,0,0) "%s is GiveUp\n" cls_col,DPP?"white":"black");
		fprintf_str(Crazyhouseplusplus_file,"InputMove:%s is GiveUp\n",DPP?"white":"black");
		return 1;
	}
	else if(MODE==GetHalf)
	{
		printf(col_bg(0,130,130) col_fg(0,0,0) "%s is peace talks" cls_col YN,DPP?"white":"black");
		fprintf_str(Crazyhouseplusplus_file,"InputMove:%s is peace talks" YN,DPP?"white":"black");
		fflush(stdout);
		do{input_=getchar();}while(!is_Y_N(&input_));
		if(input_=='Y'){fprintf_str(Crazyhouseplusplus_file,"%s","Y");return 1;}
		else           {fprintf_str(Crazyhouseplusplus_file,"%s","N");return 0;}
	}
	#undef YN
	return 0;
}
#undef Print_unline
#undef Print_QR
#undef Print_NBP
#undef bool
#endif
int main(void)
{
	RETURN_BEGIN:
	setvbuf(stdout,NULL,_IOFBF,65535);
	const unsigned char mode=repare();
	for(unsigned char i=1,record;;i=!i)
	{
		record=end(BoardDirection_DirectionPlacePiece(mode==1?'W':mode==2?'B':i?'W':'B',i?'W':'B'));
		if(record==1)goto END_GG;else if(record==2)goto RETURN_BEGIN;
	}
	END_GG:GG();return 0;
}
