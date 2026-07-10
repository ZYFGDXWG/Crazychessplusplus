/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessR_h
#define chessR_h
#include"01-main.h"
#define C(x,y) (DPP?x:y)
static void Check_check();
static void auto_Check_Cmate_check_R(unsigned char line,unsigned char row)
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
static unsigned char CanMove_R(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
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
static unsigned char Move_R(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_R(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(R,r);
	Check_check();if(is_check( DPP)){Undo_Step(0);goto ERROR;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
