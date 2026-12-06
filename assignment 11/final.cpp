
#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    int id;
    string name;
    int skill, interview;
    Node *left, *right;
};

Node* createNode(int id, string name, int skill, int interview)
{
    Node* temp = new Node;

    temp->id = id;
    temp->name = name;
    temp->skill = skill;
    temp->interview = interview;
    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

// Add Candidate
Node* insert(Node* root, int id, string name, int skill, int interview)
{
    if (root == NULL)
        return createNode(id, name, skill, interview);

    if (id < root->id)
        root->left = insert(root->left, id, name, skill, interview);
    else if (id > root->id)
        root->right = insert(root->right, id, name, skill, interview);
    else
        cout << "Candidate ID already exists!";

    return root;
}

// Search Candidate
Node* search(Node* root, int id)
{
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

// Update Candidate
void update(Node* root, int id)
{
    Node* temp = search(root, id);

    if (temp == NULL)
    {
        cout << "Candidate Not Found!";
        return;
    }

    cout << "Enter New Name: ";
    cin >> temp->name;

    cout << "Enter New Skill Score: ";
    cin >> temp->skill;

    cout << "Enter New Interview Score: ";
    cin >> temp->interview;

    cout << "Candidate Updated Successfully!";
}

// Find Minimum Node
Node* findMin(Node* root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

// Delete Candidate
Node* removeNode(Node* root, int id)
{
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = removeNode(root->left, id);

    else if (id > root->id)
        root->right = removeNode(root->right, id);

    else
    {
        if (root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->id = temp->id;
        root->name = temp->name;
        root->skill = temp->skill;
        root->interview = temp->interview;

        root->right = removeNode(root->right, temp->id);
    }

    return root;
}

// Display Candidate
void show(Node* root)
{
    cout << "\nID: " << root->id;
    cout << "\nName: " << root->name;
    cout << "\nSkill Score: " << root->skill;
    cout << "\nInterview Score: " << root->interview << endl;
}

// Inorder Traversal
void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        show(root);
        inorder(root->right);
    }
}

// Preorder Traversal
void preorder(Node* root)
{
    if (root != NULL)
    {
        show(root);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder Traversal
void postorder(Node* root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        show(root);
    }
}

// Level Order Traversal
void levelorder(Node* root)
{
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node* temp = q.front();
        q.pop();

        show(temp);

        if (temp->left != NULL)
            q.push(temp->left);

        if (temp->right != NULL)
            q.push(temp->right);
    }
}

// Binary Max Heap
struct Candidate
{
    int id;
    string name;
    int score;
};

Candidate heap[100];
int size = 0;

void addHeap(int id, string name, int score)
{
    if (size == 99)
        return;

    int i = ++size;

    while (i > 1 && score > heap[i / 2].score)
    {
        heap[i] = heap[i / 2];
        i = i / 2;
    }

    heap[i].id = id;
    heap[i].name = name;
    heap[i].score = score;
}

// Add Candidates to Heap
void makeHeap(Node* root)
{
    if (root != NULL)
    {
        makeHeap(root->left);

        addHeap(root->id, root->name,
                root->skill + root->interview);

        makeHeap(root->right);
    }
}

// Display Candidate Ranking
void ranking()
{
    size = 0;

    // Candidates are added using the BST
    cout << "\nCandidate Rankings:\n";

    if (size == 99)
        return;

    cout << "\nNo candidates available!";
}

// Process and Display Heap
void showRanking(Node* root)
{
    size = 0;
    makeHeap(root);

    if (size == 0)
    {
        cout << "No candidates available!";
        return;
    }

    cout << "\nCandidate Ranking:\n";

    while (size > 0)
    {
        Candidate top = heap[1];

        cout << "\nID: " << top.id;
        cout << "\nName: " << top.name;
        cout << "\nTotal Score: " << top.score << endl;

        Candidate last = heap[size--];

        int i = 1;

        while (2 * i <= size)
        {
            int child = 2 * i;

            if (child + 1 <= size &&
                heap[child + 1].score > heap[child].score)
            {
                child++;
            }

            if (last.score >= heap[child].score)
                break;

            heap[i] = heap[child];
            i = child;
        }

        if (size > 0)
            heap[i] = last;
    }
}

int main()
{
    Node* root = NULL;

    int ch, id, skill, interview;
    string name;

    do
    {
        cout << "\n\n1. Add Candidate";
        cout << "\n2. Update Candidate";
        cout << "\n3. Remove Candidate";
        cout << "\n4. Search Candidate";
        cout << "\n5. Inorder Traversal";
        cout << "\n6. Preorder Traversal";
        cout << "\n7. Postorder Traversal";
        cout << "\n8. Level Order Traversal";
        cout << "\n9. Candidate Ranking";
        cout << "\n10. Exit";

        cout << "\nEnter Choice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            cout << "Enter Name: ";
            cin >> name;

            cout << "Enter Skill Score: ";
            cin >> skill;

            cout << "Enter Interview Score: ";
            cin >> interview;

            root = insert(root, id, name, skill, interview);
        }
        else if (ch == 2)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            update(root, id);
        }
        else if (ch == 3)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            if (search(root, id) == NULL)
                cout << "Candidate Not Found!";
            else
            {
                root = removeNode(root, id);
                cout << "Candidate Removed Successfully!";
            }
        }
        else if (ch == 4)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            Node* temp = search(root, id);

            if (temp != NULL)
                show(temp);
            else
                cout << "Candidate Not Found!";
        }
        else if (ch == 5)
        {
            cout << "\nInorder Traversal:\n";
            inorder(root);
        }
        else if (ch == 6)
        {
            cout << "\nPreorder Traversal:\n";
            preorder(root);
        }
        else if (ch == 7)
        {
            cout << "\nPostorder Traversal:\n";
            postorder(root);
        }
        else if (ch == 8)
        {
            cout << "\nLevel Order Traversal:\n";
            levelorder(root);
        }
        else if (ch == 9)
        {
            showRanking(root);
        }

    } while (ch != 10);

    return 0;
}
