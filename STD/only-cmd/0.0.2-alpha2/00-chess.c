/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#include"02-chess_main_fun.h"
int main(void)
{
	RETURN_BEGIN:
	setvbuf(stdout,NULL,_IOFBF,65535);
	unsigned char mode=repare(),i,record,input;
	for(i=(mode>9?mode/10-1:mode),mode=(mode>9?mode%10:mode);;i=!i)
	{
		record=BoardDirection_DirectionPlacePiece(mode==1?'W':mode==2?'B':i?'B':'W',i?'B':'W');
		if     (record==reEND)                                                     continue;
		else if(record==isCheck||record==isCmate||record==reFFend||record==Undo_Sp)i=!i;
		else
		{
			GG();printf("input 'A'again or 'E'end:");fflush(stdout);
			do{input=getchar();}while(input!='A'&&input!='E'&&input!='a'&&input!='e');
			if(input=='E'||input=='e')goto END_GG;goto RETURN_BEGIN;
		}
	}
	END_GG:return 0;
}
