# **!!看我看我!!**
# Crazychessplusplus

这是一个由**ISO C99**制作的命令行(交互式)国际象棋变体(仅限/STD/only-cmd/)  
编译参数:`-std=c99 -Ofast -pedantic-errors -Wall -Wextra -Werror -Wshadow`  
*10-Crazychessplusplus.c*是其它文件直接复制粘贴打包好的,删除了非标准库的调用  
*12-/13-Crazychessplusplus.7z/.zip*是*11-Crazychessplusplus.exe*的压缩包

###### hello~

### 变体的特殊规则  

**兵的任意升变::**  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;在达成标准国际象棋兵升变的前提下,除变为己方的棋子,也可以变为对方的.(均非王非兵).  

**任意王车易位::** 在王不被攻时且王移动路径不被除目标车的棋子阻挡:  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;1.若王在横向上距离目标车更近,则王向车的方向横移两格,车移到王移动方向的反向延长线并紧贴王再移回原行;  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;2.若王在竖向上距离目标车更近,则王向车的方向竖移两格,车移到王移动方向的反向延长线并紧贴王再移回原列;  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;3.若王和车恰好在同一条斜向上,则王向车的方向斜移两格,车移到王移动方向的反向延长线并紧贴王.

**王后换位::** 在王不被攻时:  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;王可以和横竖两格斜线一格(共12格)的范围内的后交换位置.

**Crazyhouse++::** 在Crazyhouse的基础上:  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;若放置格为中心3*3范围内没有其它棋子且在规定步数之后(默认第7步开始),可以在不消耗备用棋子的情况下放置一个棋子.

**撑杆的国王::**   
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;若在标准移动路径上有己方棋子,可以跳过它(目标格不能被将军).

### 变体的输入要求  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*移动输入*:坐标(UCI/SAN)  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*易位输入*:在坐标(UCI)后加(-R/-Q)  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*升变输入*:在坐标(UCI)后加(Q/R/N/B/q/r/n/b)  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*认输输入*:GG  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*议和输入*:1/2  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*撤销输入*:undo  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*刷新输入*:F  

### 特殊输入
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*完整设置时使用黑先初始界面*:在"input Coding>>>"中输入'N'或'n'.  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;*获取标准命令行程序仓库链接*:在"input Coding>>>"中输入'H'或'h'.  

(L表示\[a,h\]的占位符,N是\[1,8的占位符\],U是(Q/R/N/B/q/r/n/b)的占位符)  
UCI坐标是先起始坐标然后目标坐标(LNLN).  
兵升变在输入正常坐标之后写U.(LNLNU).  
易位则先王坐标，如果是:  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;1.王车易位加(拼接)目标车的坐标(UCI)和-R,  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;2.王后易位加(拼接)目标后的坐标(UCI)和-Q.  

### SAN特殊情况
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Crazychessplusplus-SAN不识别或区分末尾的'+'或'#'或'\0'.  

###### ciallo~