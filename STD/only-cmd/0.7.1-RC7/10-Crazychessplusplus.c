/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chess_main_h
#define chess_main_h
#define __USE_MINGW_ANSI_STDIO 1
#include<time.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdarg.h>
#undef __USE_MINGW_ANSI_STDIO
#undef __DEBUG__
#define __DEBUG__ 0
#define CantChangeDEF_Crazychessplusplus_Version_Number_STR "0.7.1"
#define CantChangeDEF_Crazychessplusplus_Version_Number_DIG 0x000007001
#define Crazychessplusplus_Use_ANSI        1
#define Crazychessplusplus_draw_Move       1
#define Crazychessplusplus_only_stack      0
#define Crazychessplusplus_stack_lenth     200
#define Crazychessplusplus_try_open_file   1
#define Crazychessplusplus_try_open_ifile  1
#define Crazychessplusplus_First_put_step  7
#define Crazychessplusplus_Use_Uchesspiece 0
#define Crazychessplusplus_Crazyhouse_draw col_bg(0,0,0) col_fg(255,255,255)
#define Crazychessplusplus_file_name_lenth 69
#define Crazychessplusplus_file_name \
	"Crazychessplusplus_save[%Y-%m-%d+%H-%M-%S].Crazychessplusplus_file"
#if Crazychessplusplus_Use_Uchesspiece==1
#define K_Uchesspiece "wK"
#define Q_Uchesspiece "wQ"
#define R_Uchesspiece "wR"
#define N_Uchesspiece "wN"
#define B_Uchesspiece "wB"
#define P_Uchesspiece "wP"
#define k_Uchesspiece "bk"
#define q_Uchesspiece "bq"
#define r_Uchesspiece "br"
#define n_Uchesspiece "bn"
#define b_Uchesspiece "bb"
#define p_Uchesspiece "bp"
#define C_Uchesspiece "  "
#define c_Uchesspiece ""
#endif
#if 0
position-list-DEC
  0   1   2   3   4   5   6   7
 16  17  18  19  20  21  22  23
 32  33  34  35  36  37  38  39
 48  49  50  51  52  53  54  55
 64  65  66  67  68  69  70  71
 80  81  82  83  84  85  86  87
 96  97  98  99 100 101 102 103
112 113 114 115 116 117 118 119
position-list-HEX
00 01 02 03 04 05 06 07
10 11 12 13 14 15 16 17
20 21 22 23 24 25 26 27
30 31 32 33 34 35 36 37
40 41 42 43 44 45 46 47
50 51 52 53 54 55 56 57
60 61 62 63 64 65 66 67
70 71 72 73 74 75 76 77
#endif
enum Chesspiece
{
	C=0,
	K=+1,Q=+2,R=+3,N=+4,B=+5,P=+6,
	k=-1,q=-2,r=-3,n=-4,b=-5,p=-6,
	CB_max=12
};
enum Auto_Check_Cmate_check
{
	White_C=+1,Black_C=-1,
	both_iC=+2,both_uC=-2,
};
enum Return_enum
{
	Give_UP=+1,GetHalf=+2,
	FLUSH_C=+3,Undo_Sp=+4,
	isCheck=+5,isCmate=+6,
	Clear_M=+0,reFFend=+7,
	reEND=0
};
enum ERROR_enum
{
	SYSTEM_error_input=120,
	cant_open_the_file=404,
	cant_name_the_file=414,
	read_file_with_EOF=128,
	read_an_unknow_cmd=129,
	read_anunknow_char=130,
	unknown_character = 50,
	not_enough_memory =  1,
	where_is_my_king  = -1,
	output_https_exit = 50,
	placeholder_z     =-12
};
#define bool flag
struct
{
	unsigned char bool,unCmate;
	unsigned char buffer_command;
	unsigned char output[7];
}STR;
#if Crazychessplusplus_try_open_file==1
static FILE*Crazychessplusplus_file;
#endif
#if Crazychessplusplus_try_open_ifile==1
FILE*Input_file,*Const_Input_file;
#endif
#if Crazychessplusplus_only_stack==0
static unsigned char(*Step_Save)[75];
#else
static unsigned char Step_Save[Crazychessplusplus_stack_lenth][75];
#endif
#if Crazychessplusplus_draw_Move==1
static unsigned char fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
#endif
static        size_t Step=0,Step_n=10,Step_now=-1;
static   signed char Chessboard[8][8]={0},Cheak_Chessboard[8][8]={0};
static unsigned char Crazyhouse_piece_W[5]={0},Crazyhouse_piece_B[5]={0};
static unsigned char Pawn=CB_max,only_save_Coding=0,MODE=0;
static const signed char const_Chessboard[8][8]=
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
#if Crazychessplusplus_only_stack==1
#undef Crazychessplusplus_try_open_file
#define Crazychessplusplus_try_open_file 0
#endif
#define cuc const unsigned char
static inline void Check_check(void);
static inline void exit_(const signed int input,const char*inputs)
{
	#define opFILE Crazychessplusplus_file
	fflush(NULL);
	if(inputs[0]!='W')
	{
		fprintf(stderr,"Input twice-Enter[EXIT by %d::ERROR:%s]",input,inputs);
		#if Crazychessplusplus_try_open_file==1
		if(Crazychessplusplus_file)
			fprintf(opFILE,"Input twice-Enter[EXIT by %d::ERROR:%s]",input,inputs);
		#endif
	}
	else
	{
		fprintf(stderr,"Input twice-Enter[EXIT by %d::Fwith:%s]",input,inputs+1);
		#if Crazychessplusplus_try_open_file==1
		if(Crazychessplusplus_file)
			fprintf(opFILE,"Input twice-Enter[EXIT by %d::Fwith:%s]",input,inputs+1);
		#endif
	}
	while(getchar()!='\n'){}getchar();_Exit(input);
	#undef opFILE
}
static inline void clear(void)
{
	#if Crazychessplusplus_try_open_ifile==1
	Input_file=stdin,Const_Input_file=stdin;
	#endif
	Pawn=CB_max,Step=0,Step_n=10,Step_now=-1,MODE=0,STR.bool=0,STR.buffer_command=0;only_save_Coding=0,
	STR.output[0]='N',STR.output[1]='U',STR.output[2]=STR.output[3]='L',STR.output[4]='\0',STR.unCmate=0;
	#if Crazychessplusplus_draw_Move==1
	fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
	#endif
	memset(Crazyhouse_piece_W,0,sizeof(Crazyhouse_piece_W));
	memset(Crazyhouse_piece_B,0,sizeof(Crazyhouse_piece_B));
	memcpy(Chessboard,const_Chessboard,sizeof(const_Chessboard));
}
static inline unsigned char posf(cuc line,cuc row){return(line<<4)|row;}
static inline unsigned char line(cuc line        ){return line>>04;    }
static inline unsigned char row (cuc row         ){return row&0x0F;    }
static inline void which_chesspiece(cuc line,cuc row)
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
		default:                        break;
	}
}
static inline void include_Chessboard_Coding_fun(cuc*input,cuc mode)
{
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
				case'#': Chessboard[i][j]=C;break;
				default: exit_(unknown_character,"what char");
			}
		}
	}
	if(mode==1)
	{
		for(unsigned char i=0,j=64;i<5;++i)
			Crazyhouse_piece_W[i]=(input[j]-'0')*100+(input[j+1]-'0')*10+input[j+2]-'0',j+=3;
		for(unsigned char i=0,j=79;i<5;++i)
			Crazyhouse_piece_B[i]=(input[j]-'0')*100+(input[j+1]-'0')*10+input[j+2]-'0',j+=3;
		Pawn=(input[94]-'0')*10+input[95]-'0';
		if(Pawn!=CB_max)STR.bool=1;else STR.bool=0;
	}
	else if(mode==2)
	{
		for(unsigned char i=0,j=63;i<5;++i)
			Crazyhouse_piece_W[i]=input[++j];
		for(unsigned char i=0,j=68;i<5;++i)
			Crazyhouse_piece_B[i]=input[++j];
		Pawn=input[74];
		if(Pawn!=CB_max)STR.bool=1;else STR.bool=0;
	}
}
static inline unsigned char*output_Chessboard_Coding_fun(void)
{
	static unsigned char output_Chessboard_Coding[75]={0};
	for(unsigned char i=0;i<8;++i)
	{
		for(unsigned char j=0;j<8;++j)
		{
			switch(Chessboard[i][j])
			{
				case K: output_Chessboard_Coding[i*8+j]='K';break;
				case Q: output_Chessboard_Coding[i*8+j]='Q';break;
				case R: output_Chessboard_Coding[i*8+j]='R';break;
				case N: output_Chessboard_Coding[i*8+j]='N';break;
				case B: output_Chessboard_Coding[i*8+j]='B';break;
				case P: output_Chessboard_Coding[i*8+j]='P';break;
				case k: output_Chessboard_Coding[i*8+j]='k';break;
				case q: output_Chessboard_Coding[i*8+j]='q';break;
				case r: output_Chessboard_Coding[i*8+j]='r';break;
				case n: output_Chessboard_Coding[i*8+j]='n';break;
				case b: output_Chessboard_Coding[i*8+j]='b';break;
				case p: output_Chessboard_Coding[i*8+j]='p';break;
				default:output_Chessboard_Coding[i*8+j]='#';break;
			}
		}
	}
	for(unsigned char i=0;i<5;++i) output_Chessboard_Coding[64+i]=Crazyhouse_piece_W[i];
	for(unsigned char i=0;i<5;++i) output_Chessboard_Coding[69+i]=Crazyhouse_piece_B[i];
	output_Chessboard_Coding[74]=Pawn;
	return output_Chessboard_Coding;
}
static inline void fprintf_output_Chessboard_Coding(cuc*input)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file)return;
	fprintf(Crazychessplusplus_file,">%.64s",(const char*)input);
	for(signed char i=64;i<=73;++i)
		fprintf(Crazychessplusplus_file,"%03d",input[i]);
	fprintf(Crazychessplusplus_file,"%02d",input[74]);
	#endif
}
static inline unsigned char*GETF_SAVE(void)
{
	return Step_Save[Step_now];
}
static inline void SAVE_STEP(void)
{
	#if Crazychessplusplus_only_stack==0
	if(Step_now+1==Step_n||Step_now==(size_t)-1)
		Step_Save=(unsigned char(*)[75])realloc(Step_Save,(Step_n*=2)*sizeof(*Step_Save));
	if(!Step_Save)exit_(not_enough_memory,"unopen buffer");
	memcpy(Step_Save[++Step_now],output_Chessboard_Coding_fun(),75);
	#else
	if(Step_now==Crazychessplusplus_stack_lenth-1)exit_(Crazychessplusplus_stack_lenth,"stack_lenth if full");
	memcpy(&Step_Save[++Step_now],output_Chessboard_Coding_fun(),75);
	#endif
}
static inline void Undo_Step(const size_t input)
{
	Step_now-=input;
	include_Chessboard_Coding_fun(Step_Save[Step_now],2);
	Check_check();
}
static inline void Step_DETE(const size_t input)
{
	Step=Step-input-1;
	Step_now=Step;
}
static inline void DELT_STEP(void)
{
	#if Crazychessplusplus_only_stack==0
	free(Step_Save);
	Step_Save=NULL;
	#endif
}
static inline unsigned char is_check(cuc DPP)
{
	#define C(x,y) (DPP?x:y)
	signed char i,j;
	for(i=0;i<=7;++i)
		for(j=0;j<=7;++j)
			if(Chessboard[i][j]==C(K,k))
			{
				if( DPP)if(Cheak_Chessboard[i][j]==Black_C||Cheak_Chessboard[i][j]==both_iC)return 1;
				if(!DPP)if(Cheak_Chessboard[i][j]==White_C||Cheak_Chessboard[i][j]==both_iC)return 1;
				return 0;
			}
	#undef C
	exit_(where_is_my_king,"where King");return placeholder_z;
}
static inline void fputc_(const char input_char)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file||only_save_Coding)return;
	fputc(input_char,Crazychessplusplus_file);
	#endif
}
static inline void fputcodc_(const char input_char)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file)return;
	fputc(input_char,Crazychessplusplus_file);
	#endif
}
static int save_fprintf(const char*inputs,...)
{
	int right_num=-1;
	#if Crazychessplusplus_try_open_file==1
	va_list input;
	if(!Crazychessplusplus_file||only_save_Coding)return -1;
	va_start(input,inputs);
	right_num=vfprintf(Crazychessplusplus_file,inputs,input);
	va_end(input);
	#else
	(void)inputs;
	#endif
	return right_num;
}
static inline char*get_time(char*output)
{
	time_t time_v;
	struct tm*S_time;
	time(&time_v);
	S_time=localtime(&time_v);
	if(strftime(output,Crazychessplusplus_file_name_lenth,Crazychessplusplus_file_name,S_time)==0)
		exit_(cant_name_the_file,"cant get strftime");
	return output;
}
static inline unsigned char is_Y_N(unsigned char*input)
{
	#if Crazychessplusplus_try_open_ifile==0
	#define Input_file stdin
	#endif
	unsigned char bool=fgetc(Input_file);
	if(bool=='\n');
	else ungetc(bool,Input_file);
	switch(*input)
	{
		case'Y':case'y':case'1':if(Input_file!=stdin)printf("%c\n",*input);*input='Y';return 1;
		case'N':case'n':case'0':if(Input_file!=stdin)printf("%c\n",*input);*input='N';return 1;
		default:                                                                    return 0;
	}
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
}
#define D(x) #x
#define F(x) D(x)
static inline void open_file(void)
{
	#if Crazychessplusplus_try_open_file==1
	char*output=(char*)malloc(sizeof(char)*Crazychessplusplus_file_name_lenth);
	if(!output)exit_(cant_name_the_file,"unnamed FILE");
	Crazychessplusplus_file=fopen(get_time(output),"a");
	free(output);
	output=NULL;
	if(!Crazychessplusplus_file)perror("__Can not open FILE__"),exit_(cant_open_the_file,"unopen FILE");
	fprintf
	(
		Crazychessplusplus_file,
		"Current_Crazychessplusplus_Version_Number:%s-%s;\n\n",
		CantChangeDEF_Crazychessplusplus_Version_Number_STR,
		F(CantChangeDEF_Crazychessplusplus_Version_Number_DIG)+2
	);
	#endif
}
#undef F
#undef D
#if Crazychessplusplus_try_open_ifile==1
static inline void open_otherfile(const char*input)
{
	printf("\nInputFile[%s]\n\n",input);
	Const_Input_file=Input_file=fopen(input,"r");
	if(!Input_file)perror("__Can not open FILE__"),exit_(cant_open_the_file,"unopen inputFILE");
}
#endif
static inline void flushfile(void)
{
	#if Crazychessplusplus_try_open_file==1
	if(Crazychessplusplus_file)
		fflush(Crazychessplusplus_file);
	fflush(stdout);
	#endif
}
static inline void closefile(void)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file)return;
	fclose(Crazychessplusplus_file);
	Crazychessplusplus_file=NULL;
	#endif
}
#define Canuse_USE_win_ 0
static inline void repare(unsigned char*i,unsigned char*mode)
{
	unsigned char input;
	clear();
	#if Canuse_USE_win_==1
	size_t lenth=97;
	unsigned char*inputs=(unsigned char*)malloc(sizeof(unsigned char)*lenth),*winputs;(void)winputs;
	#else
	unsigned char inputs[97];
	#endif
	#define YN "(Y;y;1/N;n;0):"
	printf("------------------------------------------\n");
	#if __DEBUG__==0
	printf("fast begin?[also H]" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input)&&input!='H');
	if(input=='H')goto HELP;
	#else
	input='Y';
	ungetc('\n',stdin);
	#endif
	if(input=='Y')
	{
		#if __DEBUG__==0
		open_file();
		*i=0,*mode=0;
		#else
		*i=0,*mode=1;
		#endif
		SAVE_STEP();
		return;
	}
	#if Crazychessplusplus_try_open_file==1
	printf("save?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y')
	{
		#if Canuse_USE_win_==1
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
				if(!winputs)exit_(not_enough_memory,"unopen name-buffer");
				inputs=winputs;
			}
		}
		#endif
		open_file();
		printf("only save Coding?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y') only_save_Coding=1;
		else           only_save_Coding=0;
	}
	#endif
	printf("Change the board direction?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='N')
	{
		printf("Use the white pieces board?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')*i=0,*mode=1;else *i=0,*mode=2;
	}
	else *i=0,*mode=0;
	printf("New begin?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='N')
	{
		#if Canuse_USE_win_==1
		lenth=97;
		winputs=(unsigned char*)realloc(inputs,lenth*sizeof(unsigned char));
		if(!winputs)exit_(not_enough_memory,"unopen code-buffer");
		inputs=winputs;
		#endif
		printf("input Coding[also H/h to help(README)]>>>");fflush(stdout);
		scanf("%96s",(char*)inputs);
		if(inputs[0]=='H'||inputs[0]=='h')
		{
			HELP:*i=0,*mode=0;
			printf("README[https://codeberg.org/FRLT/Crazychessplusplus/src/branch/main/README.md/]\n");
			printf("GAME[https://codeberg.org/FRLT/Crazychessplusplus/src/branch/main/STD/only-cmd]\n");
			exit_(output_https_exit,"Wexit(0)");
		}
		else if(inputs[0]!='N'&&inputs[0]!='n')
			include_Chessboard_Coding_fun(inputs,1);
		printf("Is white move?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')*i=0;else*i=1;
		printf("Step:");fflush(stdout);
		scanf("%zu",&Step),--Step;
	}
	#undef YN
	#if Canuse_USE_win_==1
	free(inputs);inputs=NULL;
	#endif
	SAVE_STEP();
	return;
}
#undef Canuse_USE_win_
#if Crazychessplusplus_try_open_ifile==1
static inline void file_repare(unsigned char*i,unsigned char*mode)
{
	#define YN "(Y;y;1/N;n;0):"
	clear();SAVE_STEP();
	unsigned char input;
	#if __DEBUG__==0
	printf("fast begin?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	#else
	input='Y';
	ungetc('\n',stdin);
	#endif
	if(input=='Y')
	{
		#if __DEBUG__==0
		open_file();
		*i=0,*mode=0;
		#else
		*i=0,*mode=1;
		#endif
		return;
	}
	#if Crazychessplusplus_try_open_file==1
	printf("save?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y')
	{
		open_file();
		printf("only save Coding?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y') only_save_Coding=1;
		else           only_save_Coding=0;
	}
	#endif
	printf("Change the board direction?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='N')
	{
		printf("Use the white pieces board?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')*i=0,*mode=1;else *i=0,*mode=2;
	}
	else *i=0,*mode=0;
	printf("Is white move?" YN);fflush(stdout);
	do{input=getchar();}while(!is_Y_N(&input));
	if(input=='Y')*i=0;else*i=1;
	return;
	#undef YN
}
#endif
static inline void GG(void)
{
	unsigned char input;
	#define YN "(Y;y;1/N;n;0):"
	#if __DEBUG__==0&&Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file)
	{
		printf("save(only Coding)?" YN);fflush(stdout);
		do{input=getchar();}while(!is_Y_N(&input));
		if(input=='Y')
		{
			open_file();
			for(size_t i=0;i<Step_now;++i)
				fprintf_output_Chessboard_Coding(Step_Save[i]),
				fputc('\n',Crazychessplusplus_file);
			closefile();
		}
	}
	#else
	(void)input;
	#endif
	closefile();
	DELT_STEP();
	#undef YN
}
#undef cuc
#undef bool
#endif
#ifndef chess_main_buffer_h
#define chess_main_buffer_h
#define cuc const unsigned char
static char input_buffer[7]={0};
static inline void clear_chessin(void){memset(input_buffer,0,sizeof(input_buffer));}
static inline unsigned char isChessboardLetter(cuc input,cuc mode)
{
	if(mode=='A')
		if((input>='1'&&input<='8')||(input>='a'&&input<='h'))
			return 1;
	if(mode=='N')
		if(input>='1'&&input<='8')return 1;
	if(mode=='L')
		if(input>='a'&&input<='h')return 1;
	return 0;
}
static inline unsigned char isChessLetter(cuc input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':return 1;
		default:                                return 0;
	}
}
static inline unsigned char isPAWNLetter(cuc input)
{
	switch(input)
	{
		case'Q':case'R':case'N':case'B':
		case'q':case'r':case'n':case'b':
			return 1;
		default:
			return 0;
	}
}
static inline unsigned char isOtherLetter(cuc input)
{
	switch(input)
	{
		case'O':case'G':case'1':case'x':case'F':case'U':case'u':case'[':return 1;
		default:                                                        return 0;
	}
}
static inline unsigned char compare_char_with_enumChesspiece(cuc DPP,cuc ichar,signed char enumC)
{
	if(DPP)
		switch(enumC)
		{
			case K:if(ichar=='K')return 1;break;
			case Q:if(ichar=='Q')return 1;break;
			case R:if(ichar=='R')return 1;break;
			case N:if(ichar=='N')return 1;break;
			case B:if(ichar=='B')return 1;break;
			case P:if(ichar=='P')return 1;break;
			case C:if(ichar==' ')return 1;break;
			default:                      break;
		}
	else
		switch(enumC)
		{
			case k:if(ichar=='K')return 1;break;
			case q:if(ichar=='Q')return 1;break;
			case r:if(ichar=='R')return 1;break;
			case n:if(ichar=='N')return 1;break;
			case b:if(ichar=='B')return 1;break;
			case p:if(ichar=='P')return 1;break;
			case C:if(ichar==' ')return 1;break;
			default:                      break;
		}
	return 0;
}
static unsigned char getchar_to_input_buffer(void)
{
	#if Crazychessplusplus_try_open_ifile==0
	#define Input_file stdin
	#endif
	RETURN_BEGIN:clear_chessin();
	unsigned char input,i=0;
	#define CONDITION !isChessLetter(input)&&!isChessboardLetter(input,'L')&&!isOtherLetter(input)&&input!='@'
	do{input=fgetc(Input_file);}while(CONDITION);
	#undef CONDITION
	if(isChessboardLetter(input,'L')||input=='x')
	{
		input_buffer[i++]=input;
		if(input!='x')
		{
			do{input=fgetc(Input_file);}while(input!='x'&&!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		if(input=='x')
		{
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(input!='\n'&&!isPAWNLetter(input));
			if(input=='\n'){ungetc('\n',Input_file);goto RETURN1;}
			input_buffer[i++]=input;
			goto RETURN1;
		}
		else if(isChessboardLetter(input,'N'))
		{
			do{input=fgetc(Input_file);}while(input!='\n'&&!isChessboardLetter(input,'L')&&!isPAWNLetter(input));
			if(input=='\n'){ungetc('\n',Input_file);goto RETURN1;}
			input_buffer[i++]=input;
			if(isPAWNLetter(input))goto RETURN1;
		}
		do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='-'&&input!='\n'&&!isPAWNLetter(input));
		if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
		if(input=='-')
		{
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(input!='R'&&input!='Q'&&input!='r'&&input!='q');
		}
		input_buffer[i++]=input;
	}
	else if(isChessLetter(input))
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='@'&&!isChessboardLetter(input,'A')&&input!='x');
		input_buffer[i++]=input;
		if(input=='@')
		{
			deal:
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		else
		{
			if(isChessboardLetter(input,'N'))
			{
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
				}
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
				input_buffer[i++]=input;
			}
			else
			{
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'A')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else if(isChessboardLetter(input,'L'))
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else
				{
					do{input=fgetc(Input_file);}while(input!='\n'&&!isChessboardLetter(input,'L')&&input!='x');
					if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
					input_buffer[i++]=input;
					if(input=='x')
					{
						do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
						input_buffer[i++]=input;
					}
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
			}
		}
	}
	else if(input=='@')
	{
		input_buffer[i++]='P';
		input_buffer[i++]='@';
		goto deal;
	}
	else if(input=='G')
	{
		#if 0
		static unsigned char GiveUP[6]={'i','v','e',' ','u','p'};
		input_buffer[i++]=input;
		for(signed char j=0;i<=5;++j)
		{
			do{input=fgetc(Input_file);}while
			(input!=GiveUP[j]&&input!=GiveUP[j]+'A'-'a');
			input_buffer[i++]=input;
		}
		#else
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='G');
		input_buffer[i++]=input;
		#endif
	}
	else if(input=='1')
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='/');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='2');
		input_buffer[i++]=input;
	}
	else if(input=='F')
	{
		input_buffer[i++]='F';
	}
	else if(input=='U'||input=='u')
	{
		input_buffer[i++]='U';
		do{input=fgetc(Input_file);}while(input!='N'&&input!='n');
		input_buffer[i++]='N';
		do{input=fgetc(Input_file);}while(input!='D'&&input!='d');
		input_buffer[i++]='D';
		do{input=fgetc(Input_file);}while(input!='O'&&input!='o');
		input_buffer[i++]='O';
	}
	else if(input=='[')
	{
		if(STR.buffer_command==1)
		{
			while(fgetc(Input_file)!='\n');
			goto RETURN_BEGIN;
		}
		static unsigned char str_EOF[19]="nd of File-input]]";
		static unsigned char str_SOF[24]="op of once File-input]]";
		fputc_('\n'),fputc_('#'),fputc_(input);
		do{input=fgetc(Input_file);}while(input!='[');            fputc_(input);
		do{input=fgetc(Input_file);}while(input!='E'&&input!='S');fputc_(input);
		#define str_OF(x,y) \
			do{input=fgetc(Input_file);}while(input!='O'&&input!=x);fputc_(input);\
			if(input==x)\
				for(signed char j=0;j<(signed char)sizeof(str_##y##OF);++j)\
				{\
					do{input=fgetc(Input_file);}while(input!=str_##y##OF[j]);\
					fputc_(input);\
				}\
			else\
			{\
				do{input=fgetc(Input_file);}while(input!='F');fputc_(input);\
				do{input=fgetc(Input_file);}while(input!=']');fputc_(input);\
				do{input=fgetc(Input_file);}while(input!=']');fputc_(input);\
			}
		#if Crazychessplusplus_try_open_ifile==1
		if(input=='E'){str_OF('n',E);fgetc(Input_file);Input_file=stdin,Const_Input_file=stdin;}
		else          {str_OF('t',S);fgetc(Input_file);Input_file=stdin;}
		#else
		if(input=='E'){str_OF('n',E);fgetc(Input_file);}
		else          {str_OF('t',S);fgetc(Input_file);}
		#endif
		#undef str_OF
		STR.buffer_command=1;
		goto RETURN_BEGIN;
	}
	#if 0
	else if(input=='O')
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='-');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='O');
		input_buffer[i++]=input;
		input=fgetc(Input_file);
		if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
		do{input=fgetc(Input_file);}while(input!='-');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='O');
		input_buffer[i++]=input;
	}
	#endif
	#if 0
	else if(input==(unsigned char)EOF)clearerr(Input_file);
	#endif
	RETURN0:
	STR.buffer_command=0;
	if(Input_file!=stdin)printf("%s\n",input_buffer),fflush(stdout);
	while(fgetc(Input_file)!='\n');
	return 0;
	RETURN1:
	STR.buffer_command=0;
	if(Input_file!=stdin)printf("%s\n",input_buffer),fflush(stdout);
	while(fgetc(Input_file)!='\n');
	return 1;
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
}
static inline char*getchars_(void)
{
	return input_buffer;
}
static inline char getchar_(void)
{
	char output;
	output=input_buffer[0];
	memmove(input_buffer,input_buffer+1,sizeof(input_buffer)-1);
	return output;
}
static inline char getlast_(void)
{
	for(signed char i=6;i>=0;--i)
		if(input_buffer[i]!='\0')
			return input_buffer[i];
	return placeholder_z;
}
static inline void ungetc_(cuc input)
{
	memmove(input_buffer+1,input_buffer,sizeof(input_buffer)-1);
	input_buffer[0]=input;
}
#undef cuc
#endif
#ifndef chessK_h
#define chessK_h
#define C(x,y) (DPP?x:y)
#define cuc const unsigned char
static inline unsigned char KR_castling(cuc DPP,cuc Kposition,cuc Rposition)
{
	const unsigned char Kline=line(Kposition),Krow=row(Kposition);
	const unsigned char Rline=line(Rposition),Rrow=row(Rposition);
	#define AC_check(x,y) \
		(Cheak_Chessboard[Kline+x][Krow+y]==C(Black_C,White_C)||Cheak_Chessboard[Kline+x][Krow+y]==both_iC)
	if(Chessboard[Kline][Krow]!=C(K,k)||Chessboard[Rline][Rrow]!=C(R,r))goto fERROR;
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
	Check_check();if(is_check(DPP)){Undo_Step(0);goto ERROR;}
	return 0;ERROR: Chessboard[Rline][Rrow]=C(R,r);fERROR:return 1;
}
static inline unsigned char KQ_castling(cuc DPP,cuc Kposition,cuc Qposition)
{
	const unsigned char Kline=line(Kposition),Krow=row(Kposition);
	const unsigned char Qline=line(Qposition),Qrow=row(Qposition);
	const signed char cPosition[12]={-32,-17,-16,-15,-02,-01,+01,+02,+15,+16,+17,+32};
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
	Check_check();if(is_check(DPP)){Undo_Step(0);goto ERROR;}
	return 0;ERROR:return 1;
}
static inline void auto_Check_Cmate_check_K(cuc line,cuc row)
{
	#define thisPosition Cheak_Chessboard[line+forline[i]][row+forrow[i]]
	#define Cf(x,y,z) (thisPosition==x||thisPosition==both_iC?y:z)
	const signed char forline[8]={-1,+0,+1,-1,+1,-1,+0,+1};
	const signed char forrow [8]={-1,-1,-1,+0,+0,+1,+1,+1};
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
static inline unsigned char CanMove_K(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	const signed char cfPosition[8]={-17,-16,-15,-01,+01,+15,+16,+17};
	const signed char cjPosition[8]={-34,-32,-30,-02,+02,+30,+32,+34};
	const signed char    forline[8]={ -1, +0, +1, -1, +1, -1, +0, +1};
	const signed char    forrow [8]={ -1, -1, -1, +0, +0, +1, +1, +1};
	Chessboard[frline][frrow]=C(k,K);
	#define AC_check(x,y) Cheak_Chessboard[x][y]==C(Black_C,White_C)||Cheak_Chessboard[x][y]==both_iC
	if(C(Chessboard[toline][torow]>0,Chessboard[toline][torow]<0))goto ERROR;
	if(AC_check(toline,torow))                                    goto ERROR;
	#undef AC_check
	#define Condition(x,y) if(frPosition+c##x##Position[i]==toPosition&&y)goto CONTINUE
	#define I(x,y) (y+(((y+x>7)||(y+x<0))?0:(x+y)))
	#define Check(x,y) (DPP?Chessboard[I(x,frline)][I(y,frrow)]>0:Chessboard[I(x,frline)][I(y,frrow)]<0)
	for(signed char i=0;i<=7;++i)Condition(f,1);
	for(signed char i=0;i<=7;++i)Condition(j,Check(forline[i],forrow[i]));
	#undef Check
	#undef I
	#undef Condition
	ERROR:    Chessboard[frline][frrow]=C(K,k);return 0;
	CONTINUE: Chessboard[frline][frrow]=C(K,k);return 1;
}
static inline unsigned char Move_K(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(!CanMove_K(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(K,k);
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef C
#endif
#ifndef chessQ_h
#define chessQ_h
#define C(x,y) (DPP?x:y)
#define cuc const unsigned char
static inline void auto_Check_Cmate_check_Q(cuc line,cuc row)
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
static inline unsigned char CanMove_Q(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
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
	return 1;ERROR:return 0;
}
static inline unsigned char Move_Q(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(!CanMove_Q(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(Q,q);
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef C
#endif
#ifndef chessR_h
#define chessR_h
#define C(x,y) (DPP?x:y)
#define cuc const unsigned char
static inline void auto_Check_Cmate_check_R(cuc line,cuc row)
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
static inline unsigned char CanMove_R(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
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
	return 1;ERROR:return 0;
}
static inline unsigned char Move_R(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(!CanMove_R(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(R,r);
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef C
#endif
#ifndef chessN_h
#define chessN_h
#define C(x,y) (DPP?x:y)
#define cuc const unsigned char
static inline void auto_Check_Cmate_check_N(cuc line,cuc row)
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
static inline unsigned char CanMove_N(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const signed char cPosition[8]={-33,-31,-18,-14,+14,+18,+31,+33};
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
	return 1;ERROR:return 0;
}
static inline unsigned char Move_N(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(!CanMove_N(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(N,n);
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef C
#endif
#ifndef chessB_h
#define chessB_h
#define C(x,y) (DPP?x:y)
#define cuc const unsigned char
static inline void auto_Check_Cmate_check_B(cuc line,cuc row)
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
static inline unsigned char CanMove_B(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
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
	}
	else goto ERROR;
	return 1;ERROR:return 0;
}
static inline unsigned char Move_B(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(!CanMove_B(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(B,b);
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef C
#endif
#ifndef chessP_h
#define chessP_h
#define C(x,y) (DPP?x:y)
#define PAWN \
	do\
	{\
		switch(getlast_())\
		{\
			case'Q':Chessboard[toline][torow]=Q;break;\
			case'R':Chessboard[toline][torow]=R;break;\
			case'N':Chessboard[toline][torow]=N;break;\
			case'B':Chessboard[toline][torow]=B;break;\
			case'q':Chessboard[toline][torow]=q;break;\
			case'r':Chessboard[toline][torow]=r;break;\
			case'n':Chessboard[toline][torow]=n;break;\
			case'b':Chessboard[toline][torow]=b;break;\
			default:\
				if(STR.unCmate)Chessboard[toline][torow]=C(Q,q);\
				else goto ERROR;\
		}\
	}while(0)
#define cuc const unsigned char
static inline char getlast_(void);
static inline void auto_Check_Cmate_check_P(cuc line,cuc row)
{
	#define thisPosition(x,y) Cheak_Chessboard[line+x][row+y]
	#define Cf(t,x,y,z) t=(t==x||t==both_iC?y:z)
	if(Chessboard[line][row]>0)
	{
		if(row!=0&&line!=0) Cf(thisPosition(-1,-1),Black_C,both_iC,White_C);
		if(row!=7&&line!=0) Cf(thisPosition(-1,+1),Black_C,both_iC,White_C);
	}
	else if(Chessboard[line][row]<0)
	{
		if(row!=0&&line!=7) Cf(thisPosition(+1,-1),White_C,both_iC,Black_C);
		if(row!=7&&line!=7) Cf(thisPosition(+1,+1),White_C,both_iC,Black_C);
	}
	#undef Cf
	#undef thisPosition
}
static inline unsigned char CanMove_P(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition);
	if(frPosition+C(-16,+16)==toPosition&&Chessboard[toline][torow]==C)return 1;
	else if
	(
		frPosition+C(-32,+32)==toPosition&&C(frline==6,frline==1)
		&&Chessboard[toline+C(+1,-1)][torow]==C&&Chessboard[toline][torow]==C
	)return 1;
	else if(frPosition+C(-15,+17)==toPosition||frPosition+C(-17,+15)==toPosition)
	{
		if     (C(Chessboard[toline][torow]<C,Chessboard[toline][torow]>C))return 1;
		else if(toPosition+C(+16,-16)==Pawn&&Chessboard[toline][torow]==C) return 1;
		else                                                               return 0;
	}
	else return 0;
}
static inline unsigned char Move_P(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char toline=line(toPosition),torow=row(toPosition);
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if(frPosition+C(-16,+16)==toPosition&&Chessboard[toline][torow]==C)
	{
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
		if(toline==C(0,7)) PAWN;
	}
	else if
	(
		frPosition+C(-32,+32)==toPosition&&C(frline==6,frline==1)
		&&Chessboard[toline+C(+1,-1)][torow]==C&&Chessboard[toline][torow]==C
	)
	{
		Pawn=toPosition;
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
	}
	else if(frPosition+C(-15,+17)==toPosition||frPosition+C(-17,+15)==toPosition)
	{
		if(C(Chessboard[toline][torow]<C,Chessboard[toline][torow]>C))
		{
			which_chesspiece(toline,torow);
			Chessboard[frline][frrow]=C;
			Chessboard[toline][torow]=C(P,p);
			if(toline==C(0,7)) PAWN;
		}
		else if(toPosition+C(+16,-16)==Pawn&&Chessboard[toline][torow]==C)
		{
			which_chesspiece(toline+C(+1,-1),torow);
			Chessboard[frline         ][frrow]=C;
			Chessboard[toline         ][torow]=C(P,p);
			Chessboard[toline+C(+1,-1)][torow]=C;
		}
		else return 1;
	}
	else goto ERROR;
	Check_check();if(is_check(DPP))goto ERROR;
	return 0;ERROR:Undo_Step(0);return 1;
}
#undef cuc
#undef PAWN
#undef C
#endif
#ifndef chess_main_fun_h
#define chess_main_fun_h
#if Crazychessplusplus_Use_ANSI
	#define col_fg(r,g,b) "\033[38;2;"#r";"#g";"#b"m"
	#define col_bg(r,g,b) "\033[48;2;"#r";"#g";"#b"m"
	#define cls_col       "\033[0m\033[K"
#else
	#define col_fg(r,g,b) ""
	#define col_bg(r,g,b) ""
	#define cls_col       ""
#endif
#define bool flag
#define cuc const unsigned char
static inline unsigned char check_chesspiece_is_true_Q(cuc chesspiece,cuc line,cuc row)
{
	unsigned char bool=0;
	if(Step>=Crazychessplusplus_First_put_step)
	{
		if(                 !Chessboard[line  ][row  ])++bool;
		if(line!=7        &&!Chessboard[line+1][row  ])++bool;
		if(line!=0        &&!Chessboard[line-1][row  ])++bool;
		if(         row!=7&&!Chessboard[line  ][row+1])++bool;
		if(         row!=0&&!Chessboard[line  ][row-1])++bool;
		if(line!=7&&row!=0&&!Chessboard[line+1][row-1])++bool;
		if(line!=7&&row!=7&&!Chessboard[line+1][row+1])++bool;
		if(line!=0&&row!=7&&!Chessboard[line-1][row+1])++bool;
		if(line!=0&&row!=0&&!Chessboard[line-1][row-1])++bool;
		if(line<=5        &&!Chessboard[line+2][row  ])++bool;
		if(line>=2        &&!Chessboard[line-2][row  ])++bool;
		if(         row<=5&&!Chessboard[line  ][row+2])++bool;
		if(         row>=2&&!Chessboard[line  ][row-2])++bool;
	}
	if(bool!=13)
	{
		if(Chessboard[line][row]!=C)goto ERROR;
		switch(chesspiece)
		{
			case'Q':if(!Crazyhouse_piece_W[0])goto ERROR;--Crazyhouse_piece_W[0];break;
			case'q':if(!Crazyhouse_piece_B[0])goto ERROR;--Crazyhouse_piece_B[0];break;
			default:                          goto ERROR;
		}
	}
	return 1;ERROR:return 0;
}
static inline unsigned char check_chesspiece_is_true_O(cuc chesspiece,cuc line,cuc row)
{
	unsigned char bool=0;
	if(chesspiece=='P'&&(line==0||line==7))goto ERROR;
	if(Step>=Crazychessplusplus_First_put_step)
	{
		if(                 !Chessboard[line  ][row  ])++bool;
		if(line!=7        &&!Chessboard[line+1][row  ])++bool;
		if(line!=0        &&!Chessboard[line-1][row  ])++bool;
		if(         row!=7&&!Chessboard[line  ][row+1])++bool;
		if(         row!=0&&!Chessboard[line  ][row-1])++bool;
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
			case'R':if(!Crazyhouse_piece_W[1])goto ERROR;--Crazyhouse_piece_W[1];break;
			case'N':if(!Crazyhouse_piece_W[2])goto ERROR;--Crazyhouse_piece_W[2];break;
			case'B':if(!Crazyhouse_piece_W[3])goto ERROR;--Crazyhouse_piece_W[3];break;
			case'P':if(!Crazyhouse_piece_W[4])goto ERROR;--Crazyhouse_piece_W[4];break;
			case'r':if(!Crazyhouse_piece_B[1])goto ERROR;--Crazyhouse_piece_B[1];break;
			case'n':if(!Crazyhouse_piece_B[2])goto ERROR;--Crazyhouse_piece_B[2];break;
			case'b':if(!Crazyhouse_piece_B[3])goto ERROR;--Crazyhouse_piece_B[3];break;
			case'p':if(!Crazyhouse_piece_B[4])goto ERROR;--Crazyhouse_piece_B[4];break;
			default:                          goto ERROR;
		}
	}
	return 1;ERROR:return 0;
}
static inline void clear_check(void)
{
	memset(Cheak_Chessboard,both_uC,sizeof(Cheak_Chessboard));
}
static inline void Check_check(void)
{
	clear_check();
	for(signed char i=0;i<=7;++i)
		for(signed char j=0;j<=7;++j)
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
static inline unsigned char Can_Move_to(cuc DPP,cuc frPosition,cuc toPosition)
{
	const unsigned char frline=line(frPosition),frrow=row(frPosition);
	if( DPP)
		switch(Chessboard[frline][frrow])
		{
			#define MOVE(x,y) \
				if(CanMove_##x(DPP,frPosition,toPosition))return y;break
			case Q: MOVE(Q,1);case R: MOVE(R,2);
			case N: MOVE(N,3);case B: MOVE(B,4);
			case P: MOVE(P,5);default:break;
			#undef MOVE
		}
	if(!DPP)
		switch(Chessboard[frline][frrow])
		{
			#define MOVE(x,y) \
				if(CanMove_##x(DPP,frPosition,toPosition))return y;break
			case q: MOVE(Q,1);case r: MOVE(R,2);
			case n: MOVE(N,3);case b: MOVE(B,4);
			case p: MOVE(P,5);default:break;
			#undef MOVE
		}
	return 0;
}
static inline unsigned char Try_Move_to(cuc DPP,cuc toPosition)
{
	STR.unCmate=1;
	if( DPP)
		for(signed char i=0;i<=7;++i)
			for(signed char j=0;j<=7;++j)
				switch(Chessboard[i][j])
				{
					#define MOVE(x) \
						if(Move_##x(DPP,posf(i,j),toPosition))continue;else goto EXIT;
					case Q: MOVE(Q);case R: MOVE(R);
					case N: MOVE(N);case B: MOVE(B);
					case P: MOVE(P);default:break;
					#undef MOVE
				}
	if(!DPP)
		for(signed char i=0;i<=7;++i)
			for(signed char j=0;j<=7;++j)
				switch(Chessboard[i][j])
				{
					#define MOVE(x) \
						if(Move_##x(DPP,posf(i,j),toPosition))continue;else goto EXIT;
					case q: MOVE(Q);case r: MOVE(R);
					case n: MOVE(N);case b: MOVE(B);
					case p: MOVE(P);default:break;
					#undef MOVE
				}
	STR.unCmate=0;return 0;
	EXIT:STR.unCmate=0;Undo_Step(0);return 1;
}
static inline unsigned char Cmate_check(cuc DPP)
{
	const signed char cjPosition[8]={-34,-32,-30,-02,+02,+30,+32,+34};
	unsigned char count=0,Position,COUNT=0,CanMoveTo,checkline=0,checkrow=0;
	signed char LINE,ROW;
	Check_check();
	if(!is_check(DPP))return 0;
	MODE=isCheck;
	#define thisPosition Cheak_Chessboard[i][j]
	#define thisPositionBEcheck \
		thisPosition==(DPP?Black_C:White_C)||thisPosition==both_iC\
		||(DPP?Chessboard[i][j]>0:Chessboard[i][j]<0)
	#define C(x,y) (DPP?x:y)
	for(LINE=0;LINE<=7;++LINE)
		for(ROW=0;ROW<=7;++ROW)
			if(Chessboard[LINE][ROW]==C(K,k))
				goto CONTINUE;
	CONTINUE:
	Position=posf(LINE,ROW);
	for(signed char i=(LINE>0?LINE-1:LINE);i<=LINE+1&&i<=7;++i)
		for(signed char j=(ROW>0?ROW-1:ROW);j<=ROW+1&&j<=7;++j,++COUNT)
			if(thisPositionBEcheck)++count;
	if(count!=COUNT)return 0;
	#undef C
	#undef thisPositionBEcheck
	#undef thisPosition
	#define CDT (line(Position+cjPosition[i])<8&&row(Position+cjPosition[i])<8)
	for(signed char i=0;i<=7;++i)
		if(Position+cjPosition[i]>=0&&CDT)
			if(CanMove_K(DPP,Position,Position+cjPosition[i]))
				return 0;
	#undef CDT
	#define T(x,y) Try_Move_to(DPP,posf(x,y))
	for(signed char i=0,ccount=0;i<=7;++i)
		for(signed char j=0;j<=7;++j)
		{
			CanMoveTo=Can_Move_to(!DPP,posf(i,j),Position);
			if(!CanMoveTo)continue;
			++ccount;
			if(ccount==2)
				return 1;
			checkline=i,checkrow=j;
			if(T(i,j))
				return 0;
			else if(CanMoveTo==3)
				return 1;
		}
	if(LINE>checkline&&ROW==checkrow)
		for(signed char i=LINE;i>checkline;--i)
			if(T(i,ROW))
				return 0;else{}else
	if(LINE<checkline&&ROW==checkrow)
		for(signed char i=LINE;i<checkline;++i)
			if(T(i,ROW))
				return 0;else{}else
	if(LINE==checkline&&ROW>checkrow)
		for(signed char j=ROW;j>checkrow;--j)
			if(T(LINE,j))
				return 0;else{}else
	if(LINE==checkline&&ROW<checkrow)
		for(signed char j=ROW;j<checkrow;++j)
			if(T(LINE,j))
				return 0;else{}else
	if(LINE>checkline&&ROW>checkrow)
		for(signed char i=LINE,j=ROW;i>checkline&&j>checkrow;--i,--j)
			if(T(i,j))
				return 0;else{}else
	if(LINE>checkline&&ROW<checkrow)
		for(signed char i=LINE,j=ROW;i>checkline&&j<checkrow;--i,++j)
			if(T(i,j))
				return 0;else{}else
	if(LINE<checkline&&ROW>checkrow)
		for(signed char i=LINE,j=ROW;i<checkline&&j>checkrow;++i,--j)
			if(T(i,j))
				return 0;else{}else
	if(LINE<checkline&&ROW<checkrow)
		for(signed char i=LINE,j=ROW;i<checkline&&j<checkrow;++i,++j)
			if(T(i,j))
				return 0;else{}else
	{return 1;}return placeholder_z;
	#undef T
}
#define Tmove \
	switch(wbuffer[0])\
	{\
		case'K':if(!Move_K(DPP,frPosition,toPosition))goto CONTINUE;break;\
		case'Q':if(!Move_Q(DPP,frPosition,toPosition))goto CONTINUE;break;\
		case'R':if(!Move_R(DPP,frPosition,toPosition))goto CONTINUE;break;\
		case'N':if(!Move_N(DPP,frPosition,toPosition))goto CONTINUE;break;\
		case'B':if(!Move_B(DPP,frPosition,toPosition))goto CONTINUE;break;\
		case'P':if(!Move_P(DPP,frPosition,toPosition))goto CONTINUE;break;\
		default:                                                    break;\
	}\
	goto ERROR
#define Wmove \
	case K:case k:MOVE(K);\
	case Q:case q:MOVE(Q);\
	case R:case r:MOVE(R);\
	case N:case n:MOVE(N);\
	case B:case b:MOVE(B);\
	case P:case p:MOVE(P);\
	default:break
static unsigned char input(cuc DPP,unsigned char output[7])
{
	signed char move=getchar_to_input_buffer();
	memcpy(output,getchars_(),7);
	  signed char chesspiece=getchar_();
	unsigned char frPosition=CB_max,toPosition=CB_max,wPosition,wbuffer[7],i,count;
	if(isChessLetter(chesspiece)||chesspiece=='P'||isOtherLetter(chesspiece)||move==1)
	{
		if(chesspiece=='G'){MODE=Give_UP;goto CMDEND;}
		if(chesspiece=='1'){MODE=GetHalf;goto CMDEND;}
		if(chesspiece=='F'){MODE=FLUSH_C;goto CMDEND;}
		if(chesspiece=='U'){MODE=Undo_Sp;goto CMDEND;}
		move=chesspiece;
		chesspiece=getchar_();
		if(chesspiece=='@')
		{
			frPosition=  (getchar_()-'a');
			toPosition=7-(getchar_()-'1');
			switch(move)
			{
				#define C(x,y) (DPP?x:y)
				case'Q':if(check_chesspiece_is_true_Q(DPP?'Q':'q',toPosition,frPosition))
						{Chessboard[toPosition][frPosition]=C(Q,q);break;}goto ERROR;
				case'R':if(check_chesspiece_is_true_O(DPP?'R':'r',toPosition,frPosition))
						{Chessboard[toPosition][frPosition]=C(R,r);break;}goto ERROR;
				case'N':if(check_chesspiece_is_true_O(DPP?'N':'n',toPosition,frPosition))
						{Chessboard[toPosition][frPosition]=C(N,n);break;}goto ERROR;
				case'B':if(check_chesspiece_is_true_O(DPP?'B':'b',toPosition,frPosition))
						{Chessboard[toPosition][frPosition]=C(B,b);break;}goto ERROR;
				case'P':if(check_chesspiece_is_true_O(DPP?'P':'p',toPosition,frPosition))
						{Chessboard[toPosition][frPosition]=C(P,p);break;}goto ERROR;
				default:goto ERROR;
				#undef C
			}
			toPosition=(toPosition<<4)|frPosition;
			frPosition=CB_max;
			Check_check();
			if(is_check( DPP)){Undo_Step(0);goto ERROR;   }
			if(is_check(!DPP)){MODE=isCheck;goto CONTINUE;}
			goto CONTINUE;
		}
		ungetc_(chesspiece);
		ungetc_(move);
		if(move=='x'||isChessboardLetter(move,'A'))move=1,wbuffer[0]='P';else move=0;
		memcpy(wbuffer+move,getchars_(),sizeof(wbuffer)-move);
		for(wPosition=6;;--wPosition)
			if(wbuffer[wPosition]!=0&&!isPAWNLetter(wbuffer[wPosition]))
			{
				frPosition=  (wbuffer[wPosition-1]-'a');
				toPosition=7-(wbuffer[wPosition  ]-'1');
				break;
			}
		#define Position Chessboard[toPosition][frPosition]
		if(wbuffer[wPosition-2]=='x')
			if(      wbuffer[0]!='P'&&Position==C)
				goto ERROR;else
			if( DPP&&wbuffer[0]=='P'&&Position==C&&(toPosition<<4|frPosition)!=Pawn-16)
				goto ERROR;else
			if(!DPP&&wbuffer[0]=='P'&&Position==C&&(toPosition<<4|frPosition)!=Pawn+16)
				goto ERROR;
			else{}
		else if(Position!=C)goto ERROR;
		#undef Position
		toPosition=(toPosition<<4)|frPosition;
		for(wPosition-=2;;--wPosition)
			if(isChessLetter(wbuffer[wPosition])||wbuffer[wPosition]=='P')
			{
				for(i=0,count=0;i<=7;++i)
					for(signed char j=0;j<=7;++j)
						if(compare_char_with_enumChesspiece(DPP,wbuffer[0],Chessboard[i][j]))
						{
							switch(Chessboard[i][j])
							{
								#define MOVE(x) \
									if(CanMove_##x(DPP,posf(i,j),toPosition))\
										++count,frPosition=posf(i,j);\
									if(count>1){Undo_Step(0);printf("ok"),fflush(stdout);goto ERROR;}\
									break;
								Wmove;
								#undef MOVE
							}
						}
				Tmove;
			}
			else if(wbuffer[wPosition]=='x')continue;
			else
			{
				if(isChessboardLetter(wbuffer[wPosition],'N')&&isChessboardLetter(wbuffer[wPosition-1],'L'))
				{
					frPosition=posf(7-wbuffer[wPosition]+'1',(wbuffer[wPosition-1]-'a'));
					switch(Chessboard[7-wbuffer[wPosition]+'1'][wbuffer[wPosition-1]-'a'])
					{
						#define MOVE(x) \
							if(!Move_##x(DPP,frPosition,toPosition))goto CONTINUE;break
						Wmove;
						#undef MOVE
					}
				}
				else if(isChessboardLetter(wbuffer[wPosition],'N'))
				{
					for(i=0,count=0;i<=7;++i)
						if(compare_char_with_enumChesspiece(DPP,wbuffer[0],Chessboard[7-wbuffer[wPosition]+'1'][i]))
							switch(Chessboard[7-wbuffer[wPosition]+'1'][i])
							{
								#define MOVE(x) \
									if(CanMove_##x(DPP,posf(7-wbuffer[wPosition]+'1',i),toPosition))\
										++count,frPosition=posf(7-wbuffer[wPosition]+'1',i);\
									if(count>1){Undo_Step(0);goto ERROR;}\
									break;
								Wmove;
								#undef MOVE
							}
					Tmove;
				}
				else if(isChessboardLetter(wbuffer[wPosition],'L'))
				{
					for(i=0,count=0;i<=7;++i)
						if(compare_char_with_enumChesspiece(DPP,wbuffer[0],Chessboard[i][wbuffer[wPosition]-'a']))
						{
							switch(Chessboard[i][wbuffer[wPosition]-'a'])
							{
								#define MOVE(x) \
									if(CanMove_##x(DPP,posf(i,wbuffer[wPosition]-'a'),toPosition))\
										++count,frPosition=posf(i,wbuffer[wPosition]-'a');\
									if(count>1){Undo_Step(0);goto ERROR;}\
									break;
								Wmove;
								#undef MOVE
							}
						}
					Tmove;
				}
				else goto ERROR;
			}
		goto ERROR;
	}
	else
	{
		ungetc_(chesspiece);
		#define LINE_FILL_DEF (7-(getchar_()-'1'))<<4
		frPosition =(getchar_()-'a');
		frPosition|=LINE_FILL_DEF   ;
		toPosition =(getchar_()-'a');
		toPosition|=LINE_FILL_DEF   ;
		#undef LINE_FILL_DEF
		if( DPP&&Chessboard[line(frPosition)][row(frPosition)]<=0)goto ERROR;
		if(!DPP&&Chessboard[line(frPosition)][row(frPosition)]>=0)goto ERROR;
		chesspiece=getchar_();
		if(chesspiece=='-'&&!is_check(DPP))
		{
			chesspiece=getchar_();
			if(chesspiece=='R'||chesspiece=='r')
				{if(KR_castling(DPP,frPosition,toPosition))goto ERROR;}
			else if(chesspiece=='Q'||chesspiece=='q')
				{if(KQ_castling(DPP,frPosition,toPosition))goto ERROR;}
			goto CONTINUE;
		}
		else
			ungetc_(chesspiece);
		switch(Chessboard[line(frPosition)][row(frPosition)])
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
	#if Crazychessplusplus_draw_Move==1
	fr_BD_DPP_draw=frPosition;
	to_BD_DPP_draw=toPosition;
	#endif
	printf(cls_col "\n");
	return 0;
	ERROR:
	printf(cls_col col_bg(255,0,0) col_fg(255,255,255) "Error Move" cls_col "\n");
	#if 0
	save_fprintf("{%s}",getchars_());
	#endif
	return 1;
	CMDEND:
	printf(cls_col);
	return 0;
}
#undef Wmove
#undef Tmove
static inline void print_Chesspiece_point(const signed char i,const signed char j)
{
	#if Crazychessplusplus_Use_Uchesspiece==0
	#define Putchar(x) putchar(x);fputc_(x);
	Putchar(' ');
	switch(Chessboard[i][j])
	{
		case K:  Putchar('K');break;
		case Q:  Putchar('Q');break;
		case R:  Putchar('R');break;
		case N:  Putchar('N');break;
		case B:  Putchar('B');break;
		case P:  Putchar('P');break;
		case k:  Putchar('k');break;
		case q:  Putchar('q');break;
		case r:  Putchar('r');break;
		case n:  Putchar('n');break;
		case b:  Putchar('b');break;
		case p:  Putchar('p');break;
		default: Putchar(' ');break;
	}
	#undef Putchar
	#elif Crazychessplusplus_Use_Uchesspiece==1
	#define Putchar(x,y) printf(x);fputc_(y);
	Putchar(c_Uchesspiece,' ');
	switch(Chessboard[i][j])
	{
		case K:  Putchar(K_Uchesspiece,'K');break;
		case Q:  Putchar(Q_Uchesspiece,'Q');break;
		case R:  Putchar(R_Uchesspiece,'R');break;
		case N:  Putchar(N_Uchesspiece,'N');break;
		case B:  Putchar(B_Uchesspiece,'B');break;
		case P:  Putchar(P_Uchesspiece,'P');break;
		case k:  Putchar(k_Uchesspiece,'k');break;
		case q:  Putchar(q_Uchesspiece,'q');break;
		case r:  Putchar(r_Uchesspiece,'r');break;
		case n:  Putchar(n_Uchesspiece,'n');break;
		case b:  Putchar(b_Uchesspiece,'b');break;
		case p:  Putchar(p_Uchesspiece,'p');break;
		default: Putchar(C_Uchesspiece,' ');break;
	}
	#undef Putchar
	#endif
}
#define Print_unline(x) \
	do{\
		printf(col_bg(50,150,255) col_fg(000,000,000));\
		if(BD){printf("%s",x?" B":" W");save_fprintf(x?" B":" W");}\
		else  {printf("%s",x?" W":" B");save_fprintf(x?" W":" B");}\
		printf(col_bg(120,255,120) col_fg(000,000,000));\
		if(BD){printf(" a b c d e f g h");save_fprintf(" a b c d e f g h");}\
		else  {printf(" h g f e d c b a");save_fprintf(" h g f e d c b a");}\
		printf(cls_col "\n");fputc_('\n');\
	}while(0)
#define Print_QR(x,y) \
	do{\
		printf(Crazychessplusplus_Crazyhouse_draw);\
		printf("     " y "  ");save_fprintf("     " y "  ");\
		printf("Q:%d ",x[0]);  save_fprintf("Q:%d ",x[0]);\
		printf("R:%d ",x[1]);  save_fprintf("R:%d ",x[1]);\
		printf(cls_col);\
	}while(0)
#define Print_NBP(x) \
	do{\
		printf(Crazychessplusplus_Crazyhouse_draw);\
		printf("    ");        save_fprintf("    ");\
		printf("N:%d ",x[2]);  save_fprintf("N:%d ",x[2]); \
		printf("B:%d ",x[3]);  save_fprintf("B:%d ",x[3]); \
		printf("P:%d ",x[4]);  save_fprintf("P:%d ",x[4]); \
		printf(cls_col);\
	}while(0)
static inline unsigned char check_return_num(cuc DPP)
{
	fputc_('\n');
	#if Crazychessplusplus_try_open_ifile==0
	#define Input_file stdin
	#endif
	#define YN "(Y;y;1/N;n;0):"
	unsigned char input_;
	if(MODE==Give_UP)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
		#endif
		MODE=Clear_M;
		printf(col_bg(170,100,100) col_fg(0,0,0) "%s is GiveUp\n" cls_col,DPP?"white":"black");
		save_fprintf("[[%s is GiveUp #%d]]\n",DPP?"white":"black",Give_UP);
		fflush(stdout);
		return Give_UP;
	}
	else if(MODE==GetHalf)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
		#endif
		MODE=Clear_M;
		printf(col_bg(0,130,130) col_fg(0,0,0) "%s is peace talks" cls_col YN,DPP?"white":"black");
		save_fprintf("[[%s is Peace talks #%d]]" YN,DPP?"white":"black",GetHalf);
		fflush(stdout);
		#if Crazychessplusplus_try_open_ifile==1
		if(Input_file!=stdin)while(fgetc(Input_file)!=':');
		#endif
		do{input_=fgetc(Input_file);}while(!is_Y_N(&input_));
		if(input_=='Y'){save_fprintf("Y\n");             return GetHalf;}
		else           {save_fprintf("N\n");Step_DETE(0);return reFFend;}
	}
	else if(MODE==Undo_Sp)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
		#endif
		MODE=Clear_M;
		printf(col_bg(255,150,40) col_fg(0,0,0) "%s want Undo Step" cls_col YN,DPP?"white":"black");
		save_fprintf("[[%s want Undo Step #%d]]" YN,DPP?"white":"black",Undo_Sp);
		fflush(stdout);
		#if Crazychessplusplus_try_open_ifile==1
		if(Input_file!=stdin)while(fgetc(Input_file)!=':');
		#endif
		do{input_=fgetc(Input_file);}while(!is_Y_N(&input_));
		if(Step<=2)
		{
			printf(col_bg(255,0,0) col_fg(0,0,0) "Error Cant undo" cls_col "\n\n");
			fputc_(input_);save_fprintf("\nError Cant undo\n\n");
			Step_DETE(0);return Undo_Sp;
		}
		printf("\n");
		if(input_=='Y'){save_fprintf("Y\n");Undo_Step(2);Step_DETE(2);return Undo_Sp;}
		else           {save_fprintf("N\n");             Step_DETE(0);return Undo_Sp;}
	}
	else if(MODE==FLUSH_C)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=CB_max,to_BD_DPP_draw=CB_max;
		#endif
		MODE=Clear_M;
		Step_DETE(0);
		printf(col_bg(255,140,110) col_fg(0,0,0) "%s fflush" cls_col "\n",DPP?"white":"black");
		save_fprintf("[[%s fflush #%d]]",DPP?"white":"black",FLUSH_C);
		fflush(stdout);
		#if Crazychessplusplus_try_open_ifile==1
		if(Input_file!=stdin)while(fgetc(Input_file)!='\n');
		#endif
		Check_check();
		if(is_check(!DPP))
		{
			printf(col_bg(0,130,0) col_fg(0,0,0) "%s be Checkmate\n" cls_col,DPP?"black":"white");
			save_fprintf("\n[[%s be Checkmate #%d]]",DPP?"black":"white",isCmate);
			return isCmate;
		}
		if(is_check( DPP))
		{
			printf(col_bg(255,150,40) col_fg(0,0,0) "...is Checking...\n" cls_col);
			save_fprintf("\n[[...is Checking... #%d]]",isCheck);
		}
		else printf("\n");
		save_fprintf("\n"),fflush(stdout);
		return reFFend;
	}
	else{return reEND;}
	#undef YN
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
}
static inline unsigned char BoardDirection_DirectionPlacePiece(cuc BD,cuc DPP)
{
	unsigned char bool_piece=1,return_num;
	++Step;
	printf(col_bg(230,140,220) col_fg(000,000,000) "Step:%zu",Step);
	save_fprintf("Step:%zu",Step);
	if(Step<Crazychessplusplus_First_put_step)
	{
		printf("-cant put chesspiece\n" cls_col);
		save_fprintf("-cant put chesspiece\n");
	}
	else
	{
		printf("\n" cls_col);
		save_fprintf("\n");
	}
	Print_unline(1);
	for(signed char i=(BD?0:7);(BD?i<8:i>=0);(BD?++i:--i))
	{
		printf(col_bg(255,255,255) col_fg(000,000,000) " %d" cls_col,8-i);
		fputc_(' ');fputc_(8-i+'0');
		for(signed char j=(BD?0:7);(BD?j<8:j>=0);(BD?++j:--j))
		{
			if(!bool_piece)printf(col_bg(160,110,065));
			else           printf(col_bg(250,210,150));
			bool_piece=!bool_piece;
			if(Chessboard[i][j]<0)printf(col_fg(000,000,000));
			if(Chessboard[i][j]>0)printf(col_fg(255,255,255));
			#if Crazychessplusplus_draw_Move==1
			if(to_BD_DPP_draw!=CB_max)
			{
				const unsigned char toline=line(to_BD_DPP_draw),torow=row(to_BD_DPP_draw);
				const unsigned char frline=line(fr_BD_DPP_draw),frrow=row(fr_BD_DPP_draw);
				if     (i==frline&&j==frrow&&fr_BD_DPP_draw!=CB_max)
					printf(col_bg(155,255,60));
				else if(i==toline&&j==torow)
					printf(col_bg(0,120,5));
			}
			#endif
			print_Chesspiece_point(i,j);
			#if Crazychessplusplus_draw_Move==1
			printf(cls_col);
			#endif
		}
		bool_piece=!bool_piece;
		printf(col_bg(255,255,255) col_fg(000,000,000) " %d" cls_col,8-i);
		fputc_(' ');fputc_(8-i+'0');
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
		fputc_('\n');
		printf(cls_col "\n");
	}
	Print_unline(0);
	if(Cmate_check(DPP))
	{
		printf(col_bg(0,130,0) col_fg(0,0,0) "%s be Checkmate\n" cls_col,DPP?"white":"black");
		save_fprintf("\n[[%s be Checkmate #%d]]",DPP?"white":"black",isCmate);
		fflush(stdout);
		return isCmate;
	}
	if(MODE==isCheck)
	{
		printf(col_bg(255,150,40) col_fg(0,0,0) "...is Checking...\n" cls_col);
		save_fprintf("\n[[...is Checking... #%d]]",isCheck);
		fflush(stdout);
		MODE=Clear_M;
	}
	do
	{
		printf(col_bg(150,150,000) col_fg(255,255,255) "InputMove:" cls_col);
		fflush(stdout);flushfile();
		if(input(DPP,STR.output))save_fprintf("\nErrorMove:%s",(const char*)STR.output);
		else break;
	}
	while(1);
	return_num=check_return_num(DPP);
	save_fprintf("InputMove:%s\n",(const char*)STR.output);
	fprintf_output_Chessboard_Coding(GETF_SAVE()),fputc_('\n'),fputcodc_('\n');
	if(MODE==Clear_M||MODE==isCheck)SAVE_STEP();
	#define PAWN [line(Pawn)][row(Pawn)]
	if(Pawn!=CB_max)
		if(!STR.bool)STR.bool=1;
		else if((DPP&&Chessboard PAWN<=0)||(!DPP&&Chessboard PAWN>=0))STR.bool=0,Pawn=CB_max;
		else{}
	else{}
	#undef PAWN
	return return_num;
}
#if Crazychessplusplus_try_open_ifile==1
static inline unsigned char deal_inpur_file(void)
{
	Input_file=Const_Input_file;
	#define if_getline_Exit \
		if(!fgets(line,100,Input_file))exit_(read_file_with_EOF,"read file with EOF or file ERROR");
	#define fget fgetc(Input_file)
	static char line[101],ch=0;
	if_getline_Exit;if(*line=='I'){if_getline_Exit;if_getline_Exit;}
	if(ch=='#'){while(fget!='I');ungetc('I',Input_file);}
	fget;if(ch=='#')ungetc('I',Input_file);
	for(unsigned char i=0;i<12;++i)
		if_getline_Exit;
	RETURN_BEGIN:
	ch=fget;
	if(ch=='I')
		for(unsigned char i=0;i<9;++i)
			fget;
	else if(ch=='E')
	{
		if_getline_Exit;
		goto RETURN_BEGIN;
	}
	else if(ch=='#')
		;
	else if(ch=='[')
	{
		while(fget!='#');
		ch=fget-'0';
		if(ch==isCmate)return ch;
		if_getline_Exit;goto RETURN_BEGIN;
	}
	else exit_(read_anunknow_char,"read an unknow char");
	return 255;
	#undef fget
	#undef if_getline_Exit
}
#endif
#undef Print_unline
#undef Print_QR
#undef Print_NBP
#undef cuc
#undef bool
#endif
int main(int num,char**inputs)
{
	setvbuf(stdout,NULL,_IOFBF,65535);
	#if Crazychessplusplus_try_open_ifile==0
	(void)inputs;
	if(num==2)exit_(SYSTEM_error_input,"Input with file is undefine");
	#endif
	RETURN_BEGIN:;
	unsigned char i,mode,record,input,output_return;
	if     (num==1)repare(&i,&mode);
	#if Crazychessplusplus_try_open_ifile==1
	else if(num==2)file_repare(&i,&mode),open_otherfile(*(inputs+1));
	#endif
	else i=0,mode=0;
	for(;;i=!i)
	{
		#if Crazychessplusplus_try_open_ifile==1
		if(num==2){output_return=deal_inpur_file();if(output_return==isCmate)goto GG;}
		#endif
		record=BoardDirection_DirectionPlacePiece(mode==1?1:mode==2?0:i?0:1,i?0:1);
		#if Crazychessplusplus_try_open_ifile==1
		num=(Const_Input_file==stdin?1:2);
		#endif
		if     (record==reEND)continue;
		else if(record==reFFend||record==Undo_Sp)i=!i;
		else
		{
			GG:GG();printf("input 'A'again or 'E'exit:");fflush(stdout);
			do{input=getchar();}while(input!='A'&&input!='E'&&input!='a'&&input!='e');
			if(input=='E'||input=='e'){goto END_GG;}goto RETURN_BEGIN;
		}
	}
	END_GG:return 0;
}
