/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessP_h
#define chessP_h
#include"01-main.h"
#define C(x,y) (DPP?x:y)
#define PAWN \
	do{\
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
		default:return 1;\
	}}while(0)
static void Check_check();
static char getlast_();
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
static void auto_Check_Cmate_check_P(unsigned char line,unsigned char row)
{
	#define thisPosition(x,y) Cheak_Chessboard[line+x][row+y]
	#define Cf(t,x,y,z) t=(t==x||t==both_iC?y:z)
	if(Chessboard[line][row]>0)
	{
		if(row!=0&&line!=7) Cf(thisPosition(-1,-1),Black_C,both_iC,White_C);
		if(row!=7&&line!=7) Cf(thisPosition(-1,+1),Black_C,both_iC,White_C);
	}
	else if(Chessboard[line][row]<0)
	{
		if(row!=0&&line!=7) Cf(thisPosition(+1,-1),White_C,both_iC,Black_C);
		if(row!=7&&line!=7) Cf(thisPosition(+1,+1),White_C,both_iC,Black_C);
	}
	#undef Cf
	#undef thisPosition
}
static unsigned char CanMove_P(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(frPosition+C(-1,+1)==toPosition&&Chessboard[toline][torow]==C)return 1;
	else if
	(
		frPosition+C(-2,+2)==toPosition&&C(frline==6,frline==1)
		&&Chessboard[toline+C(+1,-1)][torow]==C&&Chessboard[toline][torow]==C
	)return 1;
	else if(frPosition+C(+9,-9)==toPosition||frPosition+C(-11,+11)==toPosition)
	{
		if     (C(Chessboard[toline][torow]<C,Chessboard[toline][torow]>C))return 1;
		else if(toPosition+C(+1,-1)==Pawn&&Chessboard[toline][torow]==C)   return 1;
		else                                                               return 0;
	}
	else return 0;
}
static unsigned char Move_P(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_P(DPP,frPosition,toPosition))return 1;
	if(frPosition+C(-1,+1)==toPosition&&Chessboard[toline][torow]==C)
	{
		if(toline==C(0,7)) PAWN;
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
	}
	else if
	(
		frPosition+C(-2,+2)==toPosition&&C(frline==6,frline==1)
		&&Chessboard[toline+C(+1,-1)][torow]==C&&Chessboard[toline][torow]==C
	)
	{
		Pawn=toPosition;
		Chessboard[frline][frrow]=C;
		Chessboard[toline][torow]=C(P,p);
	}
	else if(frPosition+C(+9,-9)==toPosition||frPosition+C(-11,+11)==toPosition)
	{
		if(C(Chessboard[toline][torow]<C,Chessboard[toline][torow]>C))
		{
			if(toline==C(0,7)) PAWN;
			which_chesspiece(toline,torow);
			Chessboard[frline][frrow]=C;
			Chessboard[toline][torow]=C(P,p);
		}
		else if(toPosition+C(+1,-1)==Pawn&&Chessboard[toline][torow]==C)
		{
			if(toline==C(0,7)) PAWN;
			which_chesspiece(toline+C(+1,-1),torow);
			Chessboard[frline         ][frrow]=C;
			Chessboard[toline         ][torow]=C(P,p);
			Chessboard[toline+C(+1,-1)][torow]=C;
		}
	}
	else return 1;
	Check_check();if(is_check(DPP)){Undo_Step(0);return 1;}
	return 0;
}
#undef PAWN
#undef C
#endif
