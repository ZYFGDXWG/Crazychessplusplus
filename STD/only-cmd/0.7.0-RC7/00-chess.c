/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#include"02-chess_main_fun.h"
int main(int num,char**inputs)
{
	setvbuf(stdout,NULL,_IOFBF,65535);
	#if Crazychessplusplus_try_open_ifile==0
	(void)inputs;
	if(num==2)exit_(SYSTEM_error_input,"Input with file is undefine");
	#endif
	RETURN_BEGIN:;
	unsigned char i,mode,record,input,output_return;
	if     (num==1)repare(&i,&mode);
	#if Crazychessplusplus_try_open_ifile==1
	else if(num==2)file_repare(&i,&mode),open_otherfile(*(inputs+1));
	#endif
	else i=0,mode=0;
	for(;;i=!i)
	{
		#if Crazychessplusplus_try_open_ifile==1
		if(num==2){output_return=deal_inpur_file();if(output_return==isCmate)goto GG;}
		#endif
		record=BoardDirection_DirectionPlacePiece(mode==1?1:mode==2?0:i?0:1,i?0:1);
		#if Crazychessplusplus_try_open_ifile==1
		num=(Const_Input_file==stdin?1:2);
		#endif
		if     (record==reEND)continue;
		else if(record==reFFend||record==Undo_Sp)i=!i;
		else
		{
			GG:GG();printf("input 'A'again or 'E'exit:");fflush(stdout);
			do{input=getchar();}while(input!='A'&&input!='E'&&input!='a'&&input!='e');
			if(input=='E'||input=='e'){goto END_GG;}goto RETURN_BEGIN;
		}
	}
	END_GG:return 0;
}
