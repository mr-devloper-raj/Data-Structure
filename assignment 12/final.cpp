
#include <iostream>
using namespace std;

struct Node
{
    int id;
    string name;
    int qty;
    Node *left, *right;
};

Node* createNode(int id, string name, int qty)
{
    Node* temp = new Node;

    temp->id = id;
    temp->name = name;
    temp->qty = qty;
    temp->left = NULL;
    temp->right = NULL;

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
    else
        cout << "Product ID already exists!";

    return root;
}

void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);

        cout << "\nProduct ID: " << root->id;
        cout << "\nName: " << root->name;
        cout << "\nQuantity: " << root->qty << endl;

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

void search(Node* root, int id)
{
    if (root == NULL)
    {
        cout << "Product Not Found!";
        return;
    }

    if (root->id == id)
    {
        cout << "\nProduct Found!";
        cout << "\nName: " << root->name;
        cout << "\nQuantity: " << root->qty;
    }
    else if (id < root->id)
        search(root->left, id);
    else
        search(root->right, id);
}

int heap[100], size = 0;

void addRequest(int priority)
{
    if (size == 99)
    {
        cout << "Heap is full!";
        return;
    }

    int i = ++size;

    while (i > 1 && priority > heap[i / 2])
    {
        heap[i] = heap[i / 2];
        i = i / 2;
    }

    heap[i] = priority;

    cout << "Restocking Request Added!";
}

void processRequest()
{
    if (size == 0)
    {
        cout << "No Restocking Requests!";
        return;
    }

    cout << "\nHighest Priority Request: " << heap[1];

    int last = heap[size--];

    int i = 1;

    while (2 * i <= size)
    {
        int child = 2 * i;

        if (child + 1 <= size && heap[child + 1] > heap[child])
            child++;

        if (last >= heap[child])
            break;

        heap[i] = heap[child];
        i = child;
    }

    if (size > 0)
        heap[i] = last;
}

int main()
{
    Node* root = NULL;

    int ch, id, qty, priority;
    string name;

    do
    {
        cout << "\n\n1. Add Product";
        cout << "\n2. Display Products";
        cout << "\n3. Search Product";
        cout << "\n4. Inorder Traversal";
        cout << "\n5. Preorder Traversal";
        cout << "\n6. Postorder Traversal";
        cout << "\n7. Add Restocking Request";
        cout << "\n8. Process Urgent Request";
        cout << "\n9. Exit";

        cout << "\nEnter your choice: ";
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
            cout << "\nProduct Inventory:\n";
            inorder(root);
        }
        else if (ch == 3)
        {
            cout << "Enter Product ID: ";
            cin >> id;

            search(root, id);
        }
        else if (ch == 4)
        {
            cout << "Inorder: ";
            inorder(root);
        }
        else if (ch == 5)
        {
            cout << "Preorder: ";
            preorder(root);
        }
        else if (ch == 6)
        {
            cout << "Postorder: ";
            postorder(root);
        }
        else if (ch == 7)
        {
            cout << "Enter Request Priority: ";
            cin >> priority;

            addRequest(priority);
        }
        else if (ch == 8)
        {
            processRequest();
        }

    } while (ch != 9);

    return 0;
}
