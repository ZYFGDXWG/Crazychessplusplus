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
