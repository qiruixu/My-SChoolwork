/*构建顺序栈类型，实现顺序栈的初始化、判满、判空、入栈、出栈、读取栈顶元素运算，
基于顺序栈实现表达式或文本中括号是否匹配的检验、中缀表达式转换成后缀表达式；
将栈和队列的类型声明和基本运算分别封装在stack.h和queue.h文件中，源程序直接#include “stack.h”和#include “queue.h”*/
#include<stdio.h>
#include<ctype.h>
#define OK 1
#define ERROR 0
#define Stack_Size 50
#define StackElemType char


typedef struct{
    StackElemType elem[Stack_Size];
    int top;
}SeqStack;

int InitStack(SeqStack *s);
int isStackEmpty(SeqStack s);
int isStackFull(SeqStack s);
int Push(SeqStack *s, StackElemType e);
int Pop(SeqStack *s, StackElemType *e);
int GetTop(SeqStack s, StackElemType *e);
int match(char a,char b);
int BracketMatch(char *str);
int isOperator(char c);
int get_index(char c,char *str);
void InfixToPostfix(char *infix, char *postfix,char *op);

//初始化
int InitStack(SeqStack *s){
    s->top = -1;
    return OK;
}

//判空
int isStackEmpty(SeqStack s){
    if(s.top == -1){
        return OK;}
    else
        return ERROR;
}

//判满
int isStackFull(SeqStack s){
    if(s.top == Stack_Size - 1){
        return OK;}
    else 
        return ERROR;
}

//进栈
int Push(SeqStack *s, StackElemType e){
    if(isStackFull(*s))
        return ERROR;
    s->top++;
    s->elem[s->top] = e;
    return OK;
}
//字符串进栈
int Push_str(SeqStack *s, char *str){
    int i;
    for(i=0;str[i]!='\0';i++){
        if(Push(s,str[i])==ERROR)
            return ERROR;
    }
    return OK;
}

//出栈
int Pop(SeqStack *s, StackElemType *e){
    if(isStackEmpty(*s))
        return ERROR;
    *e = s->elem[s->top];
    s->top--;
    return OK;
}   

//读栈顶元素
int GetTop(SeqStack s, StackElemType *e){
    if(isStackEmpty(s))        
        return ERROR;
    *e = s.elem[s.top];
    return OK;
}

// 匹配函数：判断两个括号是否成对
int match(char a, char b) {
    if(a == '(' && b == ')') return 1;
    if(a == '[' && b == ']') return 1;
    if(a == '{' && b == '}') return 1;
    return 0;
}

// 括号匹配主函数
int BracketMatch(char *str) {
    SeqStack s;
    InitStack(&s); 
    StackElemType e;
    int i = 0;
    int flag = 1;
    for(i = 0; str[i] != '\0'; i++) {
        switch(str[i]) {
            case '(':
            case '[':
            case '{':
                Push(&s, str[i]);
                break;
            case ')':
            case ']':
            case '}':
                if(isStackEmpty(s)) {
                    printf("第%d个字符 '%c' 无匹配的左括号\n", i+1, str[i]);
                    flag = 0;
                    break;
                }
                Pop(&s, &e);
                if(!match(e, str[i])) {
                    printf("第%d个字符 '%c' 与 '%c' 不匹配\n", i+1, str[i], e);
                    flag = 0;
                }
                break;
        }
        if(flag == 0) break; 
    }
    if(flag!=0 && isStackEmpty(s)==0) {
        printf("有左括号无匹配对象\n");
        flag = 0;
    }
    return flag;
}

//中缀转后缀
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')' || c == '#';
}       

int get_index(char c,char *str){
    int i=0;
    while(c!=*str && *str!='\0'){
        i++;
        str++;
    }
    return i;
}

void InfixToPostfix(char *infix, char *postfix,char *op){
        int priority[7][7] = {
                    { 1,  1, -1, -1, -1,  1,  1 },
                    { 1,  1, -1, -1, -1,  1,  1 },
                    { 1,  1,  1,  1, -1,  1,  1 },
                    { 1,  1,  1,  1, -1,  1,  1 },
                    {-1, -1, -1, -1, -1,  0,  2 },
                    { 1,  1,  1,  1,  1,  1,  1 },
                    {-1, -1, -1, -1, -1,  2,  0 }
                    };
        SeqStack s;
        InitStack(&s);
        Push(&s,'#');
        int i=0,j=0;
        char e;
        int row,col,getPriority;
        while(infix[i]!='\0'){
            if(isalpha(infix[i])){
                postfix[j]=infix[i];
                j++;
                i++;
            }
            else{
                if(isOperator(infix[i])){
                    GetTop(s, &e);
                    row=get_index(e,op);
                    col=get_index(infix[i],op);
                    getPriority=priority[row][col];
                    if(getPriority==1){
                        Pop(&s,&postfix[j]);
                        j++;
                    }   
                    else if(getPriority==-1){
                        Push(&s,infix[i]);
                        i++;
                    }
                    else if(getPriority==0){
                         Pop(&s,&e);
                         i++;
                    }
                    else if(getPriority==2){
                        Pop(&s,&e);
                        i++;
                    }
                }
                else
                    i++;
            }
        }
        char temp;
        while(GetTop(s,&temp)==OK && temp!='#'){
            Pop(&s,&postfix[j]);
            j++;
        }
        postfix[j]='\0';
}
      