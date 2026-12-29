#include <iostream>
using namespace std;

// 一個盒子放一個非零的數字
struct Node {
    int row, col, val;
    Node* right;
    Node* down;
    Node* next;
};

// 不用的盒子丟這裡 之後可以再拿來用
Node* av = NULL;

// 要盒子就先撿回收的 沒有才開新的
Node* newNode() {
    if (av == NULL) return new Node;
    Node* p = av;
    av = av->right;
    return p;
}

// 用完的盒子丟回去回收
void freeNode(Node* p) {
    p->right = av;
    av = p;
}

class Matrix {
public:
    Node* head;

    // 先蓋一個空矩陣 裡面只有開頭
    void create(int r, int c) {
        head = newNode();
        head->row = r;
        head->col = c;
        int n = r;
        if (c > n) n = c;
        Node* last = head;
        for (int i = 0; i < n; i++) {
            Node* h = newNode();
            // 自己指自己就是這排還沒東西
            h->right = h;
            h->down = h;
            last->next = h;
            last = h;
        }
        last->next = head;
    }

    // 從頭一個一個數到第 i 個
    Node* getHead(int i) const {
        Node* h = head->next;
        for (int k = 0; k < i; k++) h = h->next;
        return h;
    }

    // 放數字 要照順序放
    void insert(int r, int c, int v) {
        // 是零就不用存 這是稀疏矩陣的重點
        if (v == 0) return;
        Node* p = newNode();
        p->row = r;
        p->col = c;
        p->val = v;

        Node* h = getHead(r);
        Node* q = h;
        // 一直往右走到最後一個
        while (q->right != h) q = q->right;
        q->right = p;
        // 最後接回開頭繞成一圈
        p->right = h;

        h = getHead(c);
        q = h;
        // 往下也是一樣的做法
        while (q->down != h) q = q->down;
        q->down = p;
        p->down = h;
    }

    // 找某一格 找不到就是零
    int get(int r, int c) const {
        Node* h = getHead(r);
        for (Node* p = h->right; p != h; p = p->right)
            if (p->col == c) return p->val;
        return 0;
    }

    // 整個矩陣的盒子全部回收
    void clear() {
        Node* h = head->next;
        while (h != head) {
            Node* p = h->right;
            while (p != h) {
                // 回收前先記住下一個 不然會找不到
                Node* t = p->right;
                freeNode(p);
                p = t;
            }
            Node* t = h->next;
            freeNode(h);
            h = t;
        }
        freeNode(head);
    }

    // 照著別人的矩陣抄一份
    void copy(const Matrix& a) {
        create(a.head->row, a.head->col);
        for (int i = 0; i < a.head->row; i++) {
            Node* h = a.getHead(i);
            for (Node* p = h->right; p != h; p = p->right)
                insert(i, p->col, p->val);
        }
    }

    Matrix() { create(0, 0); }
    Matrix(const Matrix& a) { copy(a); }
    // 矩陣不用了就自動回收
    ~Matrix() { clear(); }

    // 等號就是先清掉舊的再抄新的
    Matrix& operator=(const Matrix& a) {
        if (this != &a) {
            clear();
            copy(a);
        }
        return *this;
    }

    // 加法就是同一格加起來
    Matrix operator+(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) throw "size error";
        Matrix ans;
        ans.clear();
        ans.create(head->row, head->col);
        for (int i = 0; i < head->row; i++)
            for (int j = 0; j < head->col; j++)
                ans.insert(i, j, get(i, j) + b.get(i, j));
        return ans;
    }

    // 減法就是同一格相減
    Matrix operator-(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) throw "size error";
        Matrix ans;
        ans.clear();
        ans.create(head->row, head->col);
        for (int i = 0; i < head->row; i++)
            for (int j = 0; j < head->col; j++)
                ans.insert(i, j, get(i, j) - b.get(i, j));
        return ans;
    }

    // 乘法是左邊的列乘右邊的行再加總
    Matrix operator*(const Matrix& b) const {
        if (head->col != b.head->row) throw "size error";
        Matrix ans;
        ans.clear();
        ans.create(head->row, b.head->col);
        for (int i = 0; i < head->row; i++)
            for (int j = 0; j < b.head->col; j++) {
                int sum = 0;
                for (int k = 0; k < head->col; k++)
                    sum += get(i, k) * b.get(k, j);
                ans.insert(i, j, sum);
            }
        return ans;
    }

    // 轉置就是列跟行交換
    Matrix Transpose() const {
        Matrix ans;
        ans.clear();
        ans.create(head->col, head->row);
        for (int j = 0; j < head->col; j++) {
            Node* h = getHead(j);
            for (Node* p = h->down; p != h; p = p->down)
                ans.insert(j, p->row, p->val);
        }
        return ans;
    }
};

// 讀資料 打三個負一代表結束
istream& operator>>(istream& in, Matrix& m) {
    int r, c, v;
    if (!(in >> r >> c)) return in;
    m.clear();
    m.create(r, c);
    while (in >> r >> c >> v) {
        if (r == -1) break;
        m.insert(r, c, v);
    }
    return in;
}

// 只印有存的數字
ostream& operator<<(ostream& out, const Matrix& m) {
    out << m.head->row << " " << m.head->col << endl;
    for (int i = 0; i < m.head->row; i++) {
        Node* h = m.getHead(i);
        for (Node* p = h->right; p != h; p = p->right)
            out << i << " " << p->col << " " << p->val << endl;
    }
    return out;
}

// 整個格子印出來 零也印
void show(const Matrix& m) {
    cout << endl;
    for (int i = 0; i < m.head->row; i++) {
        for (int j = 0; j < m.head->col; j++)
            cout << m.get(i, j) << " ";
        cout << endl;
    }
    cout << endl;
}

// 主程式 先讀兩個矩陣再看選單
int main() {
    Matrix a, b;
    cout << "Input A (rows cols, then row col value, end with -1 -1 -1):" << endl;
    cin >> a;
    cout << "Input B:" << endl;
    cin >> b;

    int n;
    // 選單一直重複 按零才離開
    while (true) {
        cout << "1. (A + B)" << endl;
        cout << "2. (A - B)" << endl;
        cout << "3. (A * B)" << endl;
        cout << "4. Transpose" << endl;
        cout << "5. Show A and B" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose: ";
        if (!(cin >> n) || n == 0) break;

        try {
            if (n == 1) show(a + b);
            else if (n == 2) show(a - b);
            else if (n == 3) show(a * b);
            else if (n == 4) {
                char x;
                cout << "Choose matrix (A/B): ";
                cin >> x;
                if (x == 'A' || x == 'a') show(a.Transpose());
                else if (x == 'B' || x == 'b') show(b.Transpose());
                else cout << "Wrong matrix" << endl;
            }
            else if (n == 5) {
                show(a);
                show(b);
            }
            else cout << "Wrong choice" << endl;
        }
        // 大小不合就印錯誤訊息
        catch (const char* msg) {
            cout << msg << endl;
        }
    }
}
