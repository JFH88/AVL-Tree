#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int height;
} Node;

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int height(Node* n)
{
    if (n == NULL)
    {
    	return 0;
	}
    return n->height;
}

Node* newNode(int key)
{
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

Node* rightRotate(Node* top)
{
    Node* mid = top->left;
    Node* midRight = mid->right;

    mid->right = top;
    top->left = midRight;

    top->height = max(height(top->left), height(top->right)) + 1;
    mid->height = max(height(mid->left), height(mid->right)) + 1;

    return mid;
}

Node* leftRotate(Node* top)
{
    Node* mid = top->right;
    Node* midLeft = mid->left;

    mid->left = top;
    top->right = midLeft;

    top->height = max(height(top->left), height(top->right)) + 1;
    mid->height = max(height(mid->left), height(mid->right)) + 1;

    return mid;
}

int getBalance(Node* n)
{
    if (n == NULL)
    {
    	return 0;
	}
    return height(n->left) - height(n->right);
}

Node* insert(Node* node, int key)
{
    if (node == NULL)
    {
    	return newNode(key);
	}

    if (key < node->key)
    {
    	node->left = insert(node->left, key);
	}
    else if (key > node->key)
    {
    	node->right = insert(node->right, key);
	}
    else
    {
    	return node;
	}

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    // Right rotation
    if (balance > 1 && key < node->left->key)
    {
    	return rightRotate(node);
	}

    // Left rotation
    if (balance < -1 && key > node->right->key)
    {
    	return leftRotate(node);
	}

    // LR rotation
    if (balance > 1 && key > node->left->key)
	{
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL rotation
    if (balance < -1 && key < node->right->key)
	{
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

Node* minValueNode(Node* node)
{
    Node* current = node;
    while (current->left != NULL)
    {
    	current = current->left;
	}
    return current;
}

Node* deleteNode(Node* root, int key)
{
    if (root == NULL)
    {
    	return root;
	}

    if (key < root->key)
    {
    	root->left = deleteNode(root->left, key);
	}
    else if (key > root->key)
    {
    	root->right = deleteNode(root->right, key);
	}
    else
	{
        // Node dengan 1 anak atau tidak beranak
        if ((root->left == NULL) || (root->right == NULL))
		{
            Node* temp = root->left ? root->left : root->right;

            if (temp == NULL)
			{
                temp = root;
                root = NULL;
            }
			else
			{
				*root = *temp;
			}

            free(temp);
        }
		else
		{
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }

    if (root == NULL)
    {
    	return root;
	}

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    // Balancing tree
    
    // right rotation
    if (balance > 1 && getBalance(root->left) >= 0)
    {
    	return rightRotate(root);
	}

	// LR rotation
    if (balance > 1 && getBalance(root->left) < 0)
	{
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

	// left rotation
    if (balance < -1 && getBalance(root->right) <= 0)
    {
    	return leftRotate(root);
	}

	// RL rotation
    if (balance < -1 && getBalance(root->right) > 0)
	{
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inOrder(Node* root)
{
    if (root != NULL)
	{
        inOrder(root->left);
        printf("%d ", root->key);
        inOrder(root->right);
    }
}

void printMenu()
{
	printf("AVL Tree\n");
	printf("======================\n");
	printf("1. Insert\n");
	printf("2. Delete\n");
	printf("3. Read\n");
	printf("4. Exit\n");
	printf("======================\n");
	printf(">> ");
}

int main()
{
    Node* root = NULL;
    int choice, key;

    while (choice != 4)
	{
    	system("cls");
        printMenu();
        scanf("%d", &choice);

        switch (choice)
		{
	        case 1:
	            printf("Enter key to insert: ");
	            scanf("%d", &key);
	            root = insert(root, key);
	            break;
	        case 2:
	            printf("Enter key to delete: ");
	            scanf("%d", &key);
	            root = deleteNode(root, key);
	            break;
	        case 3:
	            printf("In-order Traversal: ");
	            inOrder(root);
	            printf("\n");
	            break;
	        case 4:
	            printf("Thank you for using this program\n");
	            break;
	        default:
	            printf("Please enter number between 1 and 4\n");
        }
        
        printf("Press any key to continue\n");
        getch();
    }

    return 0;
}
