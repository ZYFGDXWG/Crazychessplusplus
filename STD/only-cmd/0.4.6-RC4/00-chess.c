/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#include"02-chess_main_fun.h"
signed int main(void)
{
	setvbuf(stdout,NULL,_IOFBF,65535);
	RETURN_BEGIN:;
	unsigned char i,mode,record,input;repare(&i,&mode);
	for(;;i=!i)
	{
		record=BoardDirection_DirectionPlacePiece(mode==1?1:mode==2?0:i?0:1,i?0:1);
		if     (record==reEND)continue;
		else if(record==isCheck||record==isCmate||record==reFFend||record==Undo_Sp)i=!i;
		else
		{
			GG();printf("input 'A'again or 'E'exit:");fflush(stdout);
			do{input=getchar();}while(input!='A'&&input!='E'&&input!='a'&&input!='e');
			if(input=='E'||input=='e'){goto END_GG;}goto RETURN_BEGIN;
		}
	}
	END_GG:return 0;
}
