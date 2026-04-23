/*构建循环队列类型，实现循环队列的初始化、判满、判空、入队、出队、读取队头元素、读取队尾元素的运算，
基于循环队列实现杨辉三角形N行数据的输出。
将栈和队列的类型声明和基本运算分别封装在stack.h和queue.h文件中，源程序直接#include “stack.h”和#include “queue.h”*/
#include "queue.h"
#include <stdio.h>
#define OK 1
#define ERROR 0
#define Stack_Size 50
#define QueueElemType int

int main(){
    SeqQueue q;
    int userchoice=1;
    QueueElemType x;
    while(userchoice!=0){
        printf("循环队列(int)的基本操作：\n");
        printf("1.初始化\n2.判空\n3.判满\n4.入队\n5.出队\n6.读取队头元素\n7.获取队尾元素\n8.杨辉三角输出\n");
        printf("请输入你需要进行的操作：");
        scanf("%d", &userchoice);
    switch(userchoice){
        case 1: InitQueue(&q);
                printf("初始化成功！\n");
                break;
        case 2: if(isQueueEmpty(q)==OK)
                    printf("队列为空！\n");
                else
                    printf("队列非空！\n");
                break;
        case 3: if(isQueueFull(q)==OK)
                    printf("队列已满！\n");
                else
                    printf("队列未满！\n");
                break;
        case 4: printf("请输入你要入队的元素：");
                scanf("%d", &x);
                while(x!=-1){
                EnterQueue(&q, x);
                printf("请继续输入你要入队的元素（输入-1结束）：");
                scanf("%d", &x);
                }
                break;     
        case 5: {QueueElemType e1;
                DeleteQueue(&q, &e1);
                printf("出队成功！\n");
                printf("出队元素为：%d\n", e1);
                break;}
        case 6: GetHead(q, &x);
                printf("对头元素为：%d\n", x);
                break;
        case 7: GetTail(q, &x);
                printf("队尾元素为：%d\n", x);
                break;
        case 8: YangHuiTriangle();
                printf("\n");
                break;
        default: printf("输入错误，请重新输入！\n");break;
        }
    printf("是否继续进行其他操作？（输入0结束，输入1继续）:");
    scanf("%d", &userchoice);
    }
}