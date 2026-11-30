# 41443101

作業三

# 題目：多項式類別（Polynomial）— 有 header node 的環狀鏈結串列

## 解題說明

這題要用 C++ 的 template 與環狀鏈結串列（circular linked list with header node）實作 `Polynomial` 類別，表示一元多項式，例如 `3x² - x + 5`。每一個節點存一項，有三個資料成員：`coef`（係數）、`exp`（指數）、`link`（指向下一個節點的指標）。

題目要求依序實作 `ChainNode`、`Chain`、`ChainIterator`、`Polynomial` 四個類別，`Polynomial` 要提供下列功能：

| 功能 | 說明 |
|------|------|
| `operator>>` | 輸入多項式 |
| `operator<<` | 輸出多項式 |
| 複製建構子 | 用另一個多項式初始化自己 |
| `operator=` | 指定運算子，把 `a` 的內容指定給 `*this` |
| 解構子 | 釋放所有節點 |
| `operator+` | 兩個多項式相加 |
| `operator-` | 兩個多項式相減 |
| `operator*` | 兩個多項式相乘 |
| `Evaluate(x)` | 把 x 代入，算出多項式的值 |

輸入格式是先給項數 n，再給 n 組「係數 指數」，且指數需由大到小。例如輸入 `3 3 2 -1 1 5 0` 代表 3x² - x + 5。

本次未實作加分項（Available Lists），所以節點不使用 available-space list，要新節點就直接 `new`，不要時直接 `delete`。

## 解題策略

### 資料結構：有 header node 的環狀鏈結串列

多項式的項數在執行前不知道，而且相加、相乘後項數還會變，所以用鏈結串列，只存係數不為 0 的項。例如 `3x² - x + 5` 存成：

```text
header → [3|2] → [-1|1] → [5|0] → 回到 header
```

- **環狀**：最後一個節點的 `link` 指回 header，所以走訪時遇到 header 就停，不用判斷 `NULL`。
- **header node**：header 本身不存資料，只是個起點。有了它，空串列也有節點（`header->link == header`），插入和走訪都不用特別處理空串列。
- **`last` 指標**：`Chain` 另外記錄最後一個節點（空串列時指向 header），尾端新增時不用從頭走到尾，可以直接接在 `last` 後面。
- **項目排序**：節點由指數大到小排列，加法就能像合併兩個排序好的串列一樣一次走完。

### 四個類別

1. **`ChainNode<T>`**：節點，存 `data` 與 `link`。
2. **`Chain<T>`**：有 header 的環狀串列，多記一個 `last` 指標指向最後一個節點，提供 `InsertBack`（尾端新增，O(1)）、`Clear`（刪除全部資料節點）、`Begin()`、`End()`，以及複製建構子、`operator=`、解構子。
3. **`ChainIterator<T>`**：迭代器，提供 `*`（取資料）、`++`（走下一個）、`!=`（比較）。`End()` 回傳 header，所以走訪的標準寫法是：
   ```cpp
   for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it)
   ```
4. **`Polynomial`**：內含一個 `Chain<Term>`，`Term` 是 `{coef, exp}`，所有多項式功能都靠這條串列完成。

### 加法：像合併兩個排序好的串列

兩個多項式的指數都已由大到小排好，用兩個迭代器 `ai`、`bi` 一起往後走，每次比指數：

- **指數一樣**：係數相加，兩個迭代器一起前進；如果和為 0，`Append` 會把它擋掉（不存）。
- **`ai` 的指數比較大**：先把 `ai` 這項放進結果，`ai` 前進。
- **`bi` 的指數比較大**：先把 `bi` 這項放進結果，`bi` 前進。

有一邊走完之後，另一邊剩下的直接接到結果後面。

### 減法：變號後相加

`a - b = a + (-b)`。先把 `b` 每一項的係數變成負的，做成新多項式 `neg`，再回傳 `*this + neg`。這樣就不用另外寫一份幾乎一樣的合併程式。

### 乘法：一項乘整個多項式，再累加

`a` 的每一項都乘上整個 `b`（係數相乘、指數相加），得到一個暫存多項式 `temp`，因為 `b` 本身已排好，`temp` 也自然是由大到小。再用 `result = result + temp` 累加到結果中，同次項的合併和係數為 0 的消除都交給 `operator+` 處理。例如 (x+1)(x−1) 會先得到 `x² − x`，再得到 `x − 1`，兩者相加時 `−x` 與 `x` 消掉，最後得到 `x² − 1`。

### 代入：逐項計算

`Evaluate(x)` 走訪每一項，算 `coef × x^exp`，全部加起來。

### 輸入與輸出

- **輸入**：先讀項數 n，再清空自己（`Clear`），然後每讀一組「係數 指數」就用 `Append` 放到串列尾端。係數為 0 的項直接略過。這裡假設使用者依題目要求，由大到小輸入指數。
- **輸出**：由第一項開始印。第一項若係數為負先印 `-`；後面的項依正負印 ` + ` 或 ` - `，再印係數的絕對值。係數為 1 時省略，指數為 0 時不印 `x`，指數為 1 時不印 `^1`。空多項式印 `0`。

### 三大函式（複製建構子、指定運算子、解構子）

`Chain` 內有用 `new` 配置的節點，所以一定要自己寫：

- **複製建構子**：先建立自己的 header（`last` 也指向 header），再把對方每個節點的資料一個一個 `InsertBack`（深層複製），不能只複製指標。
- **指定運算子**：先檢查 `this != &c`（避免自己指定給自己），再 `Clear()` 清掉舊節點（`last` 回到 header），最後逐一複製。
- **解構子**：`Clear()` 刪除所有資料節點，再 `delete header`。

`Polynomial` 的複製建構子與 `operator=` 直接呼叫 `Chain` 的版本；`Polynomial` 的解構子是空的，離開作用域時會自動呼叫 `Chain` 的解構子，節點就會被釋放。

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
    T& operator*() { return cur->data; }          // 取出資料
    ChainIterator<T>& operator++() {              // 往下一個節點
        cur = cur->link;
        return *this;
    }
    bool operator!=(const ChainIterator<T>& r) const { return cur != r.cur; }
};

template <class T>
class Chain {
public:
    ChainNode<T>* header;
    ChainNode<T>* last;           // 指向最後一個節點（空串列時指向 header）
    Chain() {
        header = new ChainNode<T>;
        header->link = header;    // 空串列：header 指向自己
        last = header;
    }

    Chain(const Chain<T>& c) {
        header = new ChainNode<T>;
        header->link = header;
        last = header;
        for (ChainNode<T>* p = c.header->link; p != c.header; p = p->link)
            InsertBack(p->data);
    }

    // 刪除所有資料節點（header 留著）
    void Clear() {
        ChainNode<T>* p = header->link;
        while (p != header) {
            ChainNode<T>* next = p->link;
            delete p;
            p = next;
        }
        header->link = header;
        last = header;
    }

    ~Chain() {
        Clear();
        delete header;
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
        ChainNode<T>* p = new ChainNode<T>;
        p->data = e;
        p->link = header;
        last->link = p;
        last = p;
    }

    ChainIterator<T> Begin() const { return ChainIterator<T>(header->link); }
    ChainIterator<T> End() const { return ChainIterator<T>(header); }
};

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
        }
        else {
            if (c < 0) os << " - ";
            else os << " + ";
        }
        int a = c;
        if (a < 0) a = -a;
        if (e == 0) {
            os << a;
        }
        else {
            if (a != 1) os << a;
            os << "x";
            if (e != 1) os << "^" << e;
        }
        isFirst = false;
    }
    if (isFirst) os << 0;      // 零多項式
    return os;
}

Polynomial Polynomial::operator+(const Polynomial& b) const {
    Polynomial c;
    ChainIterator<Term> ai = poly.Begin();
    ChainIterator<Term> bi = b.poly.Begin();
    while (ai != poly.End() && bi != b.poly.End()) {
        int ae = (*ai).exp, be = (*bi).exp;
        if (ae == be) {
            c.Append((*ai).coef + (*bi).coef, ae);   // 和為0會被擋掉
            ++ai;
            ++bi;
        }
        else if (ae > be) {
            c.Append((*ai).coef, ae);
            ++ai;
        }
        else {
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
    c = b;
    cout << "c = " << c << endl;
    return 0;
}
```

## 效能分析

設 a 有 m 項、b 有 n 項（指的是非零項的數量），`L` 表示串列目前的長度。

`Chain` 有記錄尾端指標 `last`，所以 `InsertBack` 不用走訪整條串列，是 O(1)。所有「一項一項放進結果」的函式因此都是線性的。

| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|------|-----------|-----------|------|
| `Chain()`、`Begin()`、`End()` | O(1) | O(1) | 只建立或回傳一個節點 |
| `InsertBack`、`Append` | O(1) | O(1) | 直接接在 `last` 後面 |
| `Clear`、解構子 | O(L) | O(1) | 每個節點 `delete` 一次 |
| 複製建構子、`operator=` | O(L) | O(L) | 逐一 `InsertBack`，每次 O(1) |
| `operator>>` | **O(n)** | O(n) | 讀 n 項，每項 `Append` 一次 |
| `operator<<` | O(項數) | O(1) | 走訪一遍 |
| `operator+` | **O(m + n)** | O(m + n) | 兩個迭代器各走一遍，不會回頭 |
| `operator-` | **O(m + n)** | O(m + n) | 變號 O(n)，再呼叫 `+` O(m + n) |
| `operator*` | **O(m²n)** | 最壞 O(mn) | 對 a 的每一項（m 次）：建 `temp` 需 O(n)，與結果相加、再複製最多 O(mn) |
| `Evaluate` | **O(m)** | O(1) | 每項算一次 `pow`，把 `pow` 當成常數時間 |

**乘法為什麼是 O(m²n)**：結果最多有 mn 項。迴圈共 m 次，每次要建 `temp`（O(n)），再做 `result + temp`（最多走 O(mn)），並把結果複製回 `result`（O(mn)），所以總共約 m × O(mn) = O(m²n)。

**`last` 指標的作用**：如果 `InsertBack` 每次都從 header 走到尾端，單次要 O(L)，`operator>>` 與 `operator+` 都會退化成 O(n²)、O((m+n)²)。多記一個 `last` 只要多一個指標，卻能把這些函式降回線性，代價是 `Clear()` 等地方要記得更新 `last`。

## 測試與驗證

### 測試案例

| 測試 | a | b | 想驗證什麼 |
|------|---|---|-----------|
| 一 | 3x² − x + 5 | 2x² + x | 一般情況 |
| 二 | x + 1 | x − 1 | 減法與乘法時同次項要相消 |
| 三 | 5x³ − 2 | −5x³ + 4x² + 7 | 負係數、指數不連續、最高次項相消 |
| 四 | 0（沒有任何項） | x + 1 | 空多項式 |
| 五 | 5 | 3 | 只有常數項 |
| 六 | x² + 1 | x² − 1 | 加法相消一項、乘法中間項相消 |
| 七 | x⁴ − 3x² + 6 | 2x | 兩邊項數差很多、缺項 |
| 八 | −x³ + 2x² | x³ − 2x² | 加法結果為 0、`operator-` 係數變號 |

### 測試輸出

每組輸入都是先輸入 a，再輸入 b，程式固定用 x = 2 計算 `a(2)`。最後一行 `c` 是測試複製建構子與 `operator=`（`c(a)` 之後再 `c = b`，所以 `c` 應該等於 `b`）。

測試一：

輸入：

```text
3 3 2 -1 1 5 0
2 2 2 1 1
```

輸出：

```text
a = 3x^2 - x + 5
b = 2x^2 + x
a + b = 5x^2 + 5
a - b = x^2 - 2x + 5
a * b = 6x^4 + x^3 + 9x^2 + 5x
a(2) = 15
c = 2x^2 + x
```

測試二：

輸入：

```text
2 1 1 1 0
2 1 1 -1 0
```

輸出：

```text
a = x + 1
b = x - 1
a + b = 2x
a - b = 2
a * b = x^2 - 1
a(2) = 3
c = x - 1
```

測試三：

輸入：

```text
2 5 3 -2 0
3 -5 3 4 2 7 0
```

輸出：

```text
a = 5x^3 - 2
b = -5x^3 + 4x^2 + 7
a + b = 4x^2 + 5
a - b = 10x^3 - 4x^2 - 9
a * b = -25x^6 + 20x^5 + 45x^3 - 8x^2 - 14
a(2) = 38
c = -5x^3 + 4x^2 + 7
```

測試四：

輸入：

```text
0
2 1 1 1 0
```

輸出：

```text
a = 0
b = x + 1
a + b = x + 1
a - b = -x - 1
a * b = 0
a(2) = 0
c = x + 1
```

測試五：

輸入：

```text
1 5 0
1 3 0
```

輸出：

```text
a = 5
b = 3
a + b = 8
a - b = 2
a * b = 15
a(2) = 5
c = 3
```

測試六：

輸入：

```text
2 1 2 1 0
2 1 2 -1 0
```

輸出：

```text
a = x^2 + 1
b = x^2 - 1
a + b = 2x^2
a - b = 2
a * b = x^4 - 1
a(2) = 5
c = x^2 - 1
```

測試七：

輸入：

```text
3 1 4 -3 2 6 0
1 2 1
```

輸出：

```text
a = x^4 - 3x^2 + 6
b = 2x
a + b = x^4 - 3x^2 + 2x + 6
a - b = x^4 - 3x^2 - 2x + 6
a * b = 2x^5 - 6x^3 + 12x
a(2) = 10
c = 2x
```

測試八：

輸入：

```text
2 -1 3 2 2
2 1 3 -2 2
```

輸出：

```text
a = -x^3 + 2x^2
b = x^3 - 2x^2
a + b = 0
a - b = -2x^3 + 4x^2
a * b = -x^6 + 4x^5 - 4x^4
a(2) = 0
c = x^3 - 2x^2
```

## 心得討論

### 這份作業學到的

**一、header node 讓空串列不用特別處理。** 一開始覺得多一個不放資料的節點很浪費，寫完才發現好處很大：空串列就是 `header->link == header`，插入、刪除、走訪都用同一套邏輯，不用另外判斷「串列是不是空的」。環狀的設計也讓走訪的結束條件變得很統一，就是「走回 header」。

**二、迭代器把走訪寫法統一了。** `Begin()` 回傳第一個資料節點，`End()` 回傳 header，所以不管是輸出、加法、乘法還是代入，都是同一種 `for (it = Begin(); it != End(); ++it)`，不用每個函式自己去碰指標。

**三、深層複製很重要。** `Chain` 裡有 `new` 出來的節點，所以一定要寫複製建構子、指定運算子和解構子。`Polynomial` 的 `operator+` 等函式回傳的是區域變數，會用到複製建構子；如果只複製指標，兩個物件會共用同一串節點，其中一個解構後另一個就會出問題。指定運算子裡的 `if (this != &c)` 也不能省，不然 `a = a` 時會先把自己清空，再從已經刪掉的節點複製。

**四、維持「由大到小排好」，加法就很簡單。** 輸入時要求使用者依指數由大到小輸入，這樣 `Append` 一項一項接在尾端，串列就自然是排好的。`operator+` 只要兩個迭代器一起往後走，不需要排序，也不需要回頭。

**五、減法和乘法都靠加法。** 減法是把 b 變號再相加；乘法是每一項乘上整個 b，再用加法累加。這樣同次項的合併、係數相消為 0 的處理都只寫在 `operator+` 一個地方，其他函式不用重複處理。

**六、尾端指標讓插入從 O(L) 變成 O(1)。** 一開始的 `InsertBack` 每次都從 header 走到最後一個節點，寫效能分析時才發現：`operator+` 雖然合併本身只要掃一遍，但每個結果項目都用 `Append` 放到尾端，整體會變成 O((m+n)²)。後來在 `Chain` 多加一個 `last` 指標，記錄最後一個節點，插入就直接接在 `last` 後面。要注意的是，只要會改變串列尾端的地方（建構子、複製建構子、`Clear()`、`InsertBack()`）都要記得更新 `last`，否則 `last` 會指到已經被刪除的節點。

### 這份程式的限制

- 輸入時假設指數已由大到小，程式不會自動排序，也不會合併重複的指數。
- 係數用 `int`，不支援小數係數。
- 沒有實作加分項（Available Lists），節點用 `new`/`delete` 管理。

## 申論及開發報告

### 這題用到的資料結構是環狀鏈結串列

多項式的項數在執行前不知道，使用者輸入才知道，而且相加、相乘之後項數還會再變，所以適合用動態的資料結構。鏈結串列每多一項只要 `new` 一個節點，不用像陣列那樣預先決定大小，也不需要搬移資料。

### 為什麼只存非零項

多項式常見的存法有兩種：

| 存法 | 做法 | 優點 | 缺點 |
|------|------|------|------|
| 稠密（每個次方一格） | `coef[i]` 存 xⁱ 的係數 | 取任一項係數很快 | 像 x¹⁰⁰⁰ + 1 只有兩項卻要用 1001 格 |
| 稀疏（只存非零項） | 每項存（係數，指數） | 空間只跟項數有關 | 找特定次方要花時間 |

這題的 `Term` 結構就是稀疏的做法。因為 `+`、`-`、`*`、`Evaluate`、輸出都是「從頭走到尾經過每一項」的操作，不需要隨機取特定次方，所以稀疏存法比較適合，空間隨項數成長而不是隨最高次方成長。

### 為什麼用環狀加 header node

| 設計 | 好處 |
|------|------|
| 環狀（最後節點指回 header） | 走訪結束條件統一為「回到 header」，不用判斷 `NULL` |
| header node | 空串列也有節點，插入與刪除不用特別處理空串列 |

兩者合起來讓 `Clear()`、`InsertBack()`、走訪都只要寫一種版本。

### 為什麼要維持「指數由大到小」

整個類別有一個不變條件：串列永遠由指數大到小排好，沒有係數為 0 的項。這個條件帶來三個好處：

1. **加法可以用雙迭代器合併。** 兩邊都排好，每次比兩個指數，只往前走不回頭，合併本身是 O(m + n)。
2. **輸出順序固定。** 照串列順序印就是標準寫法（高次在前）。
3. **乘法的暫存結果也是排好的。** 因為 `b` 排好，每一項乘上 `b` 得到的 `temp` 也由大到小，可以直接交給 `operator+` 合併。

### 為什麼乘法用「一項乘整個 b，再累加」

乘法的難處是：不同的兩項乘起來可能得到同樣的指數（例如 x² · 1 和 x · x），不能直接依序放進結果。我考慮過兩種做法：

| 做法 | 說明 |
|------|------|
| 全部乘出來，排序，再合併同次項 | 需要額外的排序，鏈結串列不方便排序 |
| 一項乘整個 b 得到 `temp`，用 `operator+` 累加 | `temp` 本身已排好，直接用現成的加法，合併與消去都自動處理 |

選第二種，因為不需要另外寫排序和合併，程式最短，也最不容易寫錯。代價是每一輪都要把結果和 `temp` 合併再複製一次，複雜度是 O(m²n)（見效能分析），但這題重點在於正確性與鏈結串列的操作，所以選擇簡單的寫法。

### 為什麼一定要寫三大函式

`Chain` 裡有指標 `header` 指向用 `new` 配置的節點。如果不寫複製建構子，編譯器預設的是「淺層複製」，兩個物件的 `header` 會指到同一串節點，其中一個物件被解構時把節點 `delete` 掉，另一個就變成懸空指標，再被解構時會重複釋放而當掉。所以：

- **複製建構子**：建立自己的 header，把對方每個節點的資料一個一個複製過來。
- **指定運算子**：先檢查自我指定，再 `Clear()` 掉舊節點，最後逐一複製。
- **解構子**：`Clear()` 刪除所有資料節點，再 `delete header`。

### 沒有實作 Available List 的原因與替代做法

題目的加分項是用一條 available-space list 回收節點，下次要新節點時先從裡面拿，沒有才 `new`。這份作業沒有做加分項，所以解構子和 `Clear()` 直接用 `delete` 把節點還給作業系統，要新節點時直接 `new`。功能上完全相同，只是不會重複利用節點。
