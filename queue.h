/*构建循环队列类型，实现循环队列的初始化、判满、判空、入队、出队、读取队头元素、读取队尾元素的运算，
基于循环队列实现杨辉三角形N行数据的输出。
将栈和队列的类型声明和基本运算分别封装在stack.h和queue.h文件中，源程序直接#include “stack.h”和#include “queue.h”*/
#include<stdio.h>
#define OK 1
#define ERROR 0
#define Queue_Size 50
#define QueueElemType int

typedef struct {
    QueueElemType elem[Queue_Size];
    int front;
    int rear;
}SeqQueue;

int InitQueue(SeqQueue *q);
int isQueueEmpty(SeqQueue q);
int isQueueFull(SeqQueue q);
int EnterQueue(SeqQueue *q, QueueElemType e);
int DeleteQueue(SeqQueue *q, QueueElemType *e);
int GetHead(SeqQueue q, QueueElemType *e);
int GetTail(SeqQueue q, QueueElemType *e);
void YangHuiTriangle();

//初始化
int InitQueue(SeqQueue *q){
    q->front=q->rear=0;
    return OK;
}

//判空
int isQueueEmpty(SeqQueue q){
    if(q.front==q.rear){
        return OK;}
    else        
        return ERROR;
}

//判满
int isQueueFull(SeqQueue q){
    if((q.rear+1)%Queue_Size==q.front){

        return OK;}
    else
        return ERROR;
}

//入队
int EnterQueue(SeqQueue *q, QueueElemType e){
    if(isQueueFull(*q))
        return ERROR;
    q->elem[q->rear]=e;
    q->rear=(q->rear+1)%Queue_Size;
    return OK;
}


//出队
int DeleteQueue(SeqQueue *q, QueueElemType *e){
    if(isQueueEmpty(*q))
        return ERROR;
    *e=q->elem[q->front];
    q->front=(q->front+1)%Queue_Size;
    return OK;
}

//读取队头元素
int GetHead(SeqQueue q, QueueElemType *e){
    if(isQueueEmpty(q))
        return ERROR;
    *e=q.elem[q.front];
    return OK;
}

//读取队尾元素
int GetTail(SeqQueue q, QueueElemType *e){
    if(isQueueEmpty(q))
        return ERROR;
    *e=q.elem[(q.rear-1+Queue_Size)%Queue_Size];
    return OK;
}

//杨辉三角
void YangHuiTriangle(){
    SeqQueue q;
    InitQueue(&q);
    int n,N,i,temp,x;
    printf("请输入杨辉三角的层数：");
    scanf("%d",&N);
    EnterQueue(&q, 1);
    for(n=2;n<=N;n++){
        EnterQueue(&q,1);
        for(i=1;i<=n-2;i++){
            DeleteQueue(&q,&temp);
            printf("%d ",temp);
            GetHead(q,&x);
            printf(" ");
            temp=temp+x;
            EnterQueue(&q,temp);
        }
        DeleteQueue(&q,&x);
        printf("%d\n",x);
        EnterQueue(&q,1);
    }
    while(!isQueueEmpty(q)){
        DeleteQueue(&q,&x);
        printf("%d  ",x);
    }


}