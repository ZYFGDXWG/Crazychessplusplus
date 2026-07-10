/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessN_h
#define chessN_h
#include"01-main.h"
#define C(x,y) (DPP?x:y)
static void Check_check();
static void auto_Check_Cmate_check_N(unsigned char line,unsigned char row)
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
static unsigned char CanMove_N(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	const signed char cPosition[8]={-21,-19,-12,-8,+8,+12,+19,+21};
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
static unsigned char Move_N(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_N(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(N,n);
	Check_check();if(is_check( DPP)){Undo_Step(0);goto ERROR;};
	Check_check();if(is_check(!DPP)){MODE=isCheck;return 0;}
	return 0;ERROR:return 1;
}
#undef C
#endif
