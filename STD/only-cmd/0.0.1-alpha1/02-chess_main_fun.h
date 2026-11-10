/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chess_main_fun_h
#define chess_main_fun_h
#include"01-main.h"
#include"04-chessK.h"
#include"05-chessQ.h"
#include"06-chessR.h"
#include"07-chessN.h"
#include"08-chessB.h"
#include"09-chessP.h"
#include"03-chess_main_buffer.h"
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
