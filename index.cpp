#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>
#include <set>
#include <unordered_map>

using namespace std;

struct TopicInfo{
    string definition;              // Is topic ki definition yahan store hoti hai (DSA topic ka meaning)
    string codeExample;             // Is topic ka code example yahan rakha jata hai
    string timecomplexity;          // Is topic ki time complexity yahan likhi jati hai (jaise O(n), O(log n))
    string spaceComplexity;         // Is topic ki space complexity yahan store hoti hai
    vector<string> relatedTopics;   // Is topic se related doosray topics ki list yahan hoti hai
};


unordered_map<string,TopicInfo> knowledgeMaps; // a hashmap that hold the key and the value as a struct named TopicName so it can hold all the topic value in proper way

class TreeNode {
public:
    string topicName;      // Ye variable topic ka naam store karta hai (jaise "array", "stack")
    TreeNode* left;        // Left child ka pointer, left side wala node point karta hai
    TreeNode* right;       // Right child ka pointer, right side wala node point karta hai
    
    TreeNode(string topic) { // Constructor: jab naya TreeNode banega ye function chalega
        topicName = topic;   // Constructor ko milne wala topic, topicName mein store ho raha hai
        left = nullptr;      // Shuru mein left child null hota hai (koi node connected nahi)
        right = nullptr;     // Shuru mein right child bhi null hota hai
    }
};


class BinarySearchTree {

private:
    TreeNode* root;
    
    // Helper function to insert a node
    TreeNode* insertNode(TreeNode* node, string topic) {
        
        if (node == nullptr) { // Agar current node null hai to yahan naya node create karo
            return new TreeNode(topic); // Naya TreeNode banao aur uska address return kar do
        }
        
        // Ab topic ko current node ke topicName ke sath alphabetically compare karo
        if (topic < node->topicName) { // Agar naya topic chhota hai to left side mein insert karo
            node->left = insertNode(node->left, topic); // Left child ke liye recursively insert call karo
        } 
        else if (topic > node->topicName) { // Agar naya topic bara hai to right side mein insert karo
            node->right = insertNode(node->right, topic); // Right child ke liye recursively insert call karo
        }
        // Agar topic aur node->topicName equal hain to kuch nahi karo (duplicate allow nahi)

        return node; // Current node ka address wapas return karo taake tree properly link ho jaye
    }

    
    void findWithKeywordHelper(TreeNode* node , const string& keyword, vector<string>& results)
    {
        if(node == nullptr) return; // Agar current node null hai to yahan kuch nahi, wapas chale jao

        if(node->topicName.find(keyword) != string::npos) // Check karo ke keyword topicName ke andar mojood hai ya nahi
        {
            results.push_back(node->topicName); // Agar keyword mil jaye to is topic ko results vector mein daal do
        }

        findWithKeywordHelper(node->left, keyword, results); // Left child (left subtree) mein recursively search karo

        findWithKeywordHelper(node->right, keyword, results); // Right child (right subtree) mein recursively search karo
    }


    
public:
    BinarySearchTree() {                 // Constructor: jab BST ka object banega ye chalega
        root = nullptr;                  // Shuru mein tree khali hota hai, is liye root null set kiya
    }

    // Insert a topic into BST
    void insert(string topic) {          // Ye function BST mein naya topic insert karta hai
        root = insertNode(root, topic);  // Root se insertion start hoti hai aur updated root wapas milta hai
    }

    vector<string> findWithKeyword(const string& keyword) // Ye function keyword ke mutabiq topics dhoondta hai
    {
        vector<string> results;          // Ek empty vector banaya jisme matching topics store honge
        findWithKeywordHelper(root,keyword,results); // Root se poore tree mein search start karo
        return results;                  // Jo matching topics mile hain unko wapas return kar do
    }
};

int main() {

     BinarySearchTree bst;

    // ===== Insert ALL DSA Topics into BST =====
    bst.insert("array");
    bst.insert("linked list");
    bst.insert("stack");
    bst.insert("queue");
    bst.insert("binary search");
    bst.insert("linear search");
    bst.insert("binary search tree");
    bst.insert("heap");
    bst.insert("hashing");
    bst.insert("graph");
    bst.insert("bfs");
    bst.insert("dfs");
    bst.insert("sorting");
    bst.insert("merge sort");
    bst.insert("quick sort");
    bst.insert("recursion");
    bst.insert("dynamic programming");

    // ===================== ARRAY =====================
    TopicInfo array;
    array.definition = "Array is a collection of elements stored at contiguous memory locations.";
    array.codeExample =
        "int arr[5] = {1, 2, 3, 4, 5};";
    array.timecomplexity = "O(1) access";
    array.spaceComplexity = "O(n)";
    array.relatedTopics = {"binary search", "linear search"};
    knowledgeMaps["array"] = array;

    // ===================== LINKED LIST =====================
    TopicInfo linkedList;
    linkedList.definition = "Linked List is a linear data structure where elements are connected using pointers.";
    linkedList.codeExample =
        "struct Node {\n"
        "  int data;\n"
        "  Node* next;\n"
        "};";
    linkedList.timecomplexity = "O(n) traversal";
    linkedList.spaceComplexity = "O(n)";
    linkedList.relatedTopics = {"stack", "queue"};
    knowledgeMaps["linked list"] = linkedList;

    // ===================== STACK =====================
    TopicInfo stack;
    stack.definition = "Stack is a linear data structure that follows LIFO principle.";
    stack.codeExample =
        "stack<int> s;\n"
        "s.push(10);\n"
        "s.pop();";
    stack.timecomplexity = "O(1)";
    stack.spaceComplexity = "O(n)";
    stack.relatedTopics = {"linked list", "recursion"};
    knowledgeMaps["stack"] = stack;

    // ===================== QUEUE =====================
    TopicInfo queue;
    queue.definition = "Queue is a linear data structure that follows FIFO principle.";
    queue.codeExample =
        "queue<int> q;\n"
        "q.push(10);\n"
        "q.pop();";
    queue.timecomplexity = "O(1)";
    queue.spaceComplexity = "O(n)";
    queue.relatedTopics = {"linked list", "bfs"};
    knowledgeMaps["queue"] = queue;

    // ===================== BINARY SEARCH =====================
    TopicInfo binarySearch;
    binarySearch.definition =
        "Binary Search is an efficient algorithm to find an element in a sorted array by dividing the search space in half.";
    binarySearch.codeExample =
        "int binarySearch(int arr[], int n, int key) {\n"
        "  int low = 0, high = n - 1;\n"
        "  while (low <= high) {\n"
        "    int mid = (low + high) / 2;\n"
        "    if (arr[mid] == key) return mid;\n"
        "    else if (arr[mid] < key) low = mid + 1;\n"
        "    else high = mid - 1;\n"
        "  }\n"
        "  return -1;\n"
        "}";
    binarySearch.timecomplexity = "O(log n)";
    binarySearch.spaceComplexity = "O(1)";
    binarySearch.relatedTopics = {"array", "divide and conquer"};
    knowledgeMaps["binary search"] = binarySearch;

    // ===================== LINEAR SEARCH =====================
    TopicInfo linearSearch;
    linearSearch.definition = "Linear Search checks each element one by one.";
    linearSearch.codeExample =
        "for(int i=0;i<n;i++) if(arr[i]==key) return i;";
    linearSearch.timecomplexity = "O(n)";
    linearSearch.spaceComplexity = "O(1)";
    linearSearch.relatedTopics = {"array"};
    knowledgeMaps["linear search"] = linearSearch;

    // ===================== BST =====================
    TopicInfo bstInfo;
    bstInfo.definition = "Binary Search Tree is a binary tree where left child < root < right child.";
    bstInfo.codeExample =
        "struct Node {\n"
        "  int data;\n"
        "  Node* left;\n"
        "  Node* right;\n"
        "};";
    bstInfo.timecomplexity = "O(log n) average";
    bstInfo.spaceComplexity = "O(n)";
    bstInfo.relatedTopics = {"tree", "recursion"};
    knowledgeMaps["binary search tree"] = bstInfo;

    // ===================== HEAP =====================
    TopicInfo heap;
    heap.definition = "Heap is a complete binary tree used to implement priority queues.";
    heap.codeExample =
        "priority_queue<int> pq;";
    heap.timecomplexity = "O(log n)";
    heap.spaceComplexity = "O(n)";
    heap.relatedTopics = {"tree"};
    knowledgeMaps["heap"] = heap;

    // ===================== HASHING =====================
    TopicInfo hashing;
    hashing.definition = "Hashing maps data to an index using a hash function.";
    hashing.codeExample =
        "unordered_map<int,int> mp;";
    hashing.timecomplexity = "O(1) average";
    hashing.spaceComplexity = "O(n)";
    hashing.relatedTopics = {"array"};
    knowledgeMaps["hashing"] = hashing;

    // ===================== GRAPH =====================
    TopicInfo graph;
    graph.definition = "Graph is a non-linear data structure consisting of nodes and edges.";
    graph.codeExample =
        "vector<int> adj[100];";
    graph.timecomplexity = "Depends on traversal";
    graph.spaceComplexity = "O(V + E)";
    graph.relatedTopics = {"bfs", "dfs"};
    knowledgeMaps["graph"] = graph;

    // ===================== BFS =====================
    TopicInfo bfs;
    bfs.definition = "Breadth First Search explores nodes level by level.";
    bfs.codeExample =
        "queue<int> q;\n"
        "q.push(start);";
    bfs.timecomplexity = "O(V + E)";
    bfs.spaceComplexity = "O(V)";
    bfs.relatedTopics = {"graph", "queue"};
    knowledgeMaps["bfs"] = bfs;

    // ===================== DFS =====================
    TopicInfo dfs;
    dfs.definition = "Depth First Search explores as deep as possible first.";
    dfs.codeExample =
        "void dfs(int node) { dfs(child); }";
    dfs.timecomplexity = "O(V + E)";
    dfs.spaceComplexity = "O(V)";
    dfs.relatedTopics = {"graph", "recursion"};
    knowledgeMaps["dfs"] = dfs;

    // ===================== SORTING =====================
    TopicInfo sorting;
    sorting.definition = "Sorting arranges elements in a specific order.";
    sorting.codeExample =
        "sort(arr, arr+n);";
    sorting.timecomplexity = "Depends on algorithm";
    sorting.spaceComplexity = "Depends on algorithm";
    sorting.relatedTopics = {"array"};
    knowledgeMaps["sorting"] = sorting;

    // ===================== MERGE SORT =====================
    TopicInfo mergeSort;
    mergeSort.definition = "Merge Sort is a divide and conquer sorting algorithm.";
    mergeSort.codeExample =
        "mergeSort(arr, l, r);";
    mergeSort.timecomplexity = "O(n log n)";
    mergeSort.spaceComplexity = "O(n)";
    mergeSort.relatedTopics = {"sorting"};
    knowledgeMaps["merge sort"] = mergeSort;

    // ===================== QUICK SORT =====================
    TopicInfo quickSort;
    quickSort.definition = "Quick Sort selects a pivot and partitions the array.";
    quickSort.codeExample =
        "quickSort(arr, low, high);";
    quickSort.timecomplexity = "O(n log n) average";
    quickSort.spaceComplexity = "O(log n)";
    quickSort.relatedTopics = {"sorting"};
    knowledgeMaps["quick sort"] = quickSort;

    // ===================== RECURSION =====================
    TopicInfo recursion;
    recursion.definition = "Recursion is when a function calls itself.";
    recursion.codeExample =
        "factorial(n) = n * factorial(n-1);";
    recursion.timecomplexity = "Depends";
    recursion.spaceComplexity = "O(n)";
    recursion.relatedTopics = {"stack"};
    knowledgeMaps["recursion"] = recursion;

    // ===================== DYNAMIC PROGRAMMING =====================
    TopicInfo dp;
    dp.definition = "Dynamic Programming optimizes recursion by storing results.";
    dp.codeExample =
        "dp[n] = dp[n-1] + dp[n-2];";
    dp.timecomplexity = "Optimized";
    dp.spaceComplexity = "O(n)";
    dp.relatedTopics = {"recursion"};
    knowledgeMaps["dynamic programming"] = dp;



    string userInput;

    cout << "🤖 Chatbot: Hello! I am your chatbot. Type 'exit' to quit.\n\n";

    while (true) {
        cout << "You: ";
        getline(cin, userInput);

        if (userInput == "exit" || userInput == "quit") {
            cout << "🤖 Chatbot: Goodbye! Have a great day!\n";
            break;
        }
        transform(userInput.begin(), userInput.end(), userInput.begin(), ::tolower); 
        // User ke input ke har character ko lowercase mein convert kar raha hai (A → a)

        userInput.erase(
            remove_if(userInput.begin(), userInput.end(), ::ispunct),
            userInput.end()
        ); 
        // User input se tamam punctuation hata raha hai (.,?! etc)

        stringstream ss(userInput); 
        // User input string ko stringstream mein convert kiya taake words alag alag nikaal saken

        string word; 
        // Ek string variable banaya jisme ek ek word temporarily store hoga

        vector<string> tokens; 
        // Ek vector banaya jisme saare words (tokens) store honge

        while (ss >> word) { 
            // Jab tak stringstream se ek ek word milta rahe
            tokens.push_back(word); 
            // Har word ko tokens vector mein add karte jao
        }


        set<string> stopWords = {
            "a", "an", "the",
            "is", "am", "are", "was", "were", "be", "been", "being",
            "to", "of", "and", "or", "in", "on", "at", "for", "from",
            "by", "with", "about", "as", "into", "like", "through", "after",
            "over", "between", "out", "against", "during", "without",
            "before", "under", "around", "among",
            "what", "which", "who", "whom",
            "this", "that", "these", "those",
            "do", "does", "did", "doing",
            "how", "where", "when", "why",
            "i", "you", "he", "she", "it", "we", "they",
            "my", "your", "his", "her", "their", "our",
            "me", "them", "us"
        };

        set<string> keywords;

        
        // cout << "\n🤖 Chatbot: Cleaned & Tokenized words (without stopwords):\n";
        for (auto &token : tokens) {
            if (stopWords.find(token) == stopWords.end()) { // token is NOT a stop word
                // cout << " - " << token << endl;
                keywords.insert(token);
            }
        }

        string resolvedKeyword = "";

        for(auto &key :keywords){
            vector<string> matches = bst.findWithKeyword(key);
            if(!matches.empty())
            {
                resolvedKeyword = matches[0];
                cout<<"matches debugging \n";
                cout<<matches[0];
                break;
            }
        }

        cout << "DEBUG: Resolved Topic = [" << resolvedKeyword << "]\n";

        if (resolvedKeyword == "") {
            cout << "🤖 Chatbot: Sorry, I couldn't find that topic.\n";
            continue;
        }


        if (knowledgeMaps.find(resolvedKeyword) != knowledgeMaps.end()) {
            TopicInfo info = knowledgeMaps[resolvedKeyword];

            cout << "\n🤖 Chatbot Answer:\n\n\n";
            cout << "Definition: " << info.definition << endl;
            cout << "codeExample: " << info.codeExample << endl;
            cout << "Time Complexity: " << info.timecomplexity  << endl;
            cout << "Space Complexity: " << info.spaceComplexity << endl;

            cout << "Related Topics: ";
            for (const auto& t : info.relatedTopics) {
                cout << t << " ";
            }
            cout << endl;
        }



        cout << endl;
    }

    return 0;
}
