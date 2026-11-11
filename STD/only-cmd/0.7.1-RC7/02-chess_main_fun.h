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
