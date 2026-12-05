#include &lt;iostream&gt;
#include &lt;string&gt;
#include &lt;queue&gt;
#include &lt;vector&gt;

using namespace std;

struct File {


string name;
int priority;

File(string n, int p = 0) {

  
  name = n;
priority = p;
}
};
class BST {
struct Node {
File data;
Node *left, *right;
Node(string name) : data(name) {
left = right = NULL;

}
};
Node* root;
Node* insert(Node* root, string name) {
if (root == NULL)
return new Node(name);
if (name &lt; root-&gt;data.name)
root-&gt;left = insert(root-&gt;left, name);
else if (name &gt; root-&gt;data.name)
root-&gt;right = insert(root-&gt;right, name);
return root;
}


bool search(Node* root, string name) {
if (root == NULL)
return false;

  if (root-&gt;data.name == name)

  
return true;

  
  if (name &lt; root-&gt;data.name)
return search(root-&gt;left, name);
return search(root-&gt;right, name);
}


Node* findMin(Node* root) {
while (root &amp;&amp; root-&gt;left)

  root = root-&gt;left;
return root;

}
Node* deleteNode(Node* root, string name) {
if (root == NULL)
return root;
if (name &lt; root-&gt;data.name)
root-&gt;left = deleteNode(root-&gt;left, name);

  else if (name &gt; root-&gt;data.name)
root-&gt;right = deleteNode(root-&gt;right, name);
else {
if (root-&gt;left == NULL) {
Node* temp = root-&gt;right;
delete root;
return temp;
}
else if (root-&gt;right == NULL) {
Node* temp = root-&gt;left;
delete root;
return temp;
}
Node* temp = findMin(root-&gt;right);
root-&gt;data = temp-&gt;data;
root-&gt;right = deleteNode(root-&gt;right, temp-&gt;data.name);
}

return root;
}
void inorder(Node* root) {
if (root == NULL) return;
inorder(root-&gt;left);
cout &lt;&lt; root-&gt;data.name &lt;&lt; &quot; &quot;;
inorder(root-&gt;right);
}
public:
BST() {
root = NULL;
}
void insertFile(string name) {
root = insert(root, name);
cout &lt;&lt; &quot;File inserted successfully!\n&quot;;
}
void searchFile(string name) {
if (search(root, name))
cout &lt;&lt; &quot;File found: &quot; &lt;&lt; name &lt;&lt; endl;
else
cout &lt;&lt; &quot;File not found!\n&quot;;
}
void deleteFile(string name) {
if (!search(root, name)) {
cout &lt;&lt; &quot;File not found!\n&quot;;
return;
}
root = deleteNode(root, name);
cout &lt;&lt; &quot;File deleted successfully!\n&quot;;
}
void displayFiles() {
if (root == NULL) {
cout &lt;&lt; &quot;No files available.\n&quot;;
return;
}
cout &lt;&lt; &quot;Files (Inorder Traversal): &quot;;
inorder(root);
cout &lt;&lt; endl;
}
};

class Directory {
struct Node {
string name;
vector&lt;Node*&gt; children;
Node(string n) {
name = n;
}
};
Node* root;

Node* findFolder(Node* node, string name) {
if (node == NULL)
return NULL;
if (node-&gt;name == name)
return node;
for (Node* child : node-&gt;children) {
Node* result = findFolder(child, name);
if (result != NULL)
return result;
}
return NULL;
}
void preorder(Node* node) {
if (!node) return;
cout &lt;&lt; node-&gt;name &lt;&lt; &quot; &quot;;
for (Node* child : node-&gt;children)
preorder(child);
}
void postorder(Node* node) {
if (!node) return;
for (Node* child : node-&gt;children)
postorder(child);
cout &lt;&lt; node-&gt;name &lt;&lt; &quot; &quot;;
}
public:
Directory() {
root = new Node(&quot;Root&quot;);
}
void createFolder(string parent, string name) {
Node* p = findFolder(root, parent);
if (p == NULL) {
cout &lt;&lt; &quot;Parent folder not found!\n&quot;;
return;
}
if (findFolder(root, name) != NULL) {
cout &lt;&lt; &quot;Folder already exists!\n&quot;;
return;
}
p-&gt;children.push_back(new Node(name));
cout &lt;&lt; &quot;Folder created successfully!\n&quot;;
}
void deleteFolder(string name) {
if (root-&gt;name == name) {
cout &lt;&lt; &quot;Root folder cannot be deleted!\n&quot;;
return;
}
queue&lt;Node*&gt; q;
q.push(root);

while (!q.empty()) {
Node* current = q.front();
q.pop();
for (int i = 0; i &lt; current-&gt;children.size(); i++) {
if (current-&gt;children[i]-&gt;name == name) {
delete current-&gt;children[i];
current-&gt;children.erase(
current-&gt;children.begin() + i
);
cout &lt;&lt; &quot;Folder deleted successfully!\n&quot;;
return;
}
q.push(current-&gt;children[i]);
}
}
cout &lt;&lt; &quot;Folder not found!\n&quot;;
}
void searchFolder(string name) {
if (findFolder(root, name))
cout &lt;&lt; &quot;Folder found: &quot; &lt;&lt; name &lt;&lt; endl;
else
cout &lt;&lt; &quot;Folder not found!\n&quot;;
}
void preorderDisplay() {
cout &lt;&lt; &quot;Preorder: &quot;;
preorder(root);
cout &lt;&lt; endl;
}
void inorderDisplay() {
cout &lt;&lt; &quot;Inorder: &quot;;
cout &lt;&lt; root-&gt;name &lt;&lt; &quot; &quot;;
for (Node* child : root-&gt;children)
preorder(child);
cout &lt;&lt; endl;
}
void postorderDisplay() {
cout &lt;&lt; &quot;Postorder: &quot;;
postorder(root);
cout &lt;&lt; endl;
}
void levelOrderDisplay() {
queue&lt;Node*&gt; q;
q.push(root);
cout &lt;&lt; &quot;Level Order: &quot;;
while (!q.empty()) {
Node* current = q.front();
q.pop();
cout &lt;&lt; current-&gt;name &lt;&lt; &quot; &quot;;

for (Node* child : current-&gt;children)
q.push(child);
}
cout &lt;&lt; endl;
}
};

class MaxHeap {
vector&lt;File&gt; heap;
void heapifyUp(int i) {
while (i &gt; 0) {
int parent = (i - 1) / 2;
if (heap[parent].priority &gt;= heap[i].priority)
break;
swap(heap[parent], heap[i]);
i = parent;
}
}
void heapifyDown(int i) {
int n = heap.size();
while (true) {
int largest = i;
int left = 2 * i + 1;
int right = 2 * i + 2;
if (left &lt; n &amp;&amp;
heap[left].priority &gt; heap[largest].priority)
largest = left;
if (right &lt; n &amp;&amp;
heap[right].priority &gt; heap[largest].priority)
largest = right;
if (largest == i)
break;
swap(heap[i], heap[largest]);
i = largest;
}
}
public:
void insertTask(string name, int priority) {
heap.push_back(File(name, priority));
heapifyUp(heap.size() - 1);
cout &lt;&lt; &quot;Task added successfully!\n&quot;;
}
void executeTask() {
if (heap.empty()) {
cout &lt;&lt; &quot;No pending tasks!\n&quot;;
return;
}
cout &lt;&lt; &quot;Executing highest priority task: &quot;
&lt;&lt; heap[0].name

&lt;&lt; &quot; (Priority: &quot; &lt;&lt; heap[0].priority &lt;&lt; &quot;)\n&quot;;
heap[0] = heap.back();
heap.pop_back();
if (!heap.empty())
heapifyDown(0);
}
void displayTasks() {
if (heap.empty()) {
cout &lt;&lt; &quot;No tasks available.\n&quot;;
return;
}
cout &lt;&lt; &quot;Priority Tasks:\n&quot;;
for (auto task : heap) {
cout &lt;&lt; task.name
&lt;&lt; &quot; - Priority: &quot;
&lt;&lt; task.priority &lt;&lt; endl;
}
}
};

int main() {
Directory directory;
BST files;
MaxHeap tasks;
int choice;
string name, parent;
int priority;
do {
cout &lt;&lt; &quot;\n===== SMART FILE AND FOLDER MANAGEMENT SYSTEM =====\n&quot;;
cout &lt;&lt; &quot;1. Create Folder\n&quot;;
cout &lt;&lt; &quot;2. Delete Folder\n&quot;;
cout &lt;&lt; &quot;3. Search Folder\n&quot;;
cout &lt;&lt; &quot;4. Create File\n&quot;;
cout &lt;&lt; &quot;5. Delete File\n&quot;;
cout &lt;&lt; &quot;6. Search File\n&quot;;
cout &lt;&lt; &quot;7. Display Files\n&quot;;
cout &lt;&lt; &quot;8. Preorder Traversal\n&quot;;
cout &lt;&lt; &quot;9. Inorder Traversal\n&quot;;
cout &lt;&lt; &quot;10. Postorder Traversal\n&quot;;
cout &lt;&lt; &quot;11. Level Order Traversal\n&quot;;
cout &lt;&lt; &quot;12. Add Priority Task\n&quot;;
cout &lt;&lt; &quot;13. Execute Priority Task\n&quot;;
cout &lt;&lt; &quot;14. Display Priority Tasks\n&quot;;
cout &lt;&lt; &quot;0. Exit\n&quot;;
cout &lt;&lt; &quot;\nEnter your choice: &quot;;
cin &gt;&gt; choice;
switch (choice) {
case 1:
cout &lt;&lt; &quot;Enter parent folder name: &quot;;
cin &gt;&gt; parent;
cout &lt;&lt; &quot;Enter new folder name: &quot;;
cin &gt;&gt; name;

directory.createFolder(parent, name);
break;
case 2:
cout &lt;&lt; &quot;Enter folder name to delete: &quot;;
cin &gt;&gt; name;
directory.deleteFolder(name);
break;
case 3:
cout &lt;&lt; &quot;Enter folder name to search: &quot;;
cin &gt;&gt; name;
directory.searchFolder(name);
break;
case 4:
cout &lt;&lt; &quot;Enter file name: &quot;;
cin &gt;&gt; name;
files.insertFile(name);
break;
case 5:
cout &lt;&lt; &quot;Enter file name to delete: &quot;;
cin &gt;&gt; name;
files.deleteFile(name);
break;
case 6:
cout &lt;&lt; &quot;Enter file name to search: &quot;;
cin &gt;&gt; name;
files.searchFile(name);
break;
case 7:
files.displayFiles();
break;
case 8:
directory.preorderDisplay();
break;
case 9:
directory.inorderDisplay();
break;
case 10:
directory.postorderDisplay();
break;
case 11:
directory.levelOrderDisplay();
break;
case 12:
cout &lt;&lt; &quot;Enter task/file name: &quot;;
cin &gt;&gt; name;
cout &lt;&lt; &quot;Enter priority: &quot;;

cin &gt;&gt; priority;
tasks.insertTask(name, priority);
break;
case 13:
tasks.executeTask();
break;
case 14:
tasks.displayTasks();
break;
case 0:
cout &lt;&lt; &quot;Exiting Smart File Management System...\n&quot;;
break;
default:
cout &lt;&lt; &quot;Invalid choice! Try again.\n&quot;;
}
} while (choice != 0);
return 0;
}
