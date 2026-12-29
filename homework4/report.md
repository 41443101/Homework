# 41443101

# 作業四：稀疏矩陣類別（Sparse Matrix）

## 解題說明

這次作業主要是利用鏈結串列來建立一個 `Matrix` 類別。因為稀疏矩陣裡面有很多數值都是 0，如果每一格都儲存，其實會浪費不少空間，所以這次只儲存不是 0 的數值。

程式除了基本的輸入和輸出之外，也有矩陣的加法、減法、乘法、轉置，以及複製和節點回收等功能。

## 解題策略

### 資料結構

這次使用的是有 header node 的環狀鏈結串列。

每個節點會記錄數值所在的位置和數值本身，另外使用 `right` 和 `down` 兩個指標，分別連接同一列和同一行的其他節點，`next` 則是用來連接各個 header。

這樣在找資料時，可以依照需要往右或往下找。當指標再次回到 header，就代表已經走完整排資料。

### 資料插入

插入資料時，先找到對應的 header，再把新的節點接到串列尾端。如果數值是 0，就不需要另外建立節點。為了讓串列維持排序，輸入時也要注意資料的順序。

### 矩陣加法與減法

加減法的做法比較簡單，先確認兩個矩陣的大小是否相同，再利用 `get` 函式取得相同位置的數值進行計算。如果計算結果是 0，就不用存進新的矩陣。

### 矩陣乘法

乘法需要先確認左邊矩陣的行數和右邊矩陣的列數是否相同。確認後，再依照矩陣乘法的規則，將對應的數值相乘並加總。

### 矩陣轉置

轉置就是把原本的列和行交換。因為前面已經有使用 `right` 和 `down` 指標，所以可以直接沿著原本的行來讀取資料，再放到新矩陣對應的位置。

### 輸入與輸出

輸入時會先讀取矩陣大小，接著輸入非零數值的位置和內容，直到輸入 `-1 -1 -1` 為止。

輸出則分成兩種方式，一種只顯示非零項，另一種會顯示完整的矩陣，方便查看計算結果。

### Available List

這個部分主要是讓用不到的節點可以重複使用。當矩陣不再使用時，會把節點放回 `av` 串列，下次需要節點時再從裡面取出，減少重複配置記憶體的次數。

## 程式實作

```cpp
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
```

## 效能分析

假設矩陣是 n 列 m 行，s 是 n、m 中較大的數，t 是非零項數量。

| 函式 | 時間複雜度 |
|------|-----------|
| `create` | O(s) |
| `getHead`、`get`、`insert` | O(s) |
| `clear`、解構子 | O(s + t) |
| 複製建構子、`operator=` | O((n + t)s) |
| `operator>>` | O((1 + t)s) |
| `operator<<` | O(ns + t) |
| `show` | O(nms) |
| `operator+`、`operator-` | O(nms) |
| `operator*`（n×m 乘 m×p，q 為三者最大值） | O(nmpq) |
| `Transpose` | O((m + t)s) |

## 可以改進的地方

目前的加減法還是會逐格查找矩陣中的數值，如果矩陣太大，執行效率就可能比較差。之後可以考慮直接比較兩邊的非零項，減少不必要的查找。

另外，目前插入節點時需要走到串列的最後面，如果能另外記錄尾端的位置，應該也能節省一些時間。

輸入資料的檢查也還可以再加強，避免輸入超出矩陣範圍的位置，造成程式出現問題。

## 測試與驗證

這次總共安排了四種測試情況，分別是一般矩陣運算、相加後全部變成 0、其中一個矩陣為全 0，以及兩個矩陣大小不同的情況。

透過這幾種測試，可以檢查加減乘和轉置的結果，也能確認矩陣大小不符合運算條件時，程式是否會顯示錯誤訊息。

### 測試一：一般情況

輸入（先 A 後 B）：

```text
3 3
0 0 1
0 2 2
2 1 3
-1 -1 -1
3 3
0 0 4
1 2 5
2 1 -3
-1 -1 -1
```

執行結果（整理過，省略選單和提示字）：

```text
[A + B]
5 0 2
0 0 5
0 0 0

[A - B]
-3 0 2
0 0 -5
0 6 0

[A * B]
4 -6 0
0 0 0
0 0 15

[A 的轉置]
1 0 0
0 0 3
2 0 0

[B 的轉置]
4 0 0
0 0 -3
0 5 0
```

### 測試二：相加後整個抵消成 0

輸入：

```text
2 2
0 0 1
1 1 -2
-1 -1 -1
2 2
0 0 -1
1 1 2
-1 -1 -1
```

執行結果：

```text
[A + B]
0 0
0 0

[A - B]
2 0
0 -4

[A * B]
-1 0
0 -4

[A 的轉置]
1 0
0 -2

[B 的轉置]
-1 0
0 2
```

### 測試三：A 是全 0 矩陣

輸入：

```text
2 2
-1 -1 -1
2 2
0 1 7
1 0 8
-1 -1 -1
```

執行結果：

```text
[A + B]
0 7
8 0

[A - B]
0 -7
-8 0

[A * B]
0 0
0 0

[A 的轉置]
0 0
0 0

[B 的轉置]
0 8
7 0
```

### 測試四：大小不同

輸入：

```text
2 3
0 1 2
1 2 3
-1 -1 -1
3 2
1 0 4
2 1 5
-1 -1 -1
```

執行結果：

```text
[A + B]
size error

[A - B]
size error

[A * B]
8 0
0 15

[A 的轉置]
0 0
2 0
0 3

[B 的轉置]
0 4 0
0 0 5
```

## 心得討論

透過這次作業，我對稀疏矩陣和鏈結串列的運作方式有了更進一步的了解。稀疏矩陣只需要儲存非零項，不一定要把所有的位置都存起來。

另外，這次也了解同一個節點可以透過不同的指標連接其他節點，讓資料能夠往不同方向查找。

在處理節點回收時，也要特別注意指標的順序。如果還沒記錄下一個節點就直接回收，可能會找不到後面的資料。

目前的程式雖然可以完成基本的矩陣運算，但在執行效率和輸入檢查方面還有進步的空間。

## 申論及開發報告

### 為什麼使用鏈結串列？

因為矩陣中的非零項數量不固定，運算後也可能增加或減少。使用鏈結串列就可以依照實際需要增加節點，不必一開始就決定需要多少儲存空間。

### 為什麼使用環狀串列和 header node？

有了 header node，即使某一列或某一行沒有資料，也可以有一個固定的起點。走訪資料時，只要回到 header 就能知道已經結束，處理起來比較方便。

### 為什麼使用 Available List？

矩陣運算會產生一些暫時使用的節點，如果每次都重新配置記憶體，會增加額外的負擔。將不再使用的節點回收並重複利用，可以減少記憶體配置的次數。
