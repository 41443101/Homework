# 41443101

作業四

# 題目：稀疏矩陣類別（Sparse Matrix）

## 解題說明

這題要我用鏈結串列寫一個 `Matrix` 類別，拿來存稀疏矩陣，也就是大部分都是 0 的矩陣。重點是只存不是 0 的數字。

我的類別有這些功能：

| 功能 | 說明 |
|------|------|
| `operator>>` | 讀入矩陣 |
| `operator<<` | 印出非零的項 |
| 複製建構子 | 照著另一個矩陣抄一份 |
| `operator=` | 先清掉舊的，再抄新的 |
| 解構子 | 把節點還給可用空間串列 |
| `operator+` | 兩個矩陣相加 |
| `operator-` | 兩個矩陣相減 |
| `operator*` | 兩個矩陣相乘 |
| `Transpose()` | 轉置 |

輸入格式是先給「列數 行數」，再一行一個「列 行 值」，最後打 `-1 -1 -1` 代表結束。列和行都從 0 開始算，而且要先照列、再照行由小到大輸入。

## 解題策略

### 資料結構：有 header node 的環狀鏈結串列

每個節點有 `row`、`col`、`val`，再加三個指標：

- `right`：接同一列的下一個
- `down`：接同一行的下一個
- `next`：header 用來接下一個 header

所以一個非零的數字會**同時掛在一列和一行上**。

`head` 是總頭節點，記著矩陣有幾列幾行。後面接著 header，數量是列數和行數比較大的那個，第 `i` 個 header 同時當第 `i` 列和第 `i` 行的開頭。每一排都繞成一圈，走回 header 就知道到底了。如果 header 指向自己，就代表那一排是空的。

舉例來說，這個矩陣：

```text
1 0 2
0 0 0
0 3 0
```

每一列會長這樣：

```text
H0 → 1 → 2 → H0
H1 → H1
H2 → 3 → H2
```

### 放資料

`insert` 先找到那一列的 header，一直往右走到最後一個，把新節點接上去，再接回 header。行也用一樣的方法往下接。因為只會接在尾端，所以呼叫的順序一定要對。如果值是 0 就直接不存。

### 加法和減法

兩個矩陣大小要一樣。做法很直接：每一格都用 `get(i, j)` 拿兩邊的值，相加或相減之後 `insert` 到答案裡。算出來是 0 的話，`insert` 會自己擋掉。

### 乘法

A 的行數要等於 B 的列數。答案的 (i, j) 就是 A 的第 i 列乘上 B 的第 j 行，一個一個乘完再加起來。

### 轉置

沿著原本的每一行往下走，把它變成答案的一列，這樣放進去的順序剛好是對的。

### 輸入與輸出

`operator>>` 讀到大小後先清空舊資料，再一筆一筆 `insert`，讀到 `-1` 就停。`operator<<` 只印有存的項。選單用的是 `show`，會把整個格子印出來，0 也印。

### 三大函式

類別裡有指標指向動態配置的節點，所以複製建構子、賦值運算子、解構子要自己寫。不然兩個矩陣會共用同一串節點，其中一個回收掉，另一個就壞了。賦值運算子裡的 `if (this != &a)` 是防止 `a = a` 的時候先把自己清掉。

### Available Lists

不用的節點不會 `delete`，而是丟到 `av` 這條串列。下次要新節點時，`newNode()` 會先從 `av` 拿，沒有才 `new`。`av` 是全域變數，所以所有矩陣共用。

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

假設矩陣是 n 列 m 行，s 是 n 和 m 比較大的那個，t 是非零項的數量。

有一點很重要：這份程式找 header 是從頭一個一個數（`getHead`），插入也是從頭走到尾，所以比較好懂，但也比較慢。

| 函式 | 時間複雜度 | 說明 |
|------|-----------|------|
| `create` | O(s) | 建 s 個 header |
| `getHead`、`get`、`insert` | O(s) | 要沿著串列一個一個走 |
| `clear`、解構子 | O(s + t) | 節點一個一個還給 `av` |
| 複製建構子、`operator=` | O((n + t)s) | 每列找一次 header，每項 `insert` 一次 |
| `operator>>` | O((1 + t)s) | 每項 `insert` 一次 |
| `operator<<` | O(ns + t) | 每列找一次 header，再走過每一項 |
| `show` | O(nms) | 每一格 `get` 一次 |
| `operator+`、`operator-` | O(nms) | 每一格都要 `get` |
| `operator*`（n×m 乘 m×p） | O(nmpq) | q 是 n、m、p 最大的那個 |
| `Transpose` | O((m + t)s) | 每行找一次 header，每項 `insert` 一次 |

空間方面，一個矩陣是 O(s + t)。

如果是 N×N 的矩陣，加減大約是 O(N³)，乘法大約是 O(N⁴)。

### 可以改進的地方

- 加減法可以改成像合併兩個排好的串列一樣，兩邊同時往右走，不用每一格都查。
- 多記每一列、每一行的尾端位置，插入就不用從頭走。
- 這樣改完，加減法可以降到 O(s + 兩邊的非零項數)。
- 另外目前沒有檢查輸入，如果位置超出範圍或順序打錯，結果會出問題。

## 測試與驗證

### 測試案例

| 測試 | 想驗證什麼 |
|---|---|
| 一 | 一般情況 |
| 二 | 相加後整個抵消成 0 |
| 三 | A 是全 0 矩陣 |
| 四 | 大小不同：不能加減，但可以乘 |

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

執行結果（整理過，省略重複的選單和提示字）：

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

輸入（先 A 後 B）：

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

執行結果（整理過，省略重複的選單和提示字）：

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

輸入（先 A 後 B）：

```text
2 2
-1 -1 -1
2 2
0 1 7
1 0 8
-1 -1 -1
```

執行結果（整理過，省略重複的選單和提示字）：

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

### 測試四：大小不同：不能加減，但可以乘

輸入（先 A 後 B）：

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

執行結果（整理過，省略重複的選單和提示字）：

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

### 這份作業我學到的

**一、稀疏矩陣只要存非零項。** 0 很多的時候，不用整個格子都開出來。

**二、一個節點可以同時在兩條串列上。** `right` 管列，`down` 管行，所以要照列走或照行走都可以，轉置的時候特別方便。

**三、環狀串列的結束條件很統一。** 走回 header 就停，空的那一排也不用另外處理。

**四、回收節點前要先記住下一個。** `freeNode` 會改掉 `right`，沒先記下來就找不到後面的節點了。

**五、好寫和跑得快是兩回事。** 用 `get` 一格一格查很好懂，但沒有利用到「0 很多」這個優點。

## 申論及開發報告

### 為什麼用鏈結串列

非零項有幾個要等輸入才知道，相加相乘之後數量也會變。用串列的話，多一項就多拿一個節點，不用先決定大小。

### 為什麼用環狀加 header node

有 header 的話，就算那一排是空的也還有一個起點，插入和走訪都能用同一套寫法。

### 為什麼要做 Available List

加減乘和轉置都會產生暫時的矩陣，用完就丟。把節點收起來重複用，可以少做很多次 `new`。
