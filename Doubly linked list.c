/*   For Doubly linked list
                  -Made by Arafat   */

#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int key;
    struct Node* R;
    struct Node* L;
};

struct Node* head=NULL;
struct Node* tail=NULL;

int findlength()
{
    struct Node* temp=head;
    int l=0;
    while(temp)
    {
        l++;
        temp=temp->R;
    }
    return l;
}

void insertAtFirst(int n)
{
    struct Node* temp=(struct Node*)malloc(sizeof(struct Node));
    temp->key=n;
    temp->L=NULL;
    temp->R=head;
    if(head!=NULL) head->L=temp;
    head=temp;
    if(tail==NULL) tail=head;
}

void insertAtLast(int n)
{
    struct Node* temp=(struct Node*)malloc(sizeof(struct Node));
    temp->key=n;
    temp->R=NULL;
    temp->L=tail;
    if(tail!=NULL) tail->R=temp;
    tail=temp;
    if(head==NULL) head=tail;
}

void insertAtMiddle(int n,int p)
{
    struct Node* temp=(struct Node*)malloc(sizeof(struct Node));
    temp->key=n;
    if(head==NULL)
    {
        temp->R=NULL;
        temp->L=NULL;
        head=temp;
        tail=temp;
        return;
    }
    struct Node* temp2=head;
    for(int i=1; i<p; i++)
    {
        temp2=temp2->R;
        if(temp2==NULL) break;
    }
    temp->R=temp2->R;
    temp->L=temp2;
    if(temp2->R!=NULL) temp2->R->L=temp;
    temp2->R=temp;
    if(temp2==tail) tail=temp;
}

void deleteAtFirst()
{
    if(head==NULL) return;
    struct Node* temp=head;
    head=head->R;
    if(head!=NULL) head->L=NULL;
    else tail=NULL;
    free(temp);
}

void deleteAtLast()
{
    if(tail==NULL) return;
    struct Node* temp=tail;
    tail=tail->L;
    if(tail!=NULL) tail->R=NULL;
    else head=NULL;
    free(temp);
}

void deleteAtMiddle(int p)
{
    struct Node* temp=head;
    while(temp!=NULL && temp->key!=p)
    {
        temp=temp->R;
    }
    if(temp==NULL) return;
    if(temp==head)
    {
        deleteAtFirst();
        return;
    }
    if(temp==tail)
    {
        deleteAtLast();
        return;
    }
    temp->L->R=temp->R;
    temp->R->L=temp->L;
    free(temp);
}

struct Node* findElement(int n)
{
    struct Node* temp=head;
    while(temp!=NULL && temp->key!=n)
    {
        temp=temp->R;
    }
    return temp;
}

int occur(int n)
{
    int l=0;
    struct Node* temp=head;
    while(temp!=NULL)
    {
        if(temp->key==n) l++;
        temp=temp->R;
    }
    return l;
}

void printlist()
{
    struct Node* temp=head;
    while(temp)
    {
        printf("%d ",temp->key);
        temp=temp->R;
    }
    printf("\n");
}

void deleteOccur(int p)
{
    struct Node* temp=head;
    while(temp!=NULL)
    {
        if(temp->key==p)
        {
            struct Node* del=temp;
            if(temp==head)
            {
                deleteAtFirst();
                temp=head;
                continue;
            }
            else if(temp==tail)
            {
                deleteAtLast();
                return;
            }
            else
            {
                temp->L->R=temp->R;
                temp->R->L=temp->L;
                temp=temp->R;
                free(del);
                continue;
            }
        }
        temp=temp->R;
    }
}

void replaceOccur(int n,int p)
{
    struct Node* temp=head;
    while(temp!=NULL)
    {
        if(temp->key==n)
        {
            temp->key=p;
        }
        temp=temp->R;
    }
}

int main()
{
    int choice,i=1,n,k,p;
    while(i!=0)
    {
        printf("Select an operation:\n");
        printf("Press 1 for Finding the length of the list\n");
        printf("Press 2 for inserting an element to the list\n");
        printf("Press 3 for deleting an element from the list\n");
        printf("Press 4 finding an element from the list\n");
        printf("Press 5 for finding out the number of times an element occurs in the list\n");
        printf("Press 6 deleting all occurrences of an item from the list\n");
        printf("Press 7 replacing all occurrences of an item from the list\n");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            printf("Length of this list = %d\n",findlength());
            break;

        case 2:
            printf("Enter 1 for inserting at first, 2 for last, 3 for middle:\n");
            scanf("%d",&k);
            if(k==1)
            {
                printf("Enter the number you wanna add:\n");
                scanf("%d",&n);
                insertAtFirst(n);
            }
            else if(k==2)
            {
                printf("Enter the number you wanna add:\n");
                scanf("%d",&n);
                insertAtLast(n);
            }
            else if(k==3)
            {
                printf("Enter the number you wanna add & its position:\n");
                scanf("%d %d",&n,&p);
                insertAtMiddle(n,p-1);
            }
            printf("After inserting, list:\n");
            printlist();
            break;

        case 3:
            printf("Enter 1 for deleting at first, 2 for last, 3 for middle:\n");
            scanf("%d",&k);
            if(k==1)
            {
                deleteAtFirst();
            }
            else if(k==2)
            {
                deleteAtLast();
            }
            else if(k==3)
            {
                printf("Enter the element you wanna delete:\n");
                scanf("%d",&p);
                deleteAtMiddle(p);
            }
            printf("After deleting, list:\n");
            printlist();
            break;

        case 4:
            printf("Enter the element you wanna find:\n");
            scanf("%d",&n);
            if(findElement(n)) printf("Found\n");
            else printf("Not found\n");
            break;

        case 5:
            printf("Enter the element you wanna find its occurance:\n");
            scanf("%d",&n);
            printf("Here %d appears %d times in the list \n",n,occur(n));
            break;

        case 6:
            printf("Enter the element you wanna delete its occurance:\n");
            scanf("%d",&n);
            deleteOccur(n);
            printf("After deleting %d and its occurances from the list:\n",n);
            printlist();
            break;

        case 7:
            printf("Enter the element you wanna replace its occurance & the item you want to replace with:\n");
            scanf("%d %d",&n,&p);
            replaceOccur(n,p);
            printf("After replacing %d with %d in the list:\n",n,p);
            printlist();
            break;
        }
        printf("Do you wish to continue? if yes press 1 else press 0:\n");
        scanf("%d",&i);
    }
    return 0;
}
