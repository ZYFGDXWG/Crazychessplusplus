/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#include"02-chess_main_fun.h"
int main(void)
{
	BRGIN:
	setvbuf(stdout,NULL,_IOFBF,65535);
	const unsigned char mode=repare();
	unsigned char recode;
	for(unsigned char i=1;;i=!i)
	{
		recode=BoardDirection_DirectionPlacePiece(mode==1?'W':mode==2?'B':i?'W':'B',i?'W':'B');
		if(recode)
		{
			printf("input 'A'again or 'E'end:");fflush(stdout);
			do{recode=getchar();}while(recode!='A'&&recode!='E');
			if(recode=='E')goto END;
			GG();goto BRGIN;
		}
	}
	END:
	GG();
	return 0;
}
