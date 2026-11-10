/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessP_h
#define chessP_h
#include"01-main.h"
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
unsigned char CanMove_P(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(frPosition+(DPP?-1:+1)==toPosition&&Chessboard[toline][torow]==C)return 1;
	else if
	(
		frPosition+(DPP?-2:+2)==toPosition&&(DPP?frline==6:frline==1)
		&&Chessboard[toline+(DPP?+1:-1)][torow]==C&&Chessboard[toline][torow]==C
	)return 1;
	else if(frPosition+(DPP?+ 9:- 9)==toPosition||frPosition+(DPP?-11:+11)==toPosition)
	{
		if     (DPP?Chessboard[toline][torow]<C:Chessboard[toline][torow]>C)return 1;
		else if(toPosition+(DPP?+1:-1)==Pawn&&Chessboard[toline][torow]==C) return 1;
		else                                                                return 0;
	}
	else return 0;
}
unsigned char Move_P(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_P(DPP,frPosition,toPosition))return 1;
	if(frPosition+(DPP?-1:+1)==toPosition&&Chessboard[toline][torow]==C)
	{
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
		if(toline==(DPP?0:7)) PAWN;
	}
	else if
	(
		frPosition+(DPP?-2:+2)==toPosition&&(DPP?frline==6:frline==1)
		&&Chessboard[toline+(DPP?+1:-1)][torow]==C&&Chessboard[toline][torow]==C
	)
	{
		Pawn=toPosition;
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
	}
	else if(frPosition+(DPP?+ 9:- 9)==toPosition||frPosition+(DPP?-11:+11)==toPosition)
	{
		if(DPP?Chessboard[toline][torow]<C:Chessboard[toline][torow]>C)
		{
			which_chesspiece(toline,torow);
			Chessboard[frline][frrow]=C;
			Chessboard[toline][torow]=C(P,p);
			if(toline==(DPP?0:7)) PAWN;
		}
		else if(toPosition+(DPP?+1:-1)==Pawn&&Chessboard[toline][torow]==C)
		{
			which_chesspiece(toline+(DPP?+1:-1),torow);
			Chessboard[frline            ][frrow]=C;
			Chessboard[toline            ][torow]=C(P,p);
			Chessboard[toline+(DPP?+1:-1)][torow]=C;
			if(toline==(DPP?0:7)) PAWN;
		}
	}
	else return 1;
	Check_check();if(is_check( DPP)){Undo_Step(0);return 0;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;
}
#undef PAWN
#undef C
#endif
