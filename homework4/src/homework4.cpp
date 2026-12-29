#include <iostream>
using namespace std;

struct Node {
    int row, col, val;
    Node* right;   // 同一列的下一個
    Node* down;    // 同一行的下一個
    Node* next;    // 下一個 header
};

Node* av = NULL;   // 可用空間串列 (回收的節點)

Node* newNode() {
    if (av == NULL) return new Node;
    Node* p = av;
    av = av->right;
    return p;
}

void freeNode(Node* p) {
    p->right = av;
    av = p;
}

class Matrix {
public:
    Node* head;    // 總頭節點: row=列數, col=行數

    // 建立 r x c 的空矩陣
    void create(int r, int c) {
        head = newNode();
        head->row = r;
        head->col = c;
        int n = r;
        if (c > n) n = c;
        Node* last = head;
        for (int i = 0; i < n; i++) {
            Node* h = newNode();
            h->right = h;          // 空的環
            h->down = h;
            last->next = h;
            last = h;
        }
        last->next = head;
    }

    // 找第 i 個 header
    Node* getHead(int i) const {
        Node* h = head->next;
        for (int k = 0; k < i; k++) h = h->next;
        return h;
    }

    // 加入一項 (必須按 列、行 的順序呼叫)
    void insert(int r, int c, int v) {
        if (v == 0) return;
        Node* p = newNode();
        p->row = r;
        p->col = c;
        p->val = v;

        Node* h = getHead(r);      // 接到第 r 列尾端
        Node* q = h;
        while (q->right != h) q = q->right;
        q->right = p;
        p->right = h;

        h = getHead(c);            // 接到第 c 行尾端
        q = h;
        while (q->down != h) q = q->down;
        q->down = p;
        p->down = h;
    }

    // 查 (r, c) 的值
    int get(int r, int c) const {
        Node* h = getHead(r);
        for (Node* p = h->right; p != h; p = p->right)
            if (p->col == c) return p->val;
        return 0;
    }

    // 回收所有節點
    void clear() {
        Node* h = head->next;
        while (h != head) {
            Node* p = h->right;
            while (p != h) {
                Node* t = p->right;    // 先記住下一個
                freeNode(p);
                p = t;
            }
            Node* t = h->next;
            freeNode(h);
            h = t;
        }
        freeNode(head);
    }

    // 把 a 複製進來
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
    ~Matrix() { clear(); }

    Matrix& operator=(const Matrix& a) {
        if (this != &a) {      // 避免 a = a
            clear();
            copy(a);
        }
        return *this;
    }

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

// 第一行: 列數 行數，之後每行: 列 行 值，用 -1 -1 -1 結束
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

ostream& operator<<(ostream& out, const Matrix& m) {
    out << m.head->row << " " << m.head->col << endl;
    for (int i = 0; i < m.head->row; i++) {
        Node* h = m.getHead(i);
        for (Node* p = h->right; p != h; p = p->right)
            out << i << " " << p->col << " " << p->val << endl;
    }
    return out;
}

// 用格子印出整個矩陣 (包含 0)
void show(const Matrix& m) {
    cout << endl;
    for (int i = 0; i < m.head->row; i++) {
        for (int j = 0; j < m.head->col; j++)
            cout << m.get(i, j) << " ";
        cout << endl;
    }
    cout << endl;
}

int main() {
    Matrix a, b;
    cout << "Input A (rows cols, then row col value, end with -1 -1 -1):" << endl;
    cin >> a;
    cout << "Input B:" << endl;
    cin >> b;

    int n;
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
        catch (const char* msg) {
            cout << msg << endl;
        }
    }
}
