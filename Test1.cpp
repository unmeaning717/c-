#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

// 文具分类信息结构（顺序表元素）
struct Type {
    int TypeNumber;          // 文具类别号
    char TypeName[20];       // 文具类别名
};

// 文具分类顺序表
struct SqList {
    Type elem[100];
    int length;
};

// 文具信息结构（链表数据域）
struct StockType {
    int TypeNumber;          // 文具类别号
    char StockName[20];      // 文具名称
    int amount;              // 文具数量
};

// 文具信息链表节点
struct Lnode {
    StockType data;
    Lnode* next;
};

typedef Lnode* Linklist;

// ======================== 工具函数 ========================
int findTypeIndex(const SqList& L, int typeNo) {
    for (int i = 0; i < L.length; ++i) {
        if (L.elem[i].TypeNumber == typeNo) return i;
    }
    return -1;
}

void printTypeTable(const SqList& L) {
    cout << "\n--- 文具分类信息 ---\n";
    cout << left << setw(12) << "类别号" << setw(20) << "类别名" << '\n';
    for (int i = 0; i < L.length; ++i) {
        cout << left << setw(12) << L.elem[i].TypeNumber
             << setw(20) << L.elem[i].TypeName << '\n';
    }
}

// ======================== 核心功能 ========================

// 创建文具分类顺序表（初始化）
int CreatTypeList(SqList& L) {
    L.length = 3;

    L.elem[0].TypeNumber = 1;
    strcpy(L.elem[0].TypeName, "文具");

    L.elem[1].TypeNumber = 2;
    strcpy(L.elem[1].TypeName, "纸张");

    L.elem[2].TypeNumber = 3;
    strcpy(L.elem[2].TypeName, "工具");

    return 1;
}

// 尾插法建立文具信息链表（初始化）
void CreatList_R(Linklist& h) {
    h = new Lnode;  // 头结点
    h->next = NULL;

    Lnode* r = h;

    StockType initData[3] = {
        {1, "钢笔", 400},
        {2, "日记本", 2000},
        {3, "计算器", 50}
    };

    for (int i = 0; i < 3; ++i) {
        Lnode* p = new Lnode;
        p->data = initData[i];
        p->next = NULL;
        r->next = p;
        r = p;
    }
}

// 按类别号排序（链表冒泡排序，交换数据域）
int SortStock(Linklist& h) {
    if (h == NULL || h->next == NULL) return 0;

    bool swapped;
    do {
        swapped = false;
        Lnode* p = h->next;
        while (p != NULL && p->next != NULL) {
            if (p->data.TypeNumber > p->next->data.TypeNumber) {
                StockType temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                swapped = true;
            }
            p = p->next;
        }
    } while (swapped);

    return 1;
}

// 文具入库：存在则加数量，不存在则尾插
int AddStock(Linklist& h, const SqList& L) {
    StockType in;
    cout << "请输入入库信息(类别号 名称 数量): ";
    cin >> in.TypeNumber >> in.StockName >> in.amount;

    if (in.amount <= 0) {
        cout << "数量必须大于0。\n";
        return 0;
    }

    if (findTypeIndex(L, in.TypeNumber) == -1) {
        cout << "该类别号不存在，请先添加类别。\n";
        return 0;
    }

    Lnode* p = h->next;
    while (p != NULL) {
        if (strcmp(p->data.StockName, in.StockName) == 0) {
            p->data.amount += in.amount;
            cout << "入库成功：已存在该文具，数量更新为 " << p->data.amount << "\n";
            return 1;
        }
        p = p->next;
    }

    Lnode* node = new Lnode;
    node->data = in;
    node->next = NULL;

    Lnode* r = h;
    while (r->next != NULL) r = r->next;
    r->next = node;

    cout << "入库成功：已新增文具记录。\n";
    return 1;
}

// 文具出库：数量不足则删节点，否则减数量
int RemoveStock(Linklist& h) {
    char name[20];
    int outAmount;

    cout << "请输入出库信息(名称 数量): ";
    cin >> name >> outAmount;

    if (outAmount <= 0) {
        cout << "数量必须大于0。\n";
        return 0;
    }

    Lnode* pre = h;
    Lnode* p = h->next;

    while (p != NULL) {
        if (strcmp(p->data.StockName, name) == 0) {
            if (outAmount >= p->data.amount) {
                pre->next = p->next;
                delete p;
                cout << "出库数量大于等于库存，该文具记录已删除。\n";
            } else {
                p->data.amount -= outAmount;
                cout << "出库成功，剩余库存: " << p->data.amount << "\n";
            }
            return 1;
        }
        pre = p;
        p = p->next;
    }

    cout << "未找到该文具。\n";
    return 0;
}

// 根据类别号查询文具信息
void QueryStock(Linklist h, const SqList& L) {
    int typeNo;
    cout << "请输入要查询的类别号: ";
    cin >> typeNo;

    int idx = findTypeIndex(L, typeNo);
    if (idx == -1) {
        cout << "类别号不存在。\n";
        return;
    }

    cout << "\n类别[" << typeNo << "] " << L.elem[idx].TypeName << " 的文具如下:\n";
    cout << left << setw(12) << "类别号" << setw(16) << "名称" << setw(10) << "数量" << '\n';

    bool found = false;
    for (Lnode* p = h->next; p != NULL; p = p->next) {
        if (p->data.TypeNumber == typeNo) {
            cout << left << setw(12) << p->data.TypeNumber
                 << setw(16) << p->data.StockName
                 << setw(10) << p->data.amount << '\n';
            found = true;
        }
    }

    if (!found) cout << "该类别下暂无文具记录。\n";
}

// 显示全部文具信息
void DisplayStock(Linklist h, const SqList& L) {
    SortStock(h);

    cout << "\n--- 全部文具信息(按类别号排序) ---\n";
    cout << left << setw(8) << "类别号" << setw(12) << "类别名"
         << setw(16) << "文具名称" << setw(10) << "数量" << '\n';

    if (h->next == NULL) {
        cout << "暂无库存记录。\n";
        return;
    }

    for (Lnode* p = h->next; p != NULL; p = p->next) {
        int idx = findTypeIndex(L, p->data.TypeNumber);
        const char* typeName = (idx == -1) ? "未知" : L.elem[idx].TypeName;

        cout << left << setw(8) << p->data.TypeNumber
             << setw(12) << typeName
             << setw(16) << p->data.StockName
             << setw(10) << p->data.amount << '\n';
    }
}

// 添加新文具类别
int AddType(SqList& L) {
    if (L.length >= 100) {
        cout << "分类表已满，无法添加。\n";
        return 0;
    }

    Type t;
    cout << "请输入新类别(类别号 类别名): ";
    cin >> t.TypeNumber >> t.TypeName;

    if (findTypeIndex(L, t.TypeNumber) != -1) {
        cout << "类别号已存在。\n";
        return 0;
    }

    L.elem[L.length++] = t;
    cout << "添加类别成功。\n";
    return 1;
}

void DestroyList(Linklist& h) {
    if (h == NULL) return;

    Lnode* p = h;
    while (p != NULL) {
        Lnode* next = p->next;
        delete p;
        p = next;
    }
    h = NULL;
}

void showMenu() {
    cout << "\n********** 文具店货品管理系统 **********\n";
    cout << "(1) 文具入库\n";
    cout << "(2) 文具出库\n";
    cout << "(3) 查询文具信息\n";
    cout << "(4) 显示文具信息\n";
    cout << "(5) 添加新文具类别\n";
    cout << "(6) 显示文具分类表\n";
    cout << "(0) 退出系统\n";
    cout << "请选择(0~6): ";
}

int main() {
    SqList L;
    Linklist h;

    CreatTypeList(L);
    CreatList_R(h);

    int choice;
    while (1) {
        showMenu();
        cin >> choice;

        if (!cin) {
            cout << "输入错误，程序结束。\n";
            break;
        }

        switch (choice) {
            case 1:
                AddStock(h, L);
                break;
            case 2:
                RemoveStock(h);
                break;
            case 3:
                QueryStock(h, L);
                break;
            case 4:
                DisplayStock(h, L);
                break;
            case 5:
                AddType(L);
                break;
            case 6:
                printTypeTable(L);
                break;
            case 0:
                DestroyList(h);
                cout << "已退出系统。\n";
                return 0;
            default:
                cout << "无效选项，请重新输入。\n";
                break;
        }
    }

    DestroyList(h);
    return 0;
}
