/*构建顺序栈类型，实现顺序栈的初始化、判满、判空、入栈、出栈、读取栈顶元素运算，
基于顺序栈实现表达式或文本中括号是否匹配的检验、中缀表达式转换成后缀表达式；
将栈和队列的类型声明和基本运算分别封装在stack.h和queue.h文件中，源程序直接#include “stack.h”和#include “queue.h”*/
#include "stack.h"
#include <stdio.h>

int main(){ 
    int userchoice=1;
    SeqStack s;
    char e;
    while(userchoice!=0){
        printf("顺序栈(char)的基本操作：\n");
        printf("1.初始化\n2.判空\n3.判满\n4.入栈\n5.出栈\n6.读取栈顶元素\n7.括号匹配\n8.中缀转后缀\n");
        printf("请输入你需要进行的操作：");
        scanf("%d", &userchoice);
    switch(userchoice){
        case 1: InitStack(&s);
                printf("初始化成功！\n");
                break;
        case 2: if(isStackEmpty(s)==OK)
                    printf("栈为空！\n");
                else
                    printf("栈非空！\n");
                break;
        case 3: if(isStackFull(s)==OK)
                    printf("栈已满！\n");
                else
                    printf("栈未满！\n");
                break;
        case 4: printf("请输入你要入栈的元素：");
                char str[Stack_Size];
                scanf(" %s", str);
                Push_str(&s, str);
                printf("入栈成功！\n");
                break;     
        case 5: {char e1;
                Pop(&s, &e1);
                printf("出栈成功！\n");
                printf("出栈元素为：%c\n", e1);
                break;}
        case 6: GetTop(s, &e);
                printf("栈顶元素为：%c\n", e);
                break;
        case 7: {char str[Stack_Size];
                printf("请输入要匹配括号：");
                scanf(" %s", str);
                BracketMatch(str);
                printf("\n");                
                break;}
        case 8: {char infix[Stack_Size], postfix[Stack_Size], op[] = "+-*/()#";
                printf("请输入中缀表达式：");
                scanf(" %s", infix);
                InfixToPostfix(infix, postfix, op);
                printf("对应的后缀表达式为：%s\n", postfix);
                break;}
       
        default: printf("输入错误，请重新输入！\n");break;
        }
    printf("是否继续进行其他操作？（输入0结束，输入1继续）:");
    scanf("%d", &userchoice);
    }
}