/*题目：单链表基本操作的实现
内容：构建线性表的链式存储结构，采用动态分配方式实现单链表的初始化，数据的插入，删除，输出单链表内中各元素，
求单链表的长度，实现单链表中数据结点的按值排序，实现单链表的逆置，删除单链表中最大值（或最小值），
合并两个有序的单链表（有序的a表和有序的b表合并之后的结果正序或逆序保存在a表中），单链表的拆分（按值拆分或按次序拆分）等操作。
要求：
（1）要有能根据用户的输入来选择不同运算的菜单界面。
（2）单链表中数据元素的类型统一抽象表示为ElemType类型，具体类型不限，可以是整型、实型、字符型、或者是自己构造的一种结构体类型。
（3）实现课后习题有关单链表运算算法（至少3题）：
1.已知线性表中的元素(整数)以值递增有序排列,并以单链表作为存储结构。
  试写一高效算法,删除表中所有大于 mink 且小于 maxk 的元素(若表中存在这样的元素),
  分析算法的时间复杂度(注意:mink 和 maxk 是给定的两个参变量,它们的值为任意整数)。
2.假设两个按元素值递增有序排列的线性表 A 和 B 均以单链表作为存储结构,试编写算法,
  将表 A 和表 B 归并成一个按元素值递减有序排列的线性表 C,并要求利用原表(即表 A 和表 B 的结点空间存放表 C。
3.已知顺序表 L，试设计一个时间和空间两方面尽可能高效的算法，将 L 中的整数序列循环左移 p（0<p<n）个位置，
4.现有带头结点的单链表 L，设计尽可能高效的算法，查找链表中倒数第 k 个结点（k 为正整数）。若查找成功，输出该结点 data 域的值。

注意：
1.构造单链表结点类型（Node类型），注意Node *类型与LinkList类型的区别
2.单链表带头结点还是不带头结点
3.链表上排序算法的选择 */
#include<stdio.h>
#include<stdlib.h>

#define OK 1
#define ERROR 0

typedef int ElemType;

typedef struct Node{
    ElemType data;
    struct Node *next;
}Node,*LinkList;

//函数声明
int InitList(LinkList *L);
int CreateFromHead(LinkList L);
int CreateFromHead_userchose(LinkList L1,LinkList L2,LinkList L3);
int CreateFromTail(LinkList L);
int CreateFromTail_userchose(LinkList L1,LinkList L2,LinkList L3);
int DelList_index(LinkList L,int i,ElemType *e);
int DelList_value(LinkList L,ElemType e);
int DelList(LinkList L1,LinkList L2,LinkList L3);
int PrintList(LinkList L);
int PrintList_chose(LinkList L1,LinkList L2,LinkList L3);
int Length(LinkList L);
int Length_chose(LinkList L1,LinkList L2,LinkList L3);
int AscendList(LinkList L);
int AscendList_chose(LinkList L1,LinkList L2,LinkList L3);
int Inverse(LinkList L);
int Inverse_chose(LinkList L1,LinkList L2,LinkList L3);
int DelList_max(LinkList L);
int DelList_max_chose(LinkList L1,LinkList L2,LinkList L3);
int DelList_min(LinkList L);
int DelList_min_chose(LinkList L1,LinkList L2,LinkList L3);
LinkList MergeList(LinkList L1,LinkList L2);
int SplitList_value(LinkList L,LinkList *L3,LinkList *L4);
int SplitList_index(LinkList L,LinkList *L3,LinkList *L4);
int SplitList_chose(LinkList L1,LinkList L2,LinkList *L3,LinkList *L4);
int DelList_mink_maxk(LinkList L,int mink,int maxk);
int DelList_mink_maxk_chose(LinkList L1,LinkList L2,LinkList L3);
int Mergelist_reserve(LinkList L1,LinkList L2);
int LeftMove(LinkList L,int p);
int LeftMove_chose(LinkList L1,LinkList L2,LinkList L3);
int Find_k(LinkList L,int k);
int Find_k_chose(LinkList L1,LinkList L2,LinkList L3);

//主函数
int main (){
    int i,userchose;
    LinkList L1,L2,L3,L4;

while(i){
    printf("=======单链表基本操作=======\n"
            "1.单链表初始化\n"
            "2.数据插入（头插）\n"
            "3.数据插入（尾插）\n"
            "4.数据删除\n"
            "5.输出单链表\n"
            "6.求链表长度\n"
            "7.按值排序（升序）\n"
            "8.链表逆置\n"
            "9.删除链表最大值\n"
            "10.删除链表最小值\n"
            "11.升序合并两个链表\n"
            "12.链表拆分\n"
            "13.删除链表中大于mink且小于maxk的元素\n"
            "14.两个递增链表L1,L2合并为递减链表，并存入L1\n"
            "15.左移链表L的元素p个位置\n"
            "16.查找链表中倒数第k个结点\n"
            "请输入你需要操作的序号:"
    );

    scanf("%d",&userchose);
    switch(userchose){
        case 1: InitList(&L1);InitList(&L2);InitList(&L3);InitList(&L4);break;            //单链表初始化
        case 2: CreateFromHead_userchose(L1,L2,L3);break;                   //头插法建立单链表
        case 3: CreateFromTail_userchose(L1,L2,L3);break;                   //尾插法建立单链表
        case 4: DelList(L1,L2,L3);break;                                    //数据删除
        case 5: PrintList_chose(L1,L2,L3);break;                            //输出单链表
        case 6: Length_chose(L1,L2,L3);break;                               //求链表长度
        case 7: AscendList_chose(L1,L2,L3);break;                           //按值排序（升序）
        case 8: Inverse_chose(L1,L2,L3);break;                              //链表逆置
        case 9: DelList_max_chose(L1,L2,L3);break;                          //删除链表最大值
        case 10: DelList_min_chose(L1,L2,L3);break;                         //删除链表最小值
        case 11: L1=MergeList(L1,L2);printf("L1:");PrintList(L1);break;     //升序合并两个链表
        case 12: SplitList_chose(L1,L2,&L3,&L4);break;                      //链表拆分
        case 13: DelList_mink_maxk_chose(L1,L2,L3);break;                   //删除链表中大于mink且小于maxk的元素
        case 14: Mergelist_reserve(L1,L2);printf("L1:");PrintList(L1);break;//两个递增链表合并为递减，存入原表
        case 15: LeftMove_chose(L1,L2,L3);break;                            //左移链表L的元素p个位置 
        case 16: Find_k_chose(L1,L2,L3);break;                              //查找链表中倒数第k个结点
        default: printf("输入错误，请重新输入\n");break;
    }
    printf("\n如需结束，输入0;\n否则输入1: ");
    scanf("%d",&i);
}
}

//单链表初始化
int InitList(LinkList *L){
    *L=(LinkList)malloc(sizeof(Node));
    if(*L==NULL)
    return ERROR;
    (*L)->next=NULL;
    return OK;
}

//头插法建立单链表
int CreateFromHead(LinkList L){
    Node *s;
    ElemType e;
    int flag=1;
    while(flag){
        printf("请输入元素值(输入-1结束)：");
        scanf("%d",&e);
        if(e!=-1){
            s=(Node*)malloc(sizeof(Node));
            s->data=e;
            s->next=L->next;
            L->next=s;
        }
        else 
        flag=0;
    }
    return OK;
}

//选择链表进行插入（头插）
int CreateFromHead_userchose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请选择你要插入的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: CreateFromHead(L1);break;
        case 2: CreateFromHead(L2);break;
        case 3: CreateFromHead(L3);break;
        default: printf("输入错误，请重新输入\n");break;
    }
    return OK;
}

//尾插法建立单链表
int CreateFromTail(LinkList L){
    Node *r,*s;
    int flag=1;
    ElemType e;
    r=L;
    while(flag){
        printf("请输入元素值(输入-1结束)：");
        scanf("%d",&e);
         if(e!=-1){
            s=(Node*)malloc(sizeof(Node));
            s->data=e;
            r->next=s;
            r=s;
        }
        else {
        flag=0;
        r->next=NULL;
        }
    }
    return OK;
}

//选择链表进行插入（尾插）
int CreateFromTail_userchose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请选择你要插入的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: CreateFromTail(L1);break;
        case 2: CreateFromTail(L2);break;
        case 3: CreateFromTail(L3);break;
        default: printf("输入错误，请重新输入\n");break;
    }
    return OK;
}

//数据删除(按序)
int DelList_index(LinkList L,int i,ElemType *e){
    Node *pre ,* r;
    int k;
    pre = L;
    k=0;
    while(pre->next!=NULL&&k<i-1){
        pre=pre->next;
        k++;
     }
    if(pre->next==NULL){
        printf("删除位置不合法\n");
        return ERROR;
    }
    r=pre->next;
    pre->next=r->next;
    *e=r->data;
    free(r);
    printf("删除的元素值为：%d\n",*e);
    return OK;
}

//数据删除（按值）
int DelList_value(LinkList L,ElemType e){
    Node *pre,*r,*p;
    pre=L;
    p=L->next;
    r=NULL;
    int delate=0;
    while(p!=NULL){
        if(p->data==e){
            r=p;
            pre->next=p->next;
            p=pre->next;
            free(r);
            printf("删除的元素值为：%d\n",e);
            
            delate=1;
        } 
        else{
            pre=p;
            p=p->next;
        }    
    }
    if(delate==1){
    printf("删除后链表：");
    PrintList(L);
}
    if(delate==0){
    printf("未找到该元素！\n");
    return ERROR;
    }
    return OK;
}

//数据删除（整合）
int DelList(LinkList L1,LinkList L2,LinkList L3){
    ElemType e;
    int userchose1,userchose2;
    int i;
    printf("请输入你需要操作的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose1);
   printf("请选择删除方式：1.按序号  2.按值\n");
    scanf("%d", &userchose2);

    switch (userchose1) {
        case 1:
            if (userchose2 == 1) {
                printf("请输入删除序号：");
                scanf("%d", &i);
                DelList_index(L1, i, &e);
            } else if (userchose2 == 2) {
                printf("请输入删除元素值：");
                scanf("%d", &e);
                DelList_value(L1, e);
            } else printf("输入错误！\n");
            break;

        case 2:
            if (userchose2 == 1) {
                printf("请输入删除序号：");
                scanf("%d", &i);
                DelList_index(L2, i, &e);
            } else if (userchose2 == 2) {
                printf("请输入删除元素值：");
                scanf("%d", &e);
                DelList_value(L2, e);
            } else printf("输入错误！\n");
            break;

        case 3:
            if (userchose2 == 1) {
                printf("请输入删除序号：");
                scanf("%d", &i);
                DelList_index(L3, i, &e);
            } else if (userchose2 == 2) {
                printf("请输入删除元素值：");
                scanf("%d", &e);
                DelList_value(L3, e);
            } else printf("输入错误！\n");
            break;

        default:
            printf("输入错误！\n");
            break;
    }
    return OK;
}

//输出
int PrintList(LinkList L){
    if(L==NULL||L->next==NULL){
        printf("链表为空！\n");
        return ERROR;
    }
    Node *p;
    p=L->next;
    while(p){
        printf("%d ",p->data);
        p=p->next;
    }
    printf("\n");
    return OK;
}

//输出(整合)
int PrintList_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请输入你要输出的链表：1.L1 2.L2 3.L3\n");
    printf("L");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: PrintList(L1);break;
        case 2: PrintList(L2);break;
        case 3: PrintList(L3);break;
        default:break;
    }
    return OK;
}

//求链表长度
int Length(LinkList L){
    Node *p;
    int length=0;
    p=L->next;
    while(p){
        length++;
        p=p->next;
    }
    return length;
}

//求长度（整合）
int Length_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose,length;
    printf("请输入你要输出的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: length=Length(L1);printf("%d\n",length);break;
        case 2: length=Length(L2);printf("%d\n",length);break;
        case 3: length=Length(L3);printf("%d\n",length);break;
        default:break;
    }
    return OK;
}

//升序排列
int AscendList(LinkList L){  
    if(L == NULL || L->next == NULL){
        return OK;
    }
    Node *pre,*p,*temp,*min_pre,*min_node;
    for(pre = L; pre->next != NULL; pre = pre->next){
        min_pre = pre;
        min_node = pre->next;
        for(p = pre->next; p != NULL; p = p->next){
            if(p->data < min_node->data){
                min_node = p;
                min_pre = min_pre->next;
            }
        }
        if(min_node != pre->next){
            min_pre->next = min_node->next;
            temp = pre->next;
            pre->next = min_node;
            min_node->next = temp;
        }
    }
    return OK;
}

//升序排列（整合）
int AscendList_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请输入你要排序的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: AscendList(L1);printf("排序后链表：");PrintList(L1);break;
        case 2: AscendList(L2);printf("排序后链表：");PrintList(L2);break;
        case 3: AscendList(L3);printf("排序后链表：");PrintList(L3);break;
        default:break;
    }
    return OK;
}

//链表逆置
int Inverse(LinkList L){
    Node *pre,*p,*temp;
    pre=NULL;
    p=L->next;
    while(p){
        temp=p->next;
        p->next=pre;
        pre=p;
        p=temp;
    }
    L->next=pre;
    return OK;
}

//链表逆置（整合）
int Inverse_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请输入你要逆置的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: Inverse(L1);printf("逆置后链表：");PrintList(L1);break;
        case 2: Inverse(L2);printf("逆置后链表：");PrintList(L2);break;
        case 3: Inverse(L3);printf("逆置后链表：");PrintList(L3);break;
        default:break;
    }
    return OK;
}

//删除链表最大值
int DelList_max(LinkList L){
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法删除\n");
        return ERROR;
    }
    Node *pre,*p,*max_pre,*max_node;
    pre=L;
    p=L->next;
    max_pre=pre;
    max_node=p;
    while(p){
        if(p->data>max_node->data){
            max_pre=pre;
            max_node=p;
        }
        pre=p;
        p=p->next;
    }
    max_pre->next=max_node->next;
    printf("删除的最大值为：%d\n",max_node->data);
    free(max_node);
    return OK;
}

//删除链表最大值（整合）
int DelList_max_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请输入你要删除最大值的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: DelList_max(L1);break;
        case 2: DelList_max(L2);break;
        case 3: DelList_max(L3);break;
        default:break;
    }
    return OK;
}

//删除链表最小值
int DelList_min(LinkList L){
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法删除\n");
        return ERROR;
    }
    Node *pre,*p,*min_pre,*min_node;
    pre=L;
    p=L->next;
    min_pre=pre;
    min_node=p;
    while(p){
        if(p->data<min_node->data){
            min_pre=pre;
            min_node=p;
        }
        pre=p;
        p=p->next;
    }
    min_pre->next=min_node->next;
    printf("删除的最小值为：%d\n",min_node->data);
    free(min_node);
    return OK;
}

//删除链表最小值（整合）
int DelList_min_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    printf("请输入你要删除最小值的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    switch(userchose){
        case 1: DelList_min(L1);break;
        case 2: DelList_min(L2);break;
        case 3: DelList_min(L3);break;
        default:break;
    }
    return OK;
}

//升序合并两个链表
LinkList MergeList(LinkList L1,LinkList L2){
    AscendList(L1);
    AscendList(L2);
    Node *pa,*pb,*r;
    pa=L1->next;
    pb=L2->next;
    
    L1->next=NULL;
    r=L1;
    while(pa!=NULL&&pb!=NULL){
        if(pa->data<=pb->data){
            r->next=pa;
            r=pa;
            pa=pa->next;
        }
        else{
            r->next=pb;
            r=pb;
            pb=pb->next;
        }
    }
    if(pa!=NULL)
        r->next=pa;
    else 
        r->next=pb;
   
    free(L2);
    InitList(&L2);
    return L1;
}

//链表拆分（按值）
int SplitList_value(LinkList L,LinkList *L3,LinkList *L4){
    InitList(L3);
    InitList(L4);
    Node *p=L->next;
    Node *r3=*L3,*r4=*L4;

    if(L==NULL||L->next==NULL){
        printf("链表为空，无法拆分\n");
        return ERROR;
    }

    printf("请输入拆分值：");
    ElemType e;
    scanf("%d",&e);

    while(p){
            Node *s=(Node*)malloc(sizeof(Node));         
            s->data=p->data;
            s->next=NULL;
            if(p->data<=e){
            r3->next=s;
            r3=s;
            }
        else{
            r4->next=s;
            r4=s;
            }
        p=p->next;
}
return OK;
}

//链表拆分（按次序）
int SplitList_index(LinkList L,LinkList *L3,LinkList *L4){
    InitList(L3);
    InitList(L4);
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法拆分\n");
        return ERROR;
    }
    Node *p=L->next;
    Node *r3=*L3,*r4=*L4;
    int i=0,k;
    int len=Length(L);
    printf("请输入拆分位置：");
    scanf("%d",&k);
    if(k>len||k<1){
        printf("超出最大序号\n");
        return ERROR;
    }
    while(p){Node *s=(Node*)malloc(sizeof(Node));
            s->data=p->data;
            s->next=NULL;
        if(i<k){
            r3->next=s;
            r3=s;
        }
        else{
            r4->next=s;
            r4=s;
        }
        p=p->next;
        i++;
}
return OK;
}

//链表拆分（整合）
int SplitList_chose(LinkList L1,LinkList L2,LinkList *L3,LinkList *L4){
    int userchose1,userchose2;
    printf("请输入你要拆分的链表：1.L1 2.L2 \n");
    scanf("%d",&userchose1);
    switch(userchose1){
        case 1: 
                printf("请选择拆分方式：1.按值  2.按次序\n");
                scanf("%d", &userchose2);
                if (userchose2 == 1) {
                    SplitList_value(L1,L3,L4);
                    printf("L3:");PrintList(*L3);
                    printf("L4:");PrintList(*L4);
                } else if (userchose2 == 2) {
                    SplitList_index(L1,L3,L4);
                    printf("L3:");PrintList(*L3);
                    printf("L4:");PrintList(*L4);
                } else printf("输入错误！\n");
                break;

        case 2: 
                printf("请选择拆分方式：1.按值  2.按次序\n");
                scanf("%d", &userchose2);
                if (userchose2 == 1) {
                    SplitList_value(L2,L3,L4);
                    printf("L3:");PrintList(*L3);
                    printf("L4:");PrintList(*L4);
                } else if (userchose2 == 2) {
                    SplitList_index(L2,L3,L4);
                    printf("L3:");PrintList(*L3);
                    printf("L4:");PrintList(*L4);
                } else printf("输入错误！\n");
                break;
        default:break;
    }
    return OK;
}

//已知线性表中的元素(整数)以值递增有序排列,删除表中所有大于 mink 且小于 maxk 的元素(若表中存在这样的元素)
int DelList_mink_maxk(LinkList L,ElemType mink,ElemType maxk){
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法删除\n");
        return ERROR;
    }
    Node *pre,*p,*r;
    pre=L;
    p=L->next;
    int delate=0;
    while(p){
        if(p->data>mink&&p->data<maxk){
            r=p;
            pre->next=p->next;
            p=pre->next;
            printf("删除的元素值为：%d\n",r->data);
            free(r);
            delate=1;
        }
        else{
            pre=p;
            p=p->next;
        }
    }
    if(delate==1){
    printf("删除后链表：");
    PrintList(L);
    }
    if(delate==0){
    printf("未找到符合条件的元素！\n");
    return ERROR;
    }
    return OK;
}

//删除链表中大于mink且小于maxk的元素（整合）
int DelList_mink_maxk_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose;
    ElemType mink,maxk;
    printf("请输入你要删除元素的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    printf("请输入mink和maxk的值：");
    scanf("%d %d",&mink,&maxk);
    switch(userchose){
        case 1: DelList_mink_maxk(L1,mink,maxk);break;
        case 2: DelList_mink_maxk(L2,mink,maxk);break;
        case 3: DelList_mink_maxk(L3,mink,maxk);break;
        default:break;
    }
    return OK;
}

//两个递增链表合并为递减，存入原表
int Mergelist_reserve(LinkList L1,LinkList L2){
   MergeList(L1,L2);
   Inverse(L1);
   return OK;
}

//将L左移p个位置
int LeftMove(LinkList L,int p){
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法左移\n");
        return ERROR;   
    }
    int len=Length(L);
    if(p>len||p<1){
        printf("超出最大序号\n");
        return ERROR;
    }
    Node *pre=L,*p_node,*r;
    int i=0;
    while(i<p){
        pre=pre->next;
        i++;
    }
    r=L;
    while(r->next){     
        r=r->next;
    }
    p_node=pre->next;
    pre->next=NULL;
    r->next=L->next;
    L->next=p_node;
    return OK;
}

//将L左移p个位置（整合）
int LeftMove_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose,p;
    printf("请输入你要左移的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    printf("请输入左移位置p：");
    scanf("%d",&p);
    switch(userchose){
        case 1: LeftMove(L1,p);printf("左移后链表：");PrintList(L1);break;
        case 2: LeftMove(L2,p);printf("左移后链表：");PrintList(L2);break;
        case 3: LeftMove(L3,p);printf("左移后链表：");PrintList(L3);break;
        default:break;
    }
    return OK;
}

//查找链表中倒数第k个结点
int Find_k(LinkList L,int k){
    if(L==NULL||L->next==NULL){
        printf("链表为空，无法查找\n"); 
        return ERROR;
    }
    Node *head_p,*tail_p;
    head_p=tail_p=L->next;
    int i=0;
    while(tail_p&&i<k-1){
        tail_p=tail_p->next;
        i++;
    }
    if(tail_p==NULL){
        printf("超出最大序号\n");
        return ERROR;
    }
    while(tail_p->next){
        head_p=head_p->next;
        tail_p=tail_p->next;
    }
    printf("链表中倒数第%d个结点的值为：%d\n",k,head_p->data);
    return OK;
}

//查找链表中倒数第k个结点（整合）
int Find_k_chose(LinkList L1,LinkList L2,LinkList L3){
    int userchose,k;
    printf("请输入你要查找的链表：1.L1 2.L2 3.L3\n");
    scanf("%d",&userchose);
    printf("请输入k的值：");
    scanf("%d",&k);
    switch(userchose){
        case 1: Find_k(L1,k);break;
        case 2: Find_k(L2,k);break;
        case 3: Find_k(L3,k);break;
        default:break;      
    }
    return OK;  
}