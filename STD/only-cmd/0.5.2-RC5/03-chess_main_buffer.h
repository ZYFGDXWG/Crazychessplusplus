/*
**SPDX-FileCopyrightText: 2026 FRLT <FRLT_Codeberg@163.com>
**SPDX-License-Identifier: GPL-3.0-only
*/
#ifndef chess_main_buffer_h
#define chess_main_buffer_h
#include"01-main.h"
#define cuc const unsigned char
static char input_buffer[7]={0};
static inline void clear_chessin(void){memset(input_buffer,0,sizeof(input_buffer));}
static inline unsigned char isChessboardLetter(cuc input,cuc mode)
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
static inline unsigned char isChessLetter(cuc input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':case'P':return 1;
		default:                                        return 0;
	}
}
static inline unsigned char isPAWNLetter(cuc input)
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
static inline unsigned char isOtherLetter(cuc input)
{
	switch(input)
	{
		case'O':case'G':case'1':case'x':case'F':case'U':case'u':return 1;
		default:                                                return 0;
	}
}
static inline unsigned char compare_char_with_enumChesspiece(cuc DPP,cuc ichar,signed char enumC)
{
	if(DPP)
		switch(enumC)
		{
			case K:if(ichar=='K')return 1;break;
			case Q:if(ichar=='Q')return 1;break;
			case R:if(ichar=='R')return 1;break;
			case N:if(ichar=='N')return 1;break;
			case B:if(ichar=='B')return 1;break;
			case P:if(ichar=='P')return 1;break;
			case C:if(ichar==' ')return 1;break;
			default:                      break;
		}
	else
		switch(enumC)
		{
			case k:if(ichar=='K')return 1;break;
			case q:if(ichar=='Q')return 1;break;
			case r:if(ichar=='R')return 1;break;
			case n:if(ichar=='N')return 1;break;
			case b:if(ichar=='B')return 1;break;
			case p:if(ichar=='P')return 1;break;
			case C:if(ichar==' ')return 1;break;
			default:                      break;
		}
	return 0;
}
static unsigned char getchar_to_input_buffer(void)
{
	clear_chessin();
	unsigned char input,i=0;
	do{input=getchar();}while(!isChessLetter(input)&&!isChessboardLetter(input,'L')&&!isOtherLetter(input));
	if(isChessboardLetter(input,'L')||input=='x')
	{
		input_buffer[i++]=input;
		if(input!='x')
		{
			do{input=getchar();}while(input!='x'&&!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		if(input=='x')
		{
			do{input=getchar();}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=getchar();}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
			do{input=getchar();}while(input!=Crazychessplusplus_Input_end&&!isPAWNLetter(input));
			if(input==Crazychessplusplus_Input_end)return 1;
			input_buffer[i++]=input;
			return 1;
		}
		else if(isChessboardLetter(input,'N'))
		{
			do{input=getchar();}while(input!=Crazychessplusplus_Input_end&&!isChessboardLetter(input,'L')&&!isPAWNLetter(input));
			if(input==Crazychessplusplus_Input_end)return 1;
			input_buffer[i++]=input;
			if(isPAWNLetter(input))return 1;
		}
		do{input=getchar();}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=getchar();}while(input!='-'&&input!=Crazychessplusplus_Input_end&&!isPAWNLetter(input));
		if(input==Crazychessplusplus_Input_end)return 0;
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
		do{input=getchar();}while(input!='@'&&!isChessboardLetter(input,'A')&&input!='x');
		input_buffer[i++]=input;
		if(input=='@')
		{
			do{input=getchar();}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=getchar();}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		else
		{
			if(isChessboardLetter(input,'N'))
			{
				do{input=getchar();}while(!isChessboardLetter(input,'L')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=getchar();}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
				}
				do{input=getchar();}while(!isChessboardLetter(input,'N'));
				input_buffer[i++]=input;
			}
			else
			{
				do{input=getchar();}while(!isChessboardLetter(input,'A')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=getchar();}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
					do{input=getchar();}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else if(isChessboardLetter(input,'L'))
				{
					do{input=getchar();}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else
				{
					do{input=getchar();}while(input!=Crazychessplusplus_Input_end&&!isChessboardLetter(input,'L')&&input!='x');
					if(input==Crazychessplusplus_Input_end)return 0;
					input_buffer[i++]=input;
					if(input=='x')
					{
						do{input=getchar();}while(!isChessboardLetter(input,'L'));
						input_buffer[i++]=input;
					}
					do{input=getchar();}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
			}
		}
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
		input_buffer[i++]=input;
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
	#if 0
	else if(input==(unsigned char)EOF)clearerr(stdin);
	#endif
	while(getchar()!='\n');
	return 0;
}
static inline char*getchars_(void)
{
	return input_buffer;
}
static inline char getchar_(void)
{
	char output;
	output=input_buffer[0];
	memmove(input_buffer,input_buffer+1,sizeof(input_buffer)-1);
	return output;
}
static inline char getlast_(void)
{
	for(signed char i=6;i>=0;--i)
		if(input_buffer[i]!='\0')
			return input_buffer[i];
	return placeholder_z;
}
static inline void ungetc_(cuc input)
{
	memmove(input_buffer+1,input_buffer,sizeof(input_buffer)-1);
	input_buffer[0]=input;
}
#undef cuc
#endif
