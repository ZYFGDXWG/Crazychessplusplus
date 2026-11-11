# Crazychessplusplus(Ccpp)  
  
这是一个由**ISO C99**制作的命令行(交互式)国际象棋变体(仅限`[/STD/only-cmd/]`).  
  
编译参数(*gcc*;在不修改源代码时可以在至少最新版通过编译):  
>`-std=c99 -O3 -pedantic-errors -Wall -Wextra -Werror -Wshadow -Wcast-align -Wpointer-arith -Wstrict-prototypes -Wold-style-definition -Wnested-externs -Wmissing-prototypes -Wmissing-declarations -Wbad-function-cast -Wfloat-equal -Wundef -Wswitch-enum -Wswitch-default -Woverlength-strings -Wunused-result -Wformat-security -Woverlength-strings -s -static`  

`10-Crazychessplusplus.c`是其它文件直接复制粘贴打包好的,删除了非标准库的调用.  
`12-/13-Crazychessplusplus.7z/.zip`是`11-Crazychessplusplus.exe`的压缩包.  
头文件顺序为`01-03-04-05-06-07-08-09-02-00`(可能需要手动删除部分头文件调用).  
(`STD-Crazychessplusplus`和`unSTD-Crazychessplusplus`均属于`Crazychessplusplus`).  

### 需要的硬件
>有一个操作系统.  
>*CHAR_BIT*<10.  
  
**若不满足**则可能导致:  
>程序可能无法输出或结束.  
>持有某一个棋子超过*3*位十进制时存储编码错误.  

###### #hello~

### 变体的特殊规则  

>**兵的任意升变::**  
>>在达成标准国际象棋兵升变的前提下,除变为己方的棋子,也可以变为对方的.(均非王非兵).  

>**任意王车易位::** 在王不被攻时且王移动路径不被除目标车的棋子阻挡:  
>>若王在横向上距离目标车更近,则王向车的方向横移两格,车移到王移动方向的反向延长线并紧贴王再移回原行;  
>>若王在竖向上距离目标车更近,则王向车的方向竖移两格,车移到王移动方向的反向延长线并紧贴王再移回原列;  
>>若王和车恰好在同一条斜向上,则王向车的方向斜移两格,车移到王移动方向的反向延长线并紧贴王.  

>**王后换位::** 在王不被攻时:  
>>王可以和横竖两格斜线一格(共*12*格)的范围内的后交换位置.  

>**Crazyhouse++::** 在*Crazyhouse*的基础上:  
>>若放置格为中心*3\*3*范围内没有其它棋子且在规定步数之后(默认第*7*步开始),可以在不消耗备用棋子的情况下放置一个非后棋子(棋盘界外算有子).  
>>若放置格为中心横竖两格斜线一格(共*12*格)的范围内没有其它棋子且在规定步数之后(默认第*7*步开始)且放置格为空,可以在不消耗备用棋子的情况下放置一个后(棋盘界外算有子).  
>>**特殊的**:  
>>>兵的放置可以省略`P`.  
>>>吃掉兵升变的棋子将持有升变后的棋子,而非兵.  
>>>若某个棋子持有数超过无符号字符类型最大值则此棋子持有数清零,重记.  

>**撑杆的国王::**   
>>若在标准移动路径上有己方棋子,可以跳过它(目标格不能被将军).  

### 变体的输入要求
>*移动输入*:坐标(*UCI*/*SAN*)  
>*易位输入*:在坐标(*UCI*)后加(`-R`/`-Q`)  
>*升变输入*:在坐标(*UCI*)后加(`Q`/`R`/`N`/`B`/`q`/`r`/`n`/`b`)  
>*认输输入*:`GG`  
>*议和输入*:`1/2`  
>*撤销输入*:`undo`  
>*刷新输入*:`F`  
>*异常退出*:`Enter Enter`  
>*命令-终止从文件读取*:`\[\[EOF\]\]`或`\[\[End of File-input\]\]`  
>*命令-存储读取时跳步*:`\[\[SOF\]\]`或`\[\[Stop of once File-input\]\]`  
>**禁止输入**:`EOF`等特殊字符及非**ASCII**字符.  
>**特殊的**:*撤销*和*刷新*不恢复走法着色.  
>*完整设置时使用黑先初始界面*:在 *input Coding>>>* 中输入`N`或`n`.  
>*获取标准命令行程序仓库链接*:在 *input Coding>>>* 中输入`H`或`h`.  

### 命令
>`[[EOF]]`或`[[End of File-input]]`:从文件开始时:读到此命令时将输入换回*stdin*.  
>`[[SOF]]`或`[[Stop of once File-input]]`:从文件开始时:读到此命令时将此次输入换回*stdin*.  

### 输入格式
>*UCI*坐标是先起始坐标然后目标坐标(*LNLN*).兵升变在输入正常坐标之后写*U*(*LNLNU*).  
>>(*L*是\[`a`,`h`\]的占位符,*N*是\[`1`,`8`\]的占位符,*U*是(`Q`/`R`/`N`/`B`/`q`/`r`/`n`/`b`)的占位符)  
>王车易位`王坐标`拼接`车坐标`拼接`-R`.  
>王后易位`王坐标`拼接`后坐标`拼接`-R`.  
>`Crazychessplusplus-SAN-input`**不识别或区分**末尾的`+`或`#`或`\0`.  

### 文件特殊情况
>文件内`InputMove`表示将要走的方式.  
>保存文件(`.Crazychessplusplus_file`)和文本文件(`.txt`)完全一致,为避免意外的修改,使用较少见的后缀.  
>保存文件(`.Crazychessplusplus_file`)可以使用记事本或专用着色器打开.  

### 专用着色器`[/STD/only-cmd/.shader/]`  
>着色器程序需要可使用的终端的ANSI支持.  
>着色器程序没有进程内正常退出,必须使用操作系统强制关闭.  

### 中断重新开始
>1. 存储由此仓库下载且未改动的(至少`0.6.0`)`11-Crazychessplusplus.exe`启用 *fast begin?* 时输出的`.Crazychessplusplus_file`.  
>2. 将此未改动的`.Crazychessplusplus_file`使用对应版本的`11-Crazychessplusplus.exe`打开.  
>3. 程序自动将可以写入的走法存储,若读取到*命令*则处理*命令*.  
>
>**若文件被改动或不使用 _fast begin?_ 模式存储文件**:*中断重新开始*不一定正确.  

### 宏版本号
>字符串版本号从**0.4.3**格式确定为`"%01d.%01d.%01d"`(按*C*格式化解析).  
>八进制版本号从**0.5.3**格式确定为`0%02d%03d%03d`(按*C*格式化解析);在**0.7.0**废弃.  
>十六进制版本号从**0.7.0**格式确定为`%03d%03d%03d`(按*C*格式化解析).  

### 编码
>*96*位可读编码.  
>\[*00*,*63*\]存储完整棋盘.  
>\[*64*,*66*\]存储白方持有后.  
>\[*67*,*69*\]存储白方持有车.  
>\[*70*,*72*\]存储白方持有马.  
>\[*73*,*75*\]存储白方持有象.  
>\[*76*,*78*\]存储白方持有兵.  
>\[*79*,*81*\]存储黑方持有后.  
>\[*82*,*84*\]存储黑方持有车.  
>\[*85*,*87*\]存储黑方持有马.  
>\[*88*,*90*\]存储黑方持有象.  
>\[*91*,*93*\]存储黑方持有兵.  
>\[*94*,*95*\]存储过路兵格.  

### 可设置项

>#### 编译时设置期
>>编译时设置使用配置宏设置,编译时设置期属于*C*编译器的预处理期或编译期.  

>##### 配置宏
>>**常规配置宏**:
>>>|名称                              |默认值                                                                 |功能                           |可设置值|
>>>|:---------------------------------|:---------------------------------------------------------------------|:------------------------------|:--------|
>>>|\_\_DEBUG\_\_                     |0                                                                     |编译时设置期设置运行时设置期内容  |\[0,1\]  |
>>>|Crazychessplusplus_Use_ANSI       |1                                                                     |是否可用着色器                  |\[0,1\]  |
>>>|Crazychessplusplus_draw_Move      |1                                                                     |是否画出移动                    |\[0,1\]  |
>>>|Crazychessplusplus_Input_end      |'\n'                                                                  |输入终止符                      |\[0,255\]|
>>>|Crazychessplusplus_only_stack     |0                                                                     |是否在栈上保存走法而不是堆       |\[0,1\]   |
>>>|Crazychessplusplus_stack_lenth    |200                                                                   |在栈上保存走法时最多保存的步数    |\[0,INF\)|
>>>|Crazychessplusplus_try_open_file  |1                                                                     |是否尝试打开文件                |\[0,1\]   |
>>>|Crazychessplusplus_try_open_ifile |1                                                                     |是否启用从文件输入               |\[0,1\]  |
>>>|Crazychessplusplus_only_one_King  |1                                                                     |是否只有一个王                  |\[0,1\]  |
>>>|Crazychessplusplus_First_put_step |7                                                                     |允许`Crazyhouseplusplus`的第一步|\[0,INF\)|
>>>|Crazychessplusplus_Use_Uchesspiece|0                                                                     |是否使用特殊字符渲染棋子         |\[0,1\]  |
>>>|Crazychessplusplus_Crazyhouse_draw|col_bg(0,0,0) col_fg(255,255,255)                                     |持有棋子部分前景色和背景色       |COLOR    |
>>>|Crazychessplusplus_file_name_lenth|69                                                                    |文件名长度                      |\[0,INF\)|
>>>|Crazychessplusplus_file_name      |"Crazychessplusplus_save\[%Y-%m-%d+%H-%M-%S\].Crazychessplusplus_file"|文件名格式                      |char*    |

>>>**废弃**:  
>>>>*Crazychessplusplus_Input_end*:`0.6.0`废弃(规定为`'\n'`).  
>>>>*Crazychessplusplus_only_one_King*:`0.7.0`废弃(规定为`1`).  
  
>>>**特殊的**:  
>>>>不建议使用或修改 *\_\_DEBUG\_\_* .
>>>>*Crazychessplusplus_only_one_King*为`0`时允许王被吃但至少一个.  
>>>>*Crazychessplusplus_only_stack*为`0`将*Crazychessplusplus_try_open_file*设置为`0`.  
>>>>修改*Crazychessplusplus_only_one_King*项为`unSTD-Crazychessplusplus`.  
>>>>修改*Crazychessplusplus_First_put_step*项为`unSTD-Crazychessplusplus`.  
  
<br>  
  
>>**UNICODE配置宏**(在*Crazychessplusplus_Use_Uchesspiece==1*时启用,使用时不保证格式正确):  
>>>|名称         |默认值|功能                |可设置值  |
>>>|:------------|:----|:-------------------|:--------|
>>>|K_Uchesspiece|"wK" |设置白王的非ASCII渲染|ANY-THING|
>>>|Q_Uchesspiece|"wQ" |设置白后的非ASCII渲染|ANY-THING|
>>>|R_Uchesspiece|"wR" |设置白车的非ASCII渲染|ANY-THING|
>>>|N_Uchesspiece|"wN" |设置白马的非ASCII渲染|ANY-THING|
>>>|B_Uchesspiece|"wB" |设置白象的非ASCII渲染|ANY-THING|
>>>|P_Uchesspiece|"wP" |设置白兵的非ASCII渲染|ANY-THING|
>>>|k_Uchesspiece|"bk" |设置黑王的非ASCII渲染|ANY-THING|
>>>|q_Uchesspiece|"bq" |设置黑后的非ASCII渲染|ANY-THING|
>>>|r_Uchesspiece|"br" |设置黑车的非ASCII渲染|ANY-THING|
>>>|n_Uchesspiece|"bn" |设置黑马的非ASCII渲染|ANY-THING|
>>>|b_Uchesspiece|"bb" |设置黑象的非ASCII渲染|ANY-THING|
>>>|p_Uchesspiece|"bp" |设置黑兵的非ASCII渲染|ANY-THING|
>>>|C_Uchesspiece|"  " |设置空白的非ASCII渲染|ANY-THING|
>>>|c_Uchesspiece|""   |设置填充的非ASCII渲染|ANY-THING|
  
<br>  
  
>>**默认棋盘配置常量**(修改此项为`unSTD-Crazychessplusplus`):  
>>>名称:`const_Chessboard\[8\]\[8\]`  
>>>默认值:`{{r,n,b,q,k,b,n,r},{p,p,p,p,p,p,p,p},{C,C,C,C,C,C,C,C},{C,C,C,C,C,C,C,C},{C,C,C,C,C,C,C,C},{C,C,C,C,C,C,C,C},{P,P,P,P,P,P,P,P},{R,N,B,Q,K,B,N,R}}`  
>>>可修改值(使用时不保证代码仍正确):`ANY-THING`  

>>#### 运行时设置期
>>>运行时设置使用*stdin*设置,运行时设置期属于可执行文件开始运行到第一张棋盘打印并单局游戏结束重问是否保存编码开始到单局结束时.  
>>>运行时设置期不进行输入缓冲区清空.  
>>>默认填充(启用 *fast begin?* 时;除 *fast begin?* 询问项默认填充):`1011`.  
>>>询问项根据需要询问,不一定在运行时设置期出现全部询问项.  

>##### 询问项
>>**询问项**:
>>>|名称                                       |功能               |可设置值        |
>>>|:------------------------------------------|:-----------------|:--------------|
>>>|fast begin?(Y;y;1/N;n;0):                  |快速启动           |\{Y,y,1,N,n,0\}|
>>>|save?(Y;y;1/N;n;0):                        |是否保存到文件      |\{Y,y,1,N,n,0\}|
>>>|only save Coding?(Y;y;1/N;n;0):            |是否仅保存编码      |\{Y,y,1,N,n,0\}|
>>>|Change the board direction?(Y;y;1/N;n;0):  |是否改变棋盘方向    |\{Y,y,1,N,n,0\}|
>>>|Use the white pieces board?(Y;y;1/N;n;0):  |是否使用的是白方棋盘|\{Y,y,1,N,n,0\}|
>>>|New begin?(Y;y;1/N;n;0):                   |是否使用新的开始    |\{Y,y,1,N,n,0\}|
>>>|input Coding\[also H/h to help(README)\]>>>|输入编码以从此处开始|\{Y,y,1,N,n,0\}|
>>>|Is white move?(Y;y;1/N;n;0):               |是否为白方走棋      |\{Y,y,1,N,n,0\}|
>>>|Step:                                      |步数               |\(-INF,INF\)   |

>>>**特殊的**:  
>>>>从自定义局面开始可能需要输入`F`以刷新.  
>>>>不保证非从*1*开始的*Step*能正确运行.  

###### #ciallo~