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
static void fputc_(char input_char)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file&&!only_save_Coding)return;
	fputc(input_char,Crazychessplusplus_file);
	#endif
}
static void fprintf_str(const char*input_char,const char*input_)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file&&!only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,input_);
	#endif
}
static void fprintf_lstr(const char*input_char,size_t in)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file&&!only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,in);
	#endif
}
static void fprintf_d(const char*input_char,signed char input_)
{
	#if Crazychessplusplus_try_open_file==1
	if(!Crazychessplusplus_file&&!only_save_Coding)return;
	fprintf(Crazychessplusplus_file,input_char,input_);
	#endif
}
static unsigned char check_chesspiece_is_true(unsigned char chesspiece,unsigned char line,unsigned char row)
{
	unsigned char bool=0;
	if(chesspiece=='P'&&(line==0||line==7))goto ERROR;
	if(Step>=Crazychessplusplus_First_put_step)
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
static void Check_check()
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
static unsigned char Can_Move_to(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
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
static unsigned char Try_Move_to(unsigned char DPP,unsigned char toPosition)
{
	if( DPP)
		for(signed char i=0;i<=7;++i)
			for(signed char j=0;j<=7;++j)
				switch(Chessboard[i][j])
				{
					#define MOVE(x) \
						if(Move_##x(DPP,j*10+i,toPosition))continue;else{Undo_Step(0);return 1;}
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
						if(Move_##x(DPP,j*10+i,toPosition))continue;else{Undo_Step(0);return 1;}
					case q: MOVE(Q);case r: MOVE(R);
					case n: MOVE(N);case b: MOVE(B);
					case p: MOVE(P);default:break;
					#undef MOVE
				}
	return 0;
}
static unsigned char Cmate_check(unsigned char DPP)
{
	const signed char cjPosition[8]={-22,-20,-18,-02,+02,+18,+20,+22};
	const signed char    forline[8]={ -1, +0, +1, -1, +1, -1, +0, +1};
	const signed char    forrow [8]={ -1, -1, -1, +0, +0, +1, +1, +1};
	unsigned char count=0,Position,COUNT=0,CanMoveTo,checkline,checkrow;
	signed char line,row;
	Check_check();
	if(!is_check(DPP))return 0;
	MODE=isCheck;
	#define thisPosition Cheak_Chessboard[i][j]
	#define thisPositionBEcheck \
		thisPosition==(DPP?Black_C:White_C)||thisPosition==both_iC\
		||(DPP?Chessboard[i][j]>0:Chessboard[i][j]<0)
	#define C(x,y) (DPP?x:y)
	for(line=0;line<=7;++line)
		for(row=0;row<=7;++row)
			if(Chessboard[line][row]==C(K,k))
				goto CONTINUE;
	CONTINUE:
	Position=row*10+line;
	for(signed char i=(line>0?line-1:line);i<=line+1&&i<=7;++i)
		for(signed char j=(row>0?row-1:row);j<=row+1&&j<=7;++j,++COUNT)
			if(thisPositionBEcheck)++count;
	if(count!=COUNT)return 0;
	#undef C
	#undef thisPositionBEcheck
	#undef thisPosition
	for(signed char i=0;i<=7;++i)
		if(Position+cjPosition[i]>=0&&Position+cjPosition[i]<=77)
			if(CanMove_K(DPP,Position,Position+cjPosition[i]))
				return 0;
	for(signed char i=0,count=0;i<=7;++i)
		for(signed char j=0;j<=7;++j)
		{
			CanMoveTo=Can_Move_to(!DPP,j*10+i,Position);
			if(!CanMoveTo)continue;
			++count;
			if(count==2)
				return 1;
			checkline=i,checkrow=j;
			if(Try_Move_to(DPP,j*10+i))
				return 0;
			else if(CanMoveTo==3)
				return 1;
		}
	if(line>checkline&&row==checkrow)
		for(signed char i=line;i>checkline;--i)
			if(Try_Move_to(DPP,row*10+i))
				return 0;else;else
	if(line<checkline&&row==checkrow)
		for(signed char i=line;i<checkline;++i)
			if(Try_Move_to(DPP,row*10+i))
				return 0;else;else
	if(line==checkline&&row>checkrow)
		for(signed char j=row;j>checkrow;--j)
			if(Try_Move_to(DPP,j*10+line))
				return 0;else;else
	if(line==checkline&&row<checkrow)
		for(signed char j=row;j<checkrow;++j)
			if(Try_Move_to(DPP,j*10+line))
				return 0;else;else
	if(line>checkline&&row>checkrow)
		for(signed char i=line,j=row;i>checkline&&j>checkline;--i,--j)
			if(Try_Move_to(DPP,j*10+i))
				return 0;else;else
	if(line>checkline&&row<checkrow)
		for(signed char i=line,j=row;i>checkline&&j<checkline;--i,++j)
			if(Try_Move_to(DPP,j*10+i))
				return 0;else;else
	if(line<checkline&&row>checkrow)
		for(signed char i=line,j=row;i<checkline&&j>checkline;++i,--j)
			if(Try_Move_to(DPP,j*10+i))
				return 0;else;else
	if(line<checkline&&row<checkrow)
		for(signed char i=line,j=row;i<checkline&&j<checkline;++i,++j)
			if(Try_Move_to(DPP,j*10+i))
				return 0;else;else
	return 1;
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
		default:                                                  break;\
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
static unsigned char input(unsigned char DPP)
{
	signed char move=getchar_to_input_buffer(),chesspiece=getchar_();
	unsigned char frPosition=99,toPosition=99,wPosition,wbuffer[7],i,count;
	if(isChessLetter(chesspiece)||isOtherLetter(chesspiece)||move==1)
	{
		if(chesspiece=='G'){MODE=Give_UP;goto END;}
		if(chesspiece=='1'){MODE=GetHalf;goto END;}
		if(chesspiece=='F'){MODE=FLUSH_C;goto END;}
		if(chesspiece=='U'){MODE=Undo_Sp;goto END;}
		move=chesspiece;
		chesspiece=getchar_();
		if(chesspiece=='@')
		{
			toPosition =  (getchar_()-'a')*10;
			toPosition+=7-(getchar_()-'1');
			switch(move)
			{
				#define C(x,y) (DPP?x:y)
				case'Q':if(check_chesspiece_is_true(DPP?'Q':'q',toPosition%10,toPosition/10))
						{Chessboard[toPosition%10][toPosition/10]=C(Q,q);break;}goto ERROR;
				case'R':if(check_chesspiece_is_true(DPP?'R':'r',toPosition%10,toPosition/10))
						{Chessboard[toPosition%10][toPosition/10]=C(R,r);break;}goto ERROR;
				case'N':if(check_chesspiece_is_true(DPP?'N':'n',toPosition%10,toPosition/10))
						{Chessboard[toPosition%10][toPosition/10]=C(N,n);break;}goto ERROR;
				case'B':if(check_chesspiece_is_true(DPP?'B':'b',toPosition%10,toPosition/10))
						{Chessboard[toPosition%10][toPosition/10]=C(B,b);break;}goto ERROR;
				case'P':if(check_chesspiece_is_true(DPP?'P':'p',toPosition%10,toPosition/10))
						{Chessboard[toPosition%10][toPosition/10]=C(P,p);break;}goto ERROR;
				default:goto ERROR;
				#undef C
			}
			Check_check();
			if(is_check( DPP)){Undo_Step(0);goto ERROR;}
			if(is_check(!DPP)){MODE=isCheck;goto END;}
			goto CONTINUE;
		}
		ungetc_(chesspiece);
		ungetc_(move);
		if(chesspiece=='x'||isChessboardLetter(chesspiece,'A'))ungetc_('P');
		memcpy(wbuffer,getchars_(),sizeof(wbuffer));
		for(wPosition=6;;--wPosition)
			if(wbuffer[wPosition]!=0&&!isPAWNLetter(wbuffer[wPosition]))
			{
				toPosition =  (wbuffer[wPosition-1]-'a')*10;
				toPosition+=7-(wbuffer[wPosition-0]-'1');
				break;
			}
		#define Position Chessboard[7-wbuffer[wPosition]+'1'][wbuffer[wPosition-1]-'a']
		#define C(x,y) (DPP?(x):(y))
		if(wbuffer[wPosition-2]=='x')
			if(Position==C&&wbuffer[0]!='P'||C(Position>0,Position<0))
				goto ERROR;else
			if(wbuffer[0]=='P'&& DPP)
				if(Chessboard[toPosition%10+1][toPosition/10]!=p)
					goto ERROR;else;else
			if(wbuffer[0]=='P'&&!DPP)
				if(Chessboard[toPosition%10-1][toPosition/10]!=P)
					goto ERROR;else;else;
		else if(Position!=C)goto ERROR;
		#undef C
		#undef Position
		for(wPosition-=2;;--wPosition)
			if(isChessLetter(wbuffer[wPosition]))
			{
				for(i=0,count=0;i<=7;++i)
					for(signed char j=0;j<=7;++j)
						if(compare_char_with_enumChesspiece(DPP,wbuffer[0],Chessboard[i][j]))
							switch(Chessboard[i][j])
							{
								#define MOVE(x) \
									if(CanMove_##x(DPP,j*10+i,toPosition))\
										++count,frPosition=j*10+i;\
									if(count>1){Undo_Step(0);goto ERROR;}\
									break;
								Wmove;
								#undef MOVE
							}
				Tmove;
			}
			else if(wbuffer[wPosition]=='x')continue;
			else
			{
				if(wPosition>0&&isChessboardLetter(wbuffer[wPosition],'N')&&isChessboardLetter(wbuffer[wPosition-1],'L'))
				{
					frPosition=(wbuffer[wPosition-1]-'a')*10+7-wbuffer[wPosition]+'1';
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
									if(CanMove_##x(DPP,i*10+7-wbuffer[wPosition]+'1',toPosition))\
										++count,frPosition=i*10+7-wbuffer[wPosition]+'1';\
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
									if(CanMove_##x(DPP,(wbuffer[wPosition]-'a')*10+i,toPosition))\
										++count,frPosition=(wbuffer[wPosition]-'a')*10+i;\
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
		frPosition =  (getchar_()-'a')*10;
		frPosition+=7-(getchar_()-'1');
		toPosition =  (getchar_()-'a')*10;
		toPosition+=7-(getchar_()-'1');
		if(frPosition>77||toPosition>77||frPosition==toPosition)goto ERROR;
		if( DPP&&Chessboard[frPosition%10][frPosition/10]<=0)   goto ERROR;
		if(!DPP&&Chessboard[frPosition%10][frPosition/10]>=0)   goto ERROR;
		chesspiece=getchar_();
		#define MOVE frPosition/10+'a',frPosition%10+'1',toPosition/10+'a',toPosition%10+'1'
		if(chesspiece=='-'&&!is_check(DPP))
		{
			chesspiece=getchar_();
			if(chesspiece=='R'||chesspiece=='r')
			{
				#if Crazychessplusplus_try_open_file==1
				if(Crazychessplusplus_file&&!only_save_Coding)
					fprintf(Crazychessplusplus_file,"InputMove:%c%c-%c%c-R\n",MOVE);
				#endif
				if(KR_castling(DPP,frPosition,toPosition))goto ERROR;
			}
			else if(chesspiece=='Q'||chesspiece=='q')
			{
				#if Crazychessplusplus_try_open_file==1
				if(Crazychessplusplus_file&&!only_save_Coding)
					fprintf(Crazychessplusplus_file,"InputMove:%c%c-%c%c-Q\n",MOVE);
				#endif
				if(KQ_castling(DPP,frPosition,toPosition))goto ERROR;
			}
			goto CONTINUE;
		}
		else
			ungetc_(chesspiece);
		#if Crazychessplusplus_try_open_file==1
		if(Crazychessplusplus_file&&!only_save_Coding)
			fprintf(Crazychessplusplus_file,"InputMove:%c%c->%c%c\n",MOVE);
		#endif
		#undef MOVE
		switch(Chessboard[frPosition%10][frPosition/10])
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
	if(frPosition==99)fr_BD_DPP_draw=99;
	fr_BD_DPP_draw=frPosition;
	to_BD_DPP_draw=toPosition;
	#endif
	printf(cls_col "\n");
	return 0;
	ERROR:
	printf(cls_col col_bg(255,0,0) col_fg(255,255,255) "Error Move" cls_col);
	fprintf_str("%s\n","Error Move");
	printf(cls_col "\n");
	return 1;
	END:
	printf(cls_col);
	return 0;
}
#undef Wmove
#undef Tmove
static void print_Chesspiece_point(signed char i,signed char j)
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
		if(BD){printf("%s",x?" B":" W");fprintf_str("%s",x?" B":" W");}\
		else  {printf("%s",x?" W":" B");fprintf_str("%s",x?" W":" B");}\
		printf(col_bg(120,255,120) col_fg(000,000,000));\
		if(BD){printf(" a b c d e f g h");fprintf_str("%s\n"," a b c d e f g h ");}\
		else  {printf(" h g f e d c b a");fprintf_str("%s\n"," h g f e d c b a ");}\
		printf(cls_col "\n");\
	}while(0)
#define Print_QR(x,y) \
	do{\
		printf(Crazychessplusplus_Crazyhouse_draw);\
		printf("     " y "  ");fprintf_str("%s","     " y "  ");\
		printf("Q:%d ",x[0]);  fprintf_d("Q:%d ",x[0]);\
		printf("R:%d ",x[1]);  fprintf_d("R:%d ",x[1]);\
		printf(cls_col);\
	}while(0)
#define Print_NBP(x) \
	do{\
		printf(Crazychessplusplus_Crazyhouse_draw);\
		printf("    ");        fprintf_str("%s","    ");\
		printf("N:%d ",x[2]);  fprintf_d("N:%d ",x[2]); \
		printf("B:%d ",x[3]);  fprintf_d("B:%d ",x[3]); \
		printf("P:%d ",x[4]);  fprintf_d("P:%d ",x[4]); \
		printf(cls_col);\
	}while(0)
static unsigned char check_return_num(unsigned char DPP)
{
	#define YN "(Y;y;1/N;n;0):"
	unsigned char input_;
	if(MODE==Give_UP)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=255,to_BD_DPP_draw=255;
		#endif
		MODE=Clear_M;
		printf(col_bg(170,100,100) col_fg(0,0,0) "%s is GiveUp\n" cls_col,DPP?"white":"black");
		fprintf_str("InputMove:%s is GiveUp\n",DPP?"white":"black");
		fflush(stdout);
		return Give_UP;
	}
	else if(MODE==GetHalf)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=255,to_BD_DPP_draw=255;
		#endif
		MODE=Clear_M;
		printf(col_bg(0,130,130) col_fg(0,0,0) "%s is peace talks" cls_col YN,DPP?"white":"black");
		fprintf_str("InputMove:%s is peace talks" YN,DPP?"white":"black");
		fflush(stdout);
		do{input_=getchar();}while(!is_Y_N(&input_));
		if(input_=='Y'){fprintf_str("%s","Y");             return GetHalf;}
		else           {fprintf_str("%s","N");Step_DETE(0);return reFFend;}
	}
	else if(MODE==Undo_Sp)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=255,to_BD_DPP_draw=255;
		#endif
		MODE=Clear_M;
		printf(col_bg(255,150,40) col_fg(0,0,0) "%s want Undo Step" cls_col YN,DPP?"white":"black");
		fprintf_str("InputMove:%s is peace talks" YN,DPP?"white":"black");
		fflush(stdout);
		do{input_=getchar();}while(!is_Y_N(&input_));
		if(Step<=2)
		{
			printf(col_bg(255,0,0) col_fg(0,0,0) "Error Cant undo" cls_col "\n\n");
			fprintf_str("%s","Error Cant undo\n\n");
			Step_DETE(0);return Undo_Sp;
		}
		printf("\n");
		if(input_=='Y'){fprintf_str("%s","Y");Undo_Step(2);Step_DETE(2);return Undo_Sp;}
		else           {fprintf_str("%s","N");             Step_DETE(0);return Undo_Sp;}
	}
	else if(MODE==FLUSH_C)
	{
		#if Crazychessplusplus_draw_Move==1
		fr_BD_DPP_draw=255,to_BD_DPP_draw=255;
		#endif
		MODE=Clear_M;
		Step_DETE(0);
		printf(col_bg(255,140,110) col_fg(0,0,0) "%s fflush" cls_col "\n\n",DPP?"white":"black");
		fprintf_str("InputMove:%s fflush\n\n",DPP?"white":"black");
		fflush(stdout);
		Check_check();
		if(is_check(!DPP))
		{
			printf(col_bg(0,130,0) col_fg(0,0,0) "%s be Checkmate\n" cls_col,DPP?"black":"white");
			fprintf_str("%s be Checkmate\n",DPP?"black":"white");
			return reCmate;
		}
		if(is_check( DPP))
		{
			printf(col_bg(255,150,40) col_fg(0,0,0) "...is Checking...\n" cls_col);
			fprintf_str("%s","...is Checking...\n");
			fflush(stdout);
		}
		return reFFend;
	}
	else return reEND;
	#undef YN
}
static unsigned char BoardDirection_DirectionPlacePiece(unsigned char BD,unsigned char DPP)
{
	static unsigned char bool=0;
	unsigned char bool_piece=1;
	++Step;
	if     (BD=='W')BD=1;
	else if(BD=='B')BD=0;
	else            exit_(SYSTEM_error_input,"what DB");
	printf(col_bg(230,140,220) col_fg(000,000,000) "Step:%zu",Step);
	fprintf_lstr("Step:%zu",Step);
	if(Step<Crazychessplusplus_First_put_step)
	{
		printf("-cant put chesspiece\n" cls_col);
		fprintf_str("%s","-cant put chesspiece\n");
	}
	else
	{
		printf("\n" cls_col);
		fprintf_str("%s","\n");
	}
	Print_unline(1);
	for(signed char i=(BD?0:7);(BD?i<8:i>=0);(BD?++i:--i))
	{
		printf(col_bg(255,255,255) col_fg(000,000,000) " %d" cls_col,8-i);
		for(signed char j=(BD?0:7);(BD?j<8:j>=0);(BD?++j:--j))
		{
			if(!bool_piece)printf(col_bg(160,110,065));
			else           printf(col_bg(250,210,150));
			bool_piece=!bool_piece;
			if(Chessboard[i][j]<0)printf(col_fg(000,000,000));
			if(Chessboard[i][j]>0)printf(col_fg(255,255,255));
			#if Crazychessplusplus_draw_Move==1
			{
				const unsigned char toline=to_BD_DPP_draw%10,torow=to_BD_DPP_draw/10;
				const unsigned char frline=fr_BD_DPP_draw%10,frrow=fr_BD_DPP_draw/10;
				if(fr_BD_DPP_draw!=255&&to_BD_DPP_draw!=255)
					if     (i==frline&&j==frrow)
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
	if     (DPP=='W')DPP=1;
	else if(DPP=='B')DPP=0;
	else            exit_(SYSTEM_error_input,"what DPP");
	fprintf_output_Chessboard_Coding(output_Chessboard_Coding_fun());
	if(Cmate_check(DPP))
	{
		printf(col_bg(0,130,0) col_fg(0,0,0) "%s be Checkmate\n" cls_col,DPP?"white":"black");
		fprintf_str("%s be Checkmate\n",DPP?"white":"black");
		fflush(stdout);
		return reCmate;
	}
	if(MODE==isCheck)
	{
		printf(col_bg(255,150,40) col_fg(0,0,0) "...is Checking...\n" cls_col);
		fprintf_str("%s","...is Checking...\n");
		fflush(stdout);
		MODE=Clear_M;
	}
	do{
		printf(col_bg(150,150,000) col_fg(255,255,255) "InputMove:" cls_col);
		fflush(stdout);flushfile();
	}while(input(DPP));
	if(MODE==Clear_M)SAVE_STEP();
	if(Pawn!=99)
	{
		if(!bool)bool=1;
		else
			if((DPP&&Chessboard[Pawn%10][Pawn/10]<0)||(!DPP&&Chessboard[Pawn%10][Pawn/10]>0))
				bool=0,Pawn=99;
	}
	return check_return_num(DPP);
}
#undef Print_unline
#undef Print_QR
#undef Print_NBP
#undef bool
#endif
