/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessB_h
#define chessB_h
#include"01-main.h"
#define C(x,y) (DPP?x:y)
static void Check_check();
static void auto_Check_Cmate_check_B(unsigned char line,unsigned char row)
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
static unsigned char CanMove_B(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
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
static unsigned char Move_B(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_B(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(B,b);
	Check_check();if(is_check( DPP)){Undo_Step(0);goto ERROR;}
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
