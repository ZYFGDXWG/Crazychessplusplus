/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#include"02-chess_main_fun.h"
int main(void)
{
	RETURN_BEGIN:
	setvbuf(stdout,NULL,_IOFBF,65535);
	const unsigned char mode=repare();
	for(unsigned char i=1,record;;i=!i)
	{
		record=end(BoardDirection_DirectionPlacePiece(mode==1?'W':mode==2?'B':i?'W':'B',i?'W':'B'));
		if(record==1)goto END_GG;else if(record==2)goto RETURN_BEGIN;
	}
	END_GG:GG();return 0;
}
