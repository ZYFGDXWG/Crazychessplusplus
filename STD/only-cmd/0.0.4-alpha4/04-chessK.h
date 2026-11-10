/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chessk_h
#define chessk_h
#include"01-main.h"
#define C(x,y) (DPP?x:y)
static void Check_check();
static unsigned char KR_castling(unsigned char DPP,unsigned char Kposition,unsigned char Rposition)
{
	const unsigned char Kline=Kposition%10,Krow=Kposition/10;
	const unsigned char Rline=Rposition%10,Rrow=Rposition/10;
	#define AC_check(x,y) \
		(Cheak_Chessboard[Kline+x][Krow+y]==C(Black_C,White_C)||Cheak_Chessboard[Kline+x][Krow+y]==both_iC)
	if(Chessboard[Kline][Krow]!=C(K,k)||Chessboard[Rline][Rrow]!=C(R,r))goto ERROR;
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
				printf("ok");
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
			if(Kline-2<0||AC_check(0,-1)||AC_check(0,-2))goto ERROR;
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
	Check_check();if(is_check(DPP)){Undo_Step(1);goto ERROR;}
	return 0;ERROR: Chessboard[Rline][Rrow]=C(R,r);return 1;
}
static unsigned char KQ_castling(unsigned char DPP,unsigned char Kposition,unsigned char Qposition)
{
	const unsigned char Kline=Kposition%10,Krow=Kposition/10;
	const unsigned char Qline=Qposition%10,Qrow=Qposition/10;
	const signed char cPosition[12]={-20,-11,-10,-9,-2,-1,+1,+2,+9,+10,+11,+20};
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
	Check_check();if(is_check(DPP)){Undo_Step(1);goto ERROR;}
	return 0;ERROR:return 1;
}
static void auto_Check_Cmate_check_K(unsigned char line,unsigned char row)
{
	#define thisPosition Cheak_Chessboard[line+forline[i]][row+forrow[i]]
	#define Cf(x,y,z) (thisPosition==x||thisPosition==both_iC?y:z)
	const signed char    forline[8]={-1,+0,+1,-1,+1,-1,+0,+1};
	const signed char    forrow [8]={-1,-1,-1,+0,+0,+1,+1,+1};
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
static unsigned char CanMove_K(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	const signed char cfPosition[8]={-11,-10,- 9,-01,+01,+ 9,+10,+11};
	const signed char cjPosition[8]={-22,-20,-18,-02,+02,+18,+20,+22};
	const signed char    forline[8]={ -1, +0, +1, -1, +1, -1, +0, +1};
	const signed char    forrow [8]={ -1, -1, -1, +0, +0, +1, +1, +1};
	Chessboard[frline][frrow]=C(k,K);
	#define AC_check(x,y) Cheak_Chessboard[x][y]==C(Black_C,White_C)||Cheak_Chessboard[x][y]==both_iC
	if(C(Chessboard[toline][torow]>0,Chessboard[toline][torow]<0))goto ERROR;
	if(AC_check(toline,torow))                                    goto ERROR;
	#undef AC_check
	#define Condition(x,y,z) (frPosition+c##x##Position[y]==toPosition&&z)goto CONTINUE
	#define I(x,y) (y+(((y+x>7)||(y+x<0))?y:x))
	#define Check(x,y) (DPP?Chessboard[I(x,frline)][I(y,frrow)]>0:Chessboard[I(x,frline)][I(y,frrow)]<0)
	for(signed char i=0;i<=7;++i)if Condition(f,i,1);
	for(signed char i=0;i<=7;++i)if Condition(j,i,Check(forline[i],forrow[i]));
	#undef Check
	#undef I
	#undef Condition
	ERROR:    Chessboard[frline][frrow]=C(K,k);return 0;
	CONTINUE: Chessboard[frline][frrow]=C(K,k);return 1;
}
static unsigned char Move_K(unsigned char DPP,unsigned char frPosition,unsigned char toPosition)
{
	const unsigned char toline=toPosition%10,torow=toPosition/10;
	const unsigned char frline=frPosition%10,frrow=frPosition/10;
	if(!CanMove_K(DPP,frPosition,toPosition))goto ERROR;
	which_chesspiece(toline,torow);
	Chessboard[frline][frrow]=C;
	Chessboard[toline][torow]=C(K,k);
	Check_check();if(is_check(DPP)){Undo_Step(0);goto ERROR;}
	return 0;ERROR:return 1;
}
#undef C
#endif
