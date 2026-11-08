#include<stdio.h>
#include<stdlib.h>
#define Crazychessplusplus_Use_ANSI 1
#if Crazychessplusplus_Use_ANSI
	#define col_fg(r,g,b) "\033[38;2;"#r";"#g";"#b"m"
	#define col_bg(r,g,b) "\033[48;2;"#r";"#g";"#b"m"
	#define cls_col       "\033[0m\033[K"
#else
	#define col_fg(r,g,b) ""
	#define col_bg(r,g,b) ""
	#define cls_col       ""
#endif
#define if_getline_Exit if(!fgets(line,100,file))if(feof(file))goto CONTINUE;else{_Exit(1);}else{}
#define fget fgetc(file);
int main(int unused,char**p)
{
	setvbuf(stdout,NULL,_IOFBF,65535);
	(void)unused;
	FILE*file=fopen(*(p+1),"r");
	char ch,line[101],chars[6];chars[5]=0;
	if(!file)_Exit(1);
	printf(col_bg(000,175,000));
	if_getline_Exit;
	printf("%s\n",line);
	printf(cls_col);
	fget;
	ch=fget;
	if(ch=='S')
	{
		for_S_begin:
		ungetc(ch,file);
		if_getline_Exit;
		printf(col_bg(230,140,220) col_fg(000,000,000) "%s",line);
		#define PRINTFLINE \
			fget;\
			ch=fget;\
			if_getline_Exit;\
			line[16]=0;\
			printf(col_bg(050,150,255) col_fg(000,000,000) " %c",ch);\
			printf(col_bg(120,255,120) col_fg(000,000,000) "%s",line);\
			printf(cls_col "\n")
		#define PRINTF(x) \
			fget;ch=fget;printf(col_bg(255,255,255) col_fg(000,000,000) " %c" cls_col,ch);\
			for(signed char j=0;j<4;++j)\
			{\
				fget;ch=fget;\
				printf("%s%s %c",x?col_bg(160,110,065):col_bg(250,210,150),\
					ch>'a'?col_fg(000,000,000):col_fg(255,255,255),ch);\
				fget;ch=fget;\
				printf("%s%s %c",x?col_bg(250,210,150):col_bg(160,110,065),\
					ch>'a'?col_fg(000,000,000):col_fg(255,255,255),ch);\
			}\
			fget;ch=fget;printf(col_bg(255,255,255) col_fg(000,000,000) " %c" cls_col,ch);
		PRINTFLINE;
		PRINTF(1);fget;printf(cls_col "\n");
		PRINTF(0);if_getline_Exit;printf(cls_col "%s",line);
		PRINTF(1);if_getline_Exit;printf(cls_col "%s",line);
		PRINTF(0);fget;printf(cls_col "\n");
		PRINTF(1);fget;printf(cls_col "\n");
		PRINTF(0);if_getline_Exit;printf(cls_col "%s",line);
		PRINTF(1);if_getline_Exit;printf(cls_col "%s",line);
		PRINTF(0);fget;printf(cls_col "\n");
		PRINTFLINE;
		#undef PRINTF
		#undef PRINTFLINE
		printf(col_fg(255,255,255));
		while(1)
		{
			chars[0]=0;
			ch=fget;if(ch==EOF)goto CONTINUE;else{}
			if(ch=='S')goto for_S_begin;
			else if(ch=='I')
				if(!fgets(chars,6,file))
					if(feof(file))goto CONTINUE;
					else{_Exit(1);}
				else if(chars[4]=='M')printf(col_bg(150,150,000));
				else if(chars[4]==' ')printf(col_bg(200,100,100));
				else{}
			else if(ch=='E')printf(col_bg(255,000,000));
			else if(ch=='[')printf(col_bg(120,000,120));
			else if(ch=='#')printf(col_bg(100, 50, 75));
			else if(ch=='>')printf(col_bg( 75, 75, 75));
			printf("%c",ch);
			if(ch=='\n')continue;
			if_getline_Exit;
			if(*chars)printf("%s",chars);
			printf("%s",line);
			printf(cls_col);
		}
	}
	else
	{
		ungetc(ch,file);
		printf(col_bg(75,75,75) col_fg(255,255,255));
		while(1)
		{
			if_getline_Exit;
			if(*line=='I')
				if     (line[5]=='M')printf(col_bg(150,150,000));
				else if(line[5]==' ')printf(col_bg(200,100,100));
				else{}
			else{}
			printf("%s",line);
		}
	}
	CONTINUE:fflush(stdout);
	while(1){while(getchar()!='\n');printf("\033[1A"),fflush(stdout);}
	return 0;
}
