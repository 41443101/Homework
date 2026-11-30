# 41443101

作業三

# 題目：多項式類別（Polynomial）

## 解題說明

這題要我用 template 和環狀鏈結串列寫一個 `Polynomial` 類別，用來表示一元多項式。透過 `Term` 結構存每項的 `coef`（係數）與 `exp`（指數），並放進 `ChainNode<Term>` 節點中（每個節點包含 `data` 與指向下一個節點的 `link`）。

題目要我寫下 `ChainNode`、`Chain`、`ChainIterator`、`Polynomial` 四個類別，另外還有加分項 Available Lists。其中 `Polynomial` 要有這些功能：

| 功能 | 說明 |
|------|------|
| `operator>>` | 輸入多項式 |
| `operator<<` | 輸出多項式 |
| 複製建構子 | 用另一個多項式來初始化自己 |
| `operator=` | 賦值運算子，把 `a` 的內容丟給 `*this` |
| 解構子 | 把所有節點還給 available-space list |
| `operator+` | 兩個多項式相加 |
| `operator-` | 兩個多項式相減 |
| `operator*` | 兩個多項式相乘 |
| `Evaluate(x)` | 把 `float` 型的 x 代進去，算出多項式的值（回傳 `float`） |

輸入格式是先給項數 n，再給 n 組「係數 指數」，而且指數要由大到小。

這次我有做加分項（Available Lists）：不要的節點不直接 `delete`，而是放進一條 available-space list，之後要新節點時先從裡面拿，沒有才 `new`。

## 解題策略

### 資料結構：有 header node 的環狀鏈結串列

多項式有幾項要等使用者輸入才知道，而且加完、乘完之後項數還會變，所以我選擇用鏈結串列，而且只存係數不是 0 的項。

這個設計有幾個重點：

- **環狀**：最後一個節點會指回 `header`，所以走訪的時候走回 `header` 就知道結束了，不用一直判斷指標是否為 `0`（NULL）。
- **header node**：`header` 自己不放有效資料，只是個起點。好處是就算串列是空的，也還是有一個節點在，所以插入和走訪都不用特別處理「空串列」。
- **`last` 指標**：`Chain` 另外記著最後一個節點在哪（空的時候就指向 `header`），這樣要在尾端新增時，直接接在 `last` 後面就好，不用從頭一路走到尾。
- **照指數由大到小排**：這樣加法就可以像合併兩個排好的串列一樣，一次掃完。

### 四個類別

1. **`ChainNode<T>`**：串列的節點，存 `data`（型別為 `T`）和 `link`。
2. **`Chain<T>`**：有 `header` 的環狀串列。我多記了一個 `last` 指標，所以 `InsertBack`（尾端新增）是 O(1)。另外還有 `GetNode`（拿節點）、`Clear`（把全部資料節點還給 available-space list）、`Begin()`、`End()`，以及複製建構子、`operator=`、解構子。
3. **`ChainIterator<T>`**：用來走訪串列的物件，內部存 `cur` 指標，支援 `*`（取資料參考）、`++`（前置遞增走下一個）、`!=`（比較）。因為 `End()` 回傳的是 `header`，所以走訪串列的標準寫法是：
   ```cpp
   for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it)
   ```
4. **`Polynomial`**：裡面放一個 `Chain<Term>` 成員變數 `poly`，`Term` 包含 `{coef, exp}` 兩個 `int` 成員，所有多項式的功能都是靠這條串列做出來的。

### 加分項：Available Lists

平常如果一個節點不用了，就直接 `delete` 還給作業系統，下次要用再 `new` 一個新的。但多項式的運算會一直產生暫時的多項式（像 `neg`、`temp`、`+` 的結果），節點不斷被建立又被丟掉，這樣會一直 `new` 和 `delete`。所以題目希望我們把不要的節點收起來，下次直接拿來用。

我的做法是：

- **`av`**：在 `Chain` 裡放一個 `static` 的指標 `av`（初始為 `0`），指向 available-space list 的第一個節點。因為是 `static`，所以同一種型別的所有 `Chain` 都共用同一條，A 多項式丟掉的節點，B 多項式可以直接拿去用。
- **`GetNode()`**：要新節點的時候先看 `av != 0` 是否有空閒節點，有的話就拿第一個，`av` 往後移；沒有才 `new ChainNode<T>`。
- **`Clear()`**：不用一個一個 `delete`，只要 `header->link != header`（串列非空），就可以直接把 `last->link` 接到 `av` 前面，再讓 `av` 指向 `header->link`（這串的第一個資料節點），整串一次還回去，只要 O(1)。
- **解構子**：先 `Clear()`，再把 `header->link` 接回 `av` 並更新 `av = header`，所以連 `header` 都能被重複利用。

### 加法：像合併兩個排好的串列

兩個多項式都已經由大到小排好了，所以我用 `ai` 走 `*this`、用 `bi` 走 `b`，兩邊各自從頭往後掃，每一步都先比一下目前這兩項的指數大小。

- **指數一樣**：係數相加，兩個一起往前走。如果加起來是 0，`Append` 會直接把它擋掉，不會存進去。
- **`ai` 的指數比較大**：先把 `ai` 這項放進結果，然後只有 `ai` 往前走。
- **`bi` 的指數比較大**：先把 `bi` 這項放進結果，然後只有 `bi` 往前走。

有一邊先走完的話，另一邊剩下的就直接透過 `Append` 接到結果後面。

### 減法：把 b 變號再相加

`a - b` 其實就是 `a + (-b)`。所以我先把 `b` 每一項的係數變成負的，做成一個新的多項式 `neg`，再回傳 `*this + neg`。

### 乘法：一項乘整個多項式，再一個一個加起來

做法是這樣：`*this` 的每一項都去乘整個 `b`（係數相乘、指數相加），得到一個暫時的多項式 `temp`。因為 `b` 本來就排好了，所以 `temp` 也自然是由大到小。然後用 `result = result + temp` 把它加到結果裡。同次項的合併和係數變 0 的消除，全部都交給 `operator+` 處理。

### 代入：一項一項算

`Evaluate(float x)` 就是走訪每一項，用 `<cmath>` 的 `pow(x, (*it).exp)` 算 `coef × x^exp`，全部累加進 `float sum` 後回傳。

### 輸入與輸出

- **輸入**：先讀項數 `n`，再把自己清空（`x.poly.Clear()`），然後每讀到一組「係數 指數」就用 `Append` 接到尾端。係數是 0 的項會直接跳過。
- **輸出**：用 `isFirst` 判斷是否為第一項。第一項如果係數是負的，先印 `-`；後面的項看正負印 ` + ` 或 ` - `，然後取絕對值 `a` 印出。指數是 0 時只印常數 `a`；指數非 0 時，係數不為 1 才印 `a`，接著印 `x`，指數不為 1 才印 `^` 與指數。如果走訪完 `isFirst` 仍為 `true`（代表多項式是空的），就印 `0`。

### 三大函式（複製建構子、賦值運算子、解構子）

`Chain` 裡面有節點是動態配置的，所以這三個一定要自己寫：

- **複製建構子**：先用 `GetNode()` 建立自己的 `header`（`header->link = header` 且 `last = header`），再把對方的每個節點資料一個一個 `InsertBack` 進來。這樣是深層複製，不是只複製指標。
- **賦值運算子**：先檢查 `this != &c`（避免自我賦值），再 `Clear()` 把舊的節點還給 `av`（`last` 回到 `header`），最後再一個一個複製。
- **解構子**：先 `Clear()` 把所有資料節點還給 `av`，再把 `header` 也接回 `av`。

`Polynomial` 的複製建構子透過初始化列表 `: poly(a.poly)` 直接呼叫 `Chain` 的複製建構子，`operator=` 也是確認 `this != &a` 後直接呼叫 `poly = a.poly`。`Polynomial` 自己的解構子是空的，因為離開作用域的時候，成員 `poly` 會自動呼叫 `Chain` 的解構子，節點就會被還給 `av`。

## 程式實作

```cpp
#include <iostream>
#include <cmath>
using namespace std;

template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;
};

template <class T>
class ChainIterator {
public:
    ChainNode<T>* cur;

    ChainIterator(ChainNode<T>* p = 0) { cur = p; }
    T& operator*() { return cur->data; }
    ChainIterator<T>& operator++() {
        cur = cur->link;
        return *this;
    }
    bool operator!=(const ChainIterator<T>& r) const { return cur != r.cur; }
};

template <class T>
class Chain {
public:
    ChainNode<T>* header;
    ChainNode<T>* last;
    static ChainNode<T>* av;

    ChainNode<T>* GetNode() {
        ChainNode<T>* x;
        if (av != 0) {
            x = av;
            av = av->link;
        }
        else {
            x = new ChainNode<T>;
        }
        return x;
    }

    Chain() {
        header = GetNode();
        header->link = header;
        last = header;
    }

    Chain(const Chain<T>& c) {
        header = GetNode();
        header->link = header;
        last = header;
        for (ChainNode<T>* p = c.header->link; p != c.header; p = p->link)
            InsertBack(p->data);
    }

    void Clear() {
        if (header->link != header) {
            last->link = av;
            av = header->link;
            header->link = header;
            last = header;
        }
    }

    ~Chain() {
        Clear();
        header->link = av;
        av = header;
    }

    Chain<T>& operator=(const Chain<T>& c) {
        if (this != &c) {
            Clear();
            for (ChainNode<T>* p = c.header->link; p != c.header; p = p->link)
                InsertBack(p->data);
        }
        return *this;
    }

    void InsertBack(const T& e) {
        ChainNode<T>* p = GetNode();
        p->data = e;
        p->link = header;
        last->link = p;
        last = p;
    }

    ChainIterator<T> Begin() const { return ChainIterator<T>(header->link); }
    ChainIterator<T> End() const { return ChainIterator<T>(header); }
};

template <class T> ChainNode<T>* Chain<T>::av = 0;

struct Term {
    int coef;
    int exp;
};

class Polynomial {
public:
    Chain<Term> poly;

    Polynomial() {}
    Polynomial(const Polynomial& a) : poly(a.poly) {}
    ~Polynomial() {}
    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) poly = a.poly;
        return *this;
    }

    void Append(int c, int e) {
        if (c == 0) return;
        Term t;
        t.coef = c;
        t.exp = e;
        poly.InsertBack(t);
    }

    Polynomial operator+(const Polynomial& b) const;
    Polynomial operator-(const Polynomial& b) const;
    Polynomial operator*(const Polynomial& b) const;
    float Evaluate(float x) const;
};

istream& operator>>(istream& is, Polynomial& x) {
    int n, c, e;
    is >> n;
    x.poly.Clear();
    for (int i = 0; i < n; i++) {
        is >> c >> e;
        x.Append(c, e);
    }
    return is;
}

ostream& operator<<(ostream& os, const Polynomial& x) {
    bool isFirst = true;
    for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it) {
        int c = (*it).coef;
        int e = (*it).exp;
        if (isFirst) {
            if (c < 0) os << "-";
        } else {
            if (c < 0) os << " - ";
            else os << " + ";
        }
        int a = c;
        if (a < 0) a = -a;
        if (e == 0) {
            os << a;
        } else {
            if (a != 1) os << a;
            os << "x";
            if (e != 1) os << "^" << e;
        }
        isFirst = false;
    }
    if (isFirst) os << 0;
    return os;
}

Polynomial Polynomial::operator+(const Polynomial& b) const {
    Polynomial c;
    ChainIterator<Term> ai = poly.Begin();
    ChainIterator<Term> bi = b.poly.Begin();
    while (ai != poly.End() && bi != b.poly.End()) {
        int ae = (*ai).exp, be = (*bi).exp;
        if (ae == be) {
            c.Append((*ai).coef + (*bi).coef, ae);
            ++ai;
            ++bi;
        } else if (ae > be) {
            c.Append((*ai).coef, ae);
            ++ai;
        } else {
            c.Append((*bi).coef, be);
            ++bi;
        }
    }
    while (ai != poly.End()) { c.Append((*ai).coef, (*ai).exp); ++ai; }
    while (bi != b.poly.End()) { c.Append((*bi).coef, (*bi).exp); ++bi; }
    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b) const {
    Polynomial neg;
    for (ChainIterator<Term> it = b.poly.Begin(); it != b.poly.End(); ++it)
        neg.Append(-(*it).coef, (*it).exp);
    return *this + neg;
}

Polynomial Polynomial::operator*(const Polynomial& b) const {
    Polynomial result;
    for (ChainIterator<Term> ai = poly.Begin(); ai != poly.End(); ++ai) {
        Polynomial temp;
        for (ChainIterator<Term> bi = b.poly.Begin(); bi != b.poly.End(); ++bi)
            temp.Append((*ai).coef * (*bi).coef, (*ai).exp + (*bi).exp);
        result = result + temp;
    }
    return result;
}

float Polynomial::Evaluate(float x) const {
    float sum = 0;
    for (ChainIterator<Term> it = poly.Begin(); it != poly.End(); ++it)
        sum += (*it).coef * pow(x, (*it).exp);
    return sum;
}

int main() {
    Polynomial a, b;
    cout << "輸入 a（項數 係數 次方 ...）：";
    cin >> a;
    cout << "輸入 b：";
    cin >> b;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a(2) = " << a.Evaluate(2) << endl;
    Polynomial c(a);
    cout << "複製建構子 c(a)：c = " << c << endl;
    c = b;
    cout << "賦值運算子 c = b：c = " << c << endl;
    Polynomial& r = c;
    c = r;
    cout << "自我賦值 c = c：c = " << c << endl;
    cout << "確認 a、b 沒被改到：a = " << a << "，b = " << b << endl;
    return 0;
}
```

## 效能分析

假設 `a` 有 m 項、`b` 有 n 項（都是指非零項的數量），`L` 代表串列目前的長度。

因為 `Chain` 有記著尾端指標 `last`，所以 `InsertBack` 不用從頭走到尾，是 O(1)。另外因為有 available-space list，`GetNode()` 不管是拿 `av` 的節點還是 `new` 一個新的，都是 O(1)，而且 `Clear()` 可以把整串節點一次還回去，也是 O(1)。

| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|------|-----------|-----------|------|
| `Chain()`、`Begin()`、`End()` | O(1) | O(1) | 只是拿一個節點或回傳 `ChainIterator` |
| `GetNode` | O(1) | O(1) | 從 `av` 拿第一個，沒有才 `new` |
| `InsertBack`、`Append` | O(1) | O(1) | 直接接在 `last` 後面 |
| `Clear`、解構子 | **O(1)** | O(1) | 整串接回 `av`，不用一個一個處理 |
| 複製建構子、`operator=` | O(L) | O(L) | 一個一個 `InsertBack`，每次 O(1) |
| `operator>>` | **O(n)** | O(n) | 讀 n 項，每項 `Append` 一次 |
| `operator<<` | O(項數) | O(1) | 走訪一遍 |
| `operator+` | **O(m + n)** | O(m + n) | 兩個 `ChainIterator` 各走一遍，不會回頭 |
| `operator-` | **O(m + n)** | O(m + n) | 變號 O(n)，再呼叫 `+` O(m + n) |
| `operator*` | **O
