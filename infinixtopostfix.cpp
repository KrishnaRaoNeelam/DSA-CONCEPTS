#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#define SIZE 100

char stack[SIZE];
int top=-1;

//push function
void push(char c)
{
    stack[++top]=c;
}

//pop function.
char pop()
{
    return stack[top--];
}

//function to define operator precedence
int precedence(char c)
{
    if(c=='+' || c=='-') return 1;
    if(c=='*' || c=='/') return 2;
    if(c=='^') return 3;
    return 0;
}
//function to coonvert infix to postfix..
void infixTopostfix(char* exp)
{
    int i, k=0;
    char postfix[SIZE], c;
    for(i=0; i<exp[i]; i++)
    {
        c=exp[i];

        if(isalnum(c))
        {
            postfix[k++]=c;
        }
        else if(c=='(')
        {
            push(c);
        }
        else if(c==')')
        {
            while(top!=-1 && stack[top]!='(')
                postfix[k++]=pop();
            if(top!=-1) pop();
        }
        else{
            while(top!=-1 && precedence(stack[top])>=precedence(c))
                postfix[k++]=pop();
            push(c);
        }
    }
    //pop all remaining operators
    while(top!=-1)
    {
        postfix[k++]=pop();
        postfix[k]='\0';
        printf("postfix expression: %s\n", postfix);
    }
}
int main()
{
    char exp[]="A+B*(C-D)/E+F";
    printf("infix expression %s\n", exp);
    infixTopostfix(exp);

    return 0;
}

