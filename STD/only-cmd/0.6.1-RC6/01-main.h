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
#undef __USE_MINGW_ANSI_STDIO
#undef __DEBUG__
#define __DEBUG__ 0
#define CantChangeDEF_Crazychessplusplus_Version_Number_STR "0.6.0"
#define CantChangeDEF_Crazychessplusplus_Version_Number_DIG 000006000
#define Crazychessplusplus_Use_ANSI        1
#define Crazychessplusplus_draw_Move       1
#define Crazychessplusplus_only_stack      0
#define Crazychessplusplus_stack_lenth     200
#define Crazychessplusplus_try_open_file   1
#define Crazychessplusplus_try_open_ifile  1
#define Crazychessplusplus_only_one_King   1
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
	Give_UP=+1,GetHalf=+2,
	FLUSH_C=+3,Undo_Sp=+4,
	isCheck=+5,isCmate=+6,
	reCheck=+8,reCmate=+9,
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
	unsigned char bool;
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
	STR.output[0]='N',STR.output[1]='U',STR.output[2]=STR.output[3]='L',STR.output[4]='\0';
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
	}
	else if(mode==2)
	{
		for(unsigned char i=0,j=63;i<5;++i)
			Crazyhouse_piece_W[i]=input[++j];
		for(unsigned char i=0,j=68;i<5;++i)
			Crazyhouse_piece_B[i]=input[++j];
		Pawn=input[74];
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
	fprintf(Crazychessplusplus_file,"%.64s",(const char*)input);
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
#if Crazychessplusplus_only_one_King==1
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
#else
static inline unsigned char is_check(cuc DPP)
{
	#define C(x,y) (DPP?x:y)
	signed char i,j,find_k=0;
	for(i=0;i<=7;++i)
		for(j=0;j<=7;++j)
			if(Chessboard[i][j]==C(K,k))
			{
				find_k=1;
				if( DPP)if(Cheak_Chessboard[i][j]==Black_C||Cheak_Chessboard[i][j]==both_iC)return 1;
				if(!DPP)if(Cheak_Chessboard[i][j]==White_C||Cheak_Chessboard[i][j]==both_iC)return 1;
			}
	#undef C
	if(find_k)return 0;exit_(where_is_my_king,"where King");return placeholder_z;
}
#endif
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
static inline void fprintf_str(const char*input_char,const char*input_)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file||only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,input_);
	#endif
}
static inline void fprintf_lstr(const char*input_char,const size_t in)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file||only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,in);
	#endif
}
static inline void fprintf_d(const char*input_char,const signed char input_)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file||only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,input_);
	#endif
}
static inline char*get_time(char*output)
{
	time_t time_v;
	struct tm*S_time;
	time(&time_v);
	S_time=localtime(&time_v);
	strftime(output,Crazychessplusplus_file_name_lenth,Crazychessplusplus_file_name,S_time);
	return output;
}
static inline unsigned char is_Y_N(unsigned char*input)
{
	#if Crazychessplusplus_try_open_ifile==0
	#define Input_file stdin
	#endif
	unsigned char bool=fgetc(Input_file);
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
	if(bool=='\n');
	else ungetc(bool,Input_file);
	switch(*input)
	{
		case'Y':case'y':case'1':*input='Y';return 1;
		case'N':case'n':case'0':*input='N';return 1;
		default:                           return 0;
	}
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
}
#define D(x) #x
#define F(x) D(x)
#define CantChangeDEF_Crazychessplusplus_Version_Number_dig(x) #x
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
		F(CantChangeDEF_Crazychessplusplus_Version_Number_DIG)
	);
	#endif
}
#undef CantChangeDEF_Crazychessplusplus_Version_Number_dig
#undef F
#undef D
#if Crazychessplusplus_try_open_ifile==1
static inline void open_otherfile(const char*input)
{
	printf("%s\n",input);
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
			for(size_t i=0;i<Step_now;++i)fprintf_output_Chessboard_Coding(Step_Save[i]);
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
