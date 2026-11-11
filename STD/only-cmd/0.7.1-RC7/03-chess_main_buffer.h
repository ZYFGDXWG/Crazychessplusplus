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
		if((input>='1'&&input<='8')||(input>='a'&&input<='h'))
			return 1;
	if(mode=='N')
		if(input>='1'&&input<='8')return 1;
	if(mode=='L')
		if(input>='a'&&input<='h')return 1;
	return 0;
}
static inline unsigned char isChessLetter(cuc input)
{
	switch(input)
	{
		case'K':case'Q':case'R':case'N':case'B':return 1;
		default:                                return 0;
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
		case'O':case'G':case'1':case'x':case'F':case'U':case'u':case'[':return 1;
		default:                                                        return 0;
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
	#if Crazychessplusplus_try_open_ifile==0
	#define Input_file stdin
	#endif
	RETURN_BEGIN:clear_chessin();
	unsigned char input,i=0;
	#define CONDITION !isChessLetter(input)&&!isChessboardLetter(input,'L')&&!isOtherLetter(input)&&input!='@'
	do{input=fgetc(Input_file);}while(CONDITION);
	#undef CONDITION
	if(isChessboardLetter(input,'L')||input=='x')
	{
		input_buffer[i++]=input;
		if(input!='x')
		{
			do{input=fgetc(Input_file);}while(input!='x'&&!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		if(input=='x')
		{
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(input!='\n'&&!isPAWNLetter(input));
			if(input=='\n'){ungetc('\n',Input_file);goto RETURN1;}
			input_buffer[i++]=input;
			goto RETURN1;
		}
		else if(isChessboardLetter(input,'N'))
		{
			do{input=fgetc(Input_file);}while(input!='\n'&&!isChessboardLetter(input,'L')&&!isPAWNLetter(input));
			if(input=='\n'){ungetc('\n',Input_file);goto RETURN1;}
			input_buffer[i++]=input;
			if(isPAWNLetter(input))goto RETURN1;
		}
		do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='-'&&input!='\n'&&!isPAWNLetter(input));
		if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
		if(input=='-')
		{
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(input!='R'&&input!='Q'&&input!='r'&&input!='q');
		}
		input_buffer[i++]=input;
	}
	else if(isChessLetter(input))
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='@'&&!isChessboardLetter(input,'A')&&input!='x');
		input_buffer[i++]=input;
		if(input=='@')
		{
			deal:
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
			input_buffer[i++]=input;
			do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
			input_buffer[i++]=input;
		}
		else
		{
			if(isChessboardLetter(input,'N'))
			{
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
				}
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
				input_buffer[i++]=input;
			}
			else
			{
				do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'A')&&input!='x');
				input_buffer[i++]=input;
				if(input=='x')
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
					input_buffer[i++]=input;
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else if(isChessboardLetter(input,'L'))
				{
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
				else
				{
					do{input=fgetc(Input_file);}while(input!='\n'&&!isChessboardLetter(input,'L')&&input!='x');
					if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
					input_buffer[i++]=input;
					if(input=='x')
					{
						do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'L'));
						input_buffer[i++]=input;
					}
					do{input=fgetc(Input_file);}while(!isChessboardLetter(input,'N'));
					input_buffer[i++]=input;
				}
			}
		}
	}
	else if(input=='@')
	{
		input_buffer[i++]='P';
		input_buffer[i++]='@';
		goto deal;
	}
	else if(input=='G')
	{
		#if 0
		static unsigned char GiveUP[6]={'i','v','e',' ','u','p'};
		input_buffer[i++]=input;
		for(signed char j=0;i<=5;++j)
		{
			do{input=fgetc(Input_file);}while
			(input!=GiveUP[j]&&input!=GiveUP[j]+'A'-'a');
			input_buffer[i++]=input;
		}
		#else
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='G');
		input_buffer[i++]=input;
		#endif
	}
	else if(input=='1')
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='/');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='2');
		input_buffer[i++]=input;
	}
	else if(input=='F')
	{
		input_buffer[i++]='F';
	}
	else if(input=='U'||input=='u')
	{
		input_buffer[i++]='U';
		do{input=fgetc(Input_file);}while(input!='N'&&input!='n');
		input_buffer[i++]='N';
		do{input=fgetc(Input_file);}while(input!='D'&&input!='d');
		input_buffer[i++]='D';
		do{input=fgetc(Input_file);}while(input!='O'&&input!='o');
		input_buffer[i++]='O';
	}
	else if(input=='[')
	{
		if(STR.buffer_command==1)
		{
			while(fgetc(Input_file)!='\n');
			goto RETURN_BEGIN;
		}
		static unsigned char str_EOF[19]="nd of File-input]]";
		static unsigned char str_SOF[24]="op of once File-input]]";
		fputc_('\n'),fputc_('#'),fputc_(input);
		do{input=fgetc(Input_file);}while(input!='[');            fputc_(input);
		do{input=fgetc(Input_file);}while(input!='E'&&input!='S');fputc_(input);
		#define str_OF(x,y) \
			do{input=fgetc(Input_file);}while(input!='O'&&input!=x);fputc_(input);\
			if(input==x)\
				for(signed char j=0;j<(signed char)sizeof(str_##y##OF);++j)\
				{\
					do{input=fgetc(Input_file);}while(input!=str_##y##OF[j]);\
					fputc_(input);\
				}\
			else\
			{\
				do{input=fgetc(Input_file);}while(input!='F');fputc_(input);\
				do{input=fgetc(Input_file);}while(input!=']');fputc_(input);\
				do{input=fgetc(Input_file);}while(input!=']');fputc_(input);\
			}
		#if Crazychessplusplus_try_open_ifile==1
		if(input=='E'){str_OF('n',E);fgetc(Input_file);Input_file=stdin,Const_Input_file=stdin;}
		else          {str_OF('t',S);fgetc(Input_file);Input_file=stdin;}
		#else
		if(input=='E'){str_OF('n',E);fgetc(Input_file);}
		else          {str_OF('t',S);fgetc(Input_file);}
		#endif
		#undef str_OF
		STR.buffer_command=1;
		goto RETURN_BEGIN;
	}
	#if 0
	else if(input=='O')
	{
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='-');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='O');
		input_buffer[i++]=input;
		input=fgetc(Input_file);
		if(input=='\n'){ungetc('\n',Input_file);goto RETURN0;}
		do{input=fgetc(Input_file);}while(input!='-');
		input_buffer[i++]=input;
		do{input=fgetc(Input_file);}while(input!='O');
		input_buffer[i++]=input;
	}
	#endif
	#if 0
	else if(input==(unsigned char)EOF)clearerr(Input_file);
	#endif
	RETURN0:
	STR.buffer_command=0;
	if(Input_file!=stdin)printf("%s\n",input_buffer),fflush(stdout);
	while(fgetc(Input_file)!='\n');
	return 0;
	RETURN1:
	STR.buffer_command=0;
	if(Input_file!=stdin)printf("%s\n",input_buffer),fflush(stdout);
	while(fgetc(Input_file)!='\n');
	return 1;
	#if Crazychessplusplus_try_open_ifile==0
	#undef Input_file
	#endif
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
