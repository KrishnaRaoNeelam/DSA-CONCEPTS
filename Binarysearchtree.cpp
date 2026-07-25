#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct node *createBST(int value)
{
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    newnode->data=value;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
//insert a value
struct node *insert(struct node *root, int value )
{
    if(root==NULL)
       return createBST(value);

    if(value< root->data)
        root->left=insert(root->left, value);
    else if(value> root->data)
        root->right=insert(root->right, value);

    return root;
}
//inorder traversal..
void Inorder(struct node *root)
{
    if(root==NULL)
    {
        return;
    }
    Inorder(root->left);
    printf("%d", root->data);
    Inorder(root->right);
}
//preorder traversal..
void Preorder(struct node *root) 
{
    if(root==NULL)
    {
        return;
    }
    printf("%d", root->data);
    Preorder(root->left);
    Preorder(root->right);
}
//postorder traversal..
void Postorder(struct node *root)
{
    if(root==NULL)
    {
        return;
    }
    Postorder(root->left);
    Postorder(root->right);
    printf("%d", root->data);
}

int main()
{
    struct node *root=NULL;
    int n, value;

    printf("enter the number of nodes:\n");
    scanf("%d", &n);

    printf("enter %d values :\n", n);
    for(int i=0; i<n; i++)
    {
        scanf("%d", &value);
        root=insert(root, value);
    }

    printf("Inorder traversal..");
    Inorder(root);
    printf("\n");

    printf("preorder traversal..");
    Preorder(root);
    printf("\n");

    printf("Postorder traversal ..");
    Postorder(root);
    printf("\n");

    return 0;
}