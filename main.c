#include<stdio.h>
#include<stdlib.h>

struct Node{
    int roll, marks;
    struct Node *left, *right;
};

struct Node* create(int r,int m){
    struct Node* n=(struct Node*)malloc(sizeof(struct Node));
    n->roll=r;
    n->marks=m;
    n->left=n->right=NULL;
    return n;
}

struct Node* insert(struct Node* root,int r,int m){
    if(root==NULL) return create(r,m);

    if(r<root->roll)
        root->left=insert(root->left,r,m);
    else
        root->right=insert(root->right,r,m);

    return root;
}

struct Node* minValue(struct Node* root){
    while(root->left!=NULL)
        root=root->left;
    return root;
}

struct Node* deleteNode(struct Node* root,int key){
    if(root==NULL) return root;

    if(key<root->roll)
        root->left=deleteNode(root->left,key);
    else if(key>root->roll)
        root->right=deleteNode(root->right,key);
    else{
        if(root->left==NULL) return root->right;
        else if(root->right==NULL) return root->left;

        struct Node* temp=minValue(root->right);
        root->roll=temp->roll;
        root->marks=temp->marks;
        root->right=deleteNode(root->right,temp->roll);
    }
    return root;
}

void inorder(struct Node* root){
    if(root!=NULL){
        inorder(root->left);
        printf("Roll=%d Marks=%d\n",root->roll,root->marks);
        inorder(root->right);
    }
}

void search(struct Node* root,int key){
    if(root==NULL){
        printf("Not Found\n");
        return;
    }
    if(key==root->roll)
        printf("Found: Roll=%d Marks=%d\n",root->roll,root->marks);
    else if(key<root->roll)
        search(root->left,key);
    else
        search(root->right,key);
}

int main(){
    struct Node* root=NULL;
    int ch,r,m;

    while(1){
        printf("\n1.Insert\n2.Display\n3.Search\n4.Delete\n5.Exit\n");
        scanf("%d",&ch);

        switch(ch){
            case 1:
                printf("Enter roll & marks: ");
                scanf("%d %d",&r,&m);
                root=insert(root,r,m);
                break;

            case 2:
                printf("\nRecords:\n");
                inorder(root);
                break;

            case 3:
                printf("Enter roll: ");
                scanf("%d",&r);
                search(root,r);
                break;

            case 4:
                printf("Enter roll to delete: ");
                scanf("%d",&r);
                root=deleteNode(root,r);
                break;

            case 5:
                exit(0);
        }
    }
}
