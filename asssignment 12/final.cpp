
#include <iostream>
using namespace std;

struct Node
{
    int id;
    string name;
    int quantity;
    Node *left, *right;
};

Node* createNode(int id, string name, int qty)
{
    Node* temp = new Node;
    temp->id = id;
    temp->name = name;
    temp->quantity = qty;
    temp->left = temp->right = NULL;
    return temp;
}

Node* insert(Node* root, int id, string name, int qty)
{
    if (root == NULL)
        return createNode(id, name, qty);

    if (id < root->id)
        root->left = insert(root->left, id, name, qty);
    else if (id > root->id)
        root->right = insert(root->right, id, name, qty);

    return root;
}

void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->id << " " << root->name
             << " " << root->quantity << endl;
        inorder(root->right);
    }
}

void preorder(Node* root)
{
    if (root != NULL)
    {
        cout << root->id << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " ";
    }
}

Node* search(Node* root, int id)
{
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

int heap[100], size = 0;

void addRequest(int priority)
{
    int i = ++size;

    while (i > 1 && priority > heap[i / 2])
    {
        heap[i] = heap[i / 2];
        i = i / 2;
    }

    heap[i] = priority;
}

void showRequest()
{
    if (size == 0)
    {
        cout << "No restocking requests!";
        return;
    }

    cout << "Highest Priority: " << heap[1] << endl;
}

int main()
{
    Node* root = NULL;
    int ch, id, qty, priority;
    string name;

    do
    {
        cout << "\n1. Add Product";
        cout << "\n2. Display Products";
        cout << "\n3. Search Product";
        cout << "\n4. Tree Traversals";
        cout << "\n5. Add Restocking Request";
        cout << "\n6. Show Urgent Request";
        cout << "\n7. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Product Name: ";
            cin >> name;
            cout << "Enter Quantity: ";
            cin >> qty;

            root = insert(root, id, name, qty);
        }
        else if (ch == 2)
        {
            cout << "\nProduct List:\n";
            inorder(root);
        }
        else if (ch == 3)
        {
            cout << "Enter Product ID: ";
            cin >> id;

            Node* temp = search(root, id);

            if (temp != NULL)
                cout << "Product Found: " << temp->name;
            else
                cout << "Product Not Found";
        }
        else if (ch == 4)
        {
            cout << "\nInorder: ";
            inorder(root);

            cout << "\nPreorder: ";
            preorder(root);

            cout << "\nPostorder: ";
            postorder(root);
            cout << endl;
        }
        else if (ch == 5)
        {
            cout << "Enter Priority: ";
            cin >> priority;
            addRequest(priority);
            cout << "Request Added!";
        }
        else if (ch == 6)
        {
            showRequest();
        }

    } while (ch != 7);

    return 0;
}
