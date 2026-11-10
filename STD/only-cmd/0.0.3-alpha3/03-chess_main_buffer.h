/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chess_main_buffer_h
#define chess_main_buffer_h
#include"01-main.h"
static char input_buffer[32]={0};
void clear_chessin()
{
	memset(input_buffer,0,sizeof(input_buffer));
}
static inline unsigned char isLetter(unsigned char input)
{
	if(input<'A'||(input<'a'&&input>'Z')||input>'z')
		return 0;
	return 1;
}
static inline unsigned char isChessboardLetter(unsigned char input,unsigned char mode)
{
	if(mode=='A')
		if((input>='1'&&input<='9')||(input>='a'&&input<='h'))
			return 1;
	if(mode=='N')
		if(input>='1'&&input<='9')return 1;
	if(mode=='L')
		if(input>='a'&&input<='h')return 1;
	return 0;
}
static inline unsigned char isChessLetter(unsigned char input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':case'P':return 1;
		default:                                        return 0;
	}
}
static inline unsigned char isPAWNLetter(unsigned char input)
{
	switch(input)
	{
		case'Q':case'R':case'N':case'B':
		case'q':case'r':case'n':case'b':
			return 1;
		default:
			return 0;
	}
}
static inline unsigned char isOtherLetter(unsigned char input)
{
	switch(input)
	{
		case'O':case'G':case'1':case'x':case'F':case'U':case'u':return 1;
		default:                                                return 0;
	}
}
void getchar_to_input_buffer()
{
	clear_chessin();
	unsigned char input,i=0;
	do{input=getchar();}while(!isChessLetter(input)&&!isChessboardLetter(input,'L')&&!isOtherLetter(input));
	if(isChessboardLetter(input,'L'))
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='-'&&input!=Crazyhouseplusplus_Input_end&&!isPAWNLetter(input));
		if(input==Crazyhouseplusplus_Input_end)return;
		if(input=='-')
		{
			input_buffer[i++]=input;
			do{input=getchar();}while(input!='R'&&input!='Q'&&input!='r'&&input!='q');
		}
		input_buffer[i++]=input;
	}
	else if(isChessLetter(input))
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='@'&&input!='x'&&!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'L'));
		input_buffer[i++]=input;
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
	}
	else if(input=='G')
	{
		#if 0
		static unsigned char GiveUP[6]={'i','v','e',' ','u','p'};
		input_buffer[i++]=input;
		for(signed char j=0;i<=5;++j)
		{
			do{input=getchar();}while
			(input!=GiveUP[j]&&input!=GiveUP[j]+'A'-'a');
			input_buffer[i++]=input;
		}
		#else
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='G'&&input!='g');
		input_buffer[i++]='G';
		#endif
	}
	else if(input=='1')
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='/');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='2');
	}
	else if(input=='F')
	{
		input_buffer[i++]='F';
	}
	else if(input=='U'||input=='u')
	{
		input_buffer[i++]='U';
		do{input=getchar();}while(input!='N'&&input!='n');
		input_buffer[i++]='N';
		do{input=getchar();}while(input!='D'&&input!='d');
		input_buffer[i++]='D';
		do{input=getchar();}while(input!='O'&&input!='o');
		input_buffer[i++]='O';
	}
	#if 0
	else if(input=='O')
	{
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='-');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='O');
		input_buffer[i++]=input;
		input=getchar();
		if(input=='\n')return;
		do{input=getchar();}while(input!='-');
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='O');
		input_buffer[i++]=input;
	}
	#endif
	while(getchar()!='\n');
}
char getchar_()
{
	char output;
	output=input_buffer[0];
	memmove(input_buffer,input_buffer+1,sizeof(input_buffer)-1);
	return output;
}
void ungetc_(char input)
{
	memmove(input_buffer+1,input_buffer,sizeof(input_buffer)-1);
	input_buffer[0]=input;
}
#endif
