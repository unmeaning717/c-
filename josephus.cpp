#include <iostream>
#include <vector>

using namespace std;

// 单循环链表结点
struct Node {
    int id;
    Node* next;
    Node(int x) : id(x), next(NULL) {}
};

// 创建 1~n 的不带头结点单循环链表，返回尾指针
Node* createCircle(int n) {
    if (n <= 0) return NULL;

    Node* head = new Node(1);
    Node* tail = head;

    for (int i = 2; i <= n; ++i) {
        tail->next = new Node(i);
        tail = tail->next;
    }
    tail->next = head;
    return tail;
}

// 释放循环链表（已知尾指针）
void destroyCircle(Node* tail) {
    if (tail == NULL) return;

    Node* head = tail->next;
    tail->next = NULL;  // 断环，转为单链表

    Node* p = head;
    while (p != NULL) {
        Node* nxt = p->next;
        delete p;
        p = nxt;
    }
}

// Josephus：n 个人，从第 s 个人开始报数，报到 m 的人出列
vector<int> josephus(int n, int s, int m) {
    vector<int> order;
    if (n <= 0 || s <= 0 || m <= 0 || s > n) return order;

    Node* tail = createCircle(n);
    Node* prev = tail;
    Node* cur = tail->next; // 从 1 号开始

    // 找到第 s 个人：让 cur 指向第 s 个人，prev 指向其前驱
    for (int i = 1; i < s; ++i) {
        prev = cur;
        cur = cur->next;
    }

    int remain = n;
    while (remain > 0) {
        // 报数到 m：当前人报 1，所以前进 m-1 次
        for (int i = 1; i < m; ++i) {
            prev = cur;
            cur = cur->next;
        }

        // cur 出列
        order.push_back(cur->id);

        if (remain == 1) {
            delete cur;
            cur = NULL;
            prev = NULL;
            --remain;
            break;
        }

        prev->next = cur->next;

        // 维护 tail
        if (cur == tail) {
            tail = prev;
        }

        Node* toDelete = cur;
        cur = cur->next;
        delete toDelete;

        --remain;
    }

    return order;
}

int main() {
    cout << "================ Josephus 单循环链表实现 ================\n";
    cout << "请输入 n(人数) s(起始位置) m(报数上限)，例如: 7 3 4\n";
    cout << "输入: ";

    int n, s, m;
    if (!(cin >> n >> s >> m)) {
        cout << "输入格式错误，请输入 3 个正整数。\n";
        return 0;
    }

    vector<int> ans = josephus(n, s, m);
    if (ans.empty()) {
        cout << "参数无效。要求: n>0, 1<=s<=n, m>0。\n";
        return 0;
    }

    cout << "出列顺序: ";
    for (size_t i = 0; i < ans.size(); ++i) {
        cout << ans[i];
        if (i + 1 < ans.size()) cout << " -> ";
    }
    cout << "\n";

    cout << "最后出列(即幸存者编号): " << ans.back() << "\n";
    cout << "=========================================================\n";

    return 0;
}
