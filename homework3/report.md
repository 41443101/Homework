# 41443101

作業三

# 題目：多項式類別（Polynomial）— 有 header node 的環狀鏈結串列

## 解題說明

這題要我用 C++ 的 template 和環狀鏈結串列（有 header node 的那種）寫一個 `Polynomial` 類別，用來表示一元多項式，例如 `3x² - x + 5`。每個節點存一項，裡面有三個東西：`coef`（係數）、`exp`（指數）、`link`（指向下一個節點）。

題目要我依序寫 `ChainNode`、`Chain`、`ChainIterator`、`Polynomial` 四個類別，其中 `Polynomial` 要有這些功能：

| 功能 | 說明 |
|------|------|
| `operator>>` | 輸入多項式 |
| `operator<<` | 輸出多項式 |
| 複製建構子 | 用另一個多項式來初始化自己 |
| `operator=` | 指定運算子，把 `a` 的內容丟給 `*this` |
| 解構子 | 把所有節點釋放掉 |
| `operator+` | 兩個多項式相加 |
| `operator-` | 兩個多項式相減 |
| `operator*` | 兩個多項式相乘 |
| `Evaluate(x)` | 把 x 代進去，算出多項式的值 |

輸入格式是先給項數 n，再給 n 組「係數 指數」，而且指數要由大到小。例如 `3 3 2 -1 1 5 0` 就是 3x² - x + 5。

這次我沒有做加分項（Available Lists），所以要新節點就直接 `new`，不要的時候直接 `delete`。

## 解題策略

### 資料結構：有 header node 的環狀鏈結串列

多項式有幾項要等使用者輸入才知道，而且加完、乘完之後項數還會變，所以我選擇用鏈結串列，而且只存係數不是 0 的項。例如 `3x² - x + 5` 在記憶體裡長這樣：

```text
header → [3|2] → [-1|1] → [5|0] → 回到 header
```

這個設計有幾個重點：

- **環狀**：最後一個節點會指回 header，所以走訪的時候走回 header 就知道結束了，不用一直判斷 `NULL`。
- **header node**：header 自己不放資料，只是個起點。好處是就算串列是空的，也還是有一個節點在，所以插入和走訪都不用特別處理「空串列」。
- **`last` 指標**：`Chain` 另外記著最後一個節點在哪（空的時候就指向 header），這樣要在尾端新增時，直接接在 `last` 後面就好，不用從頭一路走到尾。
- **照指數由大到小排**：這樣加法就可以像合併兩個排好的串列一樣，一次掃完。

### 四個類別

1. **`ChainNode<T>`**：就是節點，存 `data` 和 `link`。
2. **`Chain<T>`**：有 header 的環狀串列。我多記了一個 `last` 指標，所以 `InsertBack`（尾端新增）是 O(1)。另外還有 `Clear`（清掉全部資料節點）、`Begin()`、`End()`，以及複製建構子、`operator=`、解構子。
3. **`ChainIterator<T>`**：迭代器，有 `*`（取資料）、`++`（走下一個）、`!=`（比較）。因為 `End()` 回傳的是 header，所以走訪串列的標準寫法是：
   ```cpp
   for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it)
   ```
4. **`Polynomial`**：裡面放一個 `Chain<Term>`，`Term` 就是 `{coef, exp}`，所有多項式的功能都是靠這條串列做出來的。

### 加法：像合併兩個排好的串列

兩個多項式都已經由大到小排好了，所以我用兩個迭代器 `ai`、`bi` 同時往後走，每次比一下指數：

- **指數一樣**：係數相加，兩個迭代器一起往前走。如果加起來是 0，`Append` 會直接把它擋掉，不會存進去。
- **`ai` 的指數比較大**：先把 `ai` 這項放進結果，然後 `ai` 往前走。
- **`bi` 的指數比較大**：先把 `bi` 這項放進結果，然後 `bi` 往前走。

有一邊先走完的話，另一邊剩下的就直接接到結果後面。

### 減法：把 b 變號再相加

`a - b` 其實就是 `a + (-b)`。所以我先把 `b` 每一項的係數變成負的，做成一個新的多項式 `neg`，再回傳 `*this + neg`。這樣就不用另外再寫一份跟加法幾乎一模一樣的程式。

### 乘法：一項乘整個多項式，再一個一個加起來

做法是這樣：`a` 的每一項都去乘整個 `b`（係數相乘、指數相加），得到一個暫時的多項式 `temp`。因為 `b` 本來就排好了，所以 `temp` 也自然是由大到小。然後用 `result = result + temp` 把它加到結果裡。同次項的合併和係數變 0 的消除，全部都交給 `operator+` 處理，我不用再另外寫。

舉個例子，(x+1)(x−1)：先乘出 `x² − x`，再乘出 `x − 1`，兩個加起來的時候 `−x` 和 `x` 剛好抵消，最後就是 `x² − 1`。

### 代入：一項一項算

`Evaluate(x)` 就是走訪每一項，算 `coef × x^exp`，全部加起來。

### 輸入與輸出

- **輸入**：先讀項數 n，再把自己清空（`Clear`），然後每讀到一組「係數 指數」就用 `Append` 接到尾端。係數是 0 的項會直接跳過。我假設使用者會照題目說的，由大到小輸入指數。
- **輸出**：從第一項開始印。第一項如果係數是負的，先印 `-`；後面的項看正負印 ` + ` 或 ` - `，然後印係數的絕對值。係數是 1 就不印出來，指數是 0 就不印 `x`，指數是 1 就不印 `^1`。如果多項式是空的就印 `0`。

### 三大函式（複製建構子、指定運算子、解構子）

`Chain` 裡面有用 `new` 出來的節點，所以這三個一定要自己寫：

- **複製建構子**：先建立自己的 header（`last` 也指向 header），再把對方的每個節點資料一個一個 `InsertBack` 進來。這樣是深層複製，不是只複製指標。
- **指定運算子**：先檢查 `this != &c`（避免自己指定給自己），再 `Clear()` 把舊的節點清掉（`last` 回到 header），最後再一個一個複製。
- **解構子**：先 `Clear()` 把所有資料節點刪掉，再 `delete header`。

`Polynomial` 的複製建構子和 `operator=` 直接呼叫 `Chain` 的版本就好。`Polynomial` 自己的解構子是空的，因為離開作用域的時候，裡面的 `Chain` 會自動呼叫它的解構子，節點就會被釋放掉。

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

假設 a 有 m 項、b 有 n 項（都是指非零項的數量），`L` 代表串列目前的長度。

因為 `Chain` 有記著尾端指標 `last`，所以 `InsertBack` 不用從頭走到尾，是 O(1)。這樣所有「一項一項放進結果」的函式，都可以維持線性時間。

| 函式 | 時間複雜度 | 空間複雜度 | 說明 |
|------|-----------|-----------|------|
| `Chain()`、`Begin()`、`End()` | O(1) | O(1) | 只是建一個節點或回傳指標 |
| `InsertBack`、`Append` | O(1) | O(1) | 直接接在 `last` 後面 |
| `Clear`、解構子 | O(L) | O(1) | 每個節點 `delete` 一次 |
| 複製建構子、`operator=` | O(L) | O(L) | 一個一個 `InsertBack`，每次 O(1) |
| `operator>>` | **O(n)** | O(n) | 讀 n 項，每項 `Append` 一次 |
| `operator<<` | O(項數) | O(1) | 走訪一遍 |
| `operator+` | **O(m + n)** | O(m + n) | 兩個迭代器各走一遍，不會回頭 |
| `operator-` | **O(m + n)** | O(m + n) | 變號 O(n)，再呼叫 `+` O(m + n) |
| `operator*` | **O(m²n)** | 最壞 O(mn) | a 的每一項（m 次）要建 `temp`（O(n)），再加到結果並複製，最多 O(mn) |
| `Evaluate` | **O(m)** | O(1) | 每項算一次 `pow`，把 `pow` 當成常數時間 |

**乘法為什麼是 O(m²n)？** 結果最多會有 mn 項。迴圈總共跑 m 次，每次要建 `temp`（O(n)），再做 `result + temp`（最多走 O(mn)），還要把結果複製回 `result`（O(mn))，所以總共大約是 m × O(mn) = O(m²n)。

**`last` 指標到底差在哪？** 如果 `InsertBack` 每次都要從 header 走到尾端，單次就是 O(L)，那 `operator>>` 和 `operator+` 就會變成 O(n²) 和 O((m+n)²)。多記一個 `last` 指標，成本只是多一個變數，卻能讓這些函式都變回線性。代價是 `Clear()` 這類會動到尾端的地方，要記得一起更新 `last`。

## 測試與驗證

### 測試案例

| 測試 | a | b | 想驗證什麼 |
|------|---|---|-----------|
| 一 | 3x² − x + 5 | 2x² + x | 一般情況 |
| 二 | x + 1 | x − 1 | 減法與乘法時，同次項要能抵消 |
| 三 | 5x³ − 2 | −5x³ + 4x² + 7 | 負係數、指數不連續、最高次項抵消 |
| 四 | 0（沒有任何項） | x + 1 | 空多項式 |
| 五 | 5 | 3 | 只有常數項 |
| 六 | x² + 1 | x² − 1 | 加法抵消一項、乘法中間項抵消 |
| 七 | x⁴ − 3x² + 6 | 2x | 兩邊項數差很多、有缺項 |
| 八 | −x³ + 2x² | x³ − 2x² | 加法結果為 0、減法係數要變號 |

### 測試輸出

每組輸入都是先輸入 a，再輸入 b，程式固定用 x = 2 去算 `a(2)`。最後一行的 `c` 是拿來測複製建構子和 `operator=` 的（先 `c(a)`，再 `c = b`，所以 `c` 最後應該要等於 `b`）。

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

### 這份作業我學到的

**一、header node 其實很好用。** 一開始我覺得多放一個不存資料的節點很浪費，寫完才發現它幫了我很大的忙：空串列就是 `header->link == header`，插入、刪除、走訪都能用同一套寫法，不用另外判斷「現在是不是空的」。環狀的設計也讓結束條件變得很統一，就是「走回 header 就停」。

**二、迭代器讓走訪的寫法變得一致。** `Begin()` 回傳第一個資料節點，`End()` 回傳 header，所以不管是輸出、加法、乘法還是代入，全部都是同一種 `for (it = Begin(); it != End(); ++it)`，不用每個函式自己去碰指標，比較不容易寫錯。

**三、深層複製真的不能省。** `Chain` 裡面有 `new` 出來的節點，所以複製建構子、指定運算子、解構子一定要自己寫。像 `operator+` 這種回傳區域變數的函式，就會用到複製建構子；如果只複製指標，兩個物件會共用同一串節點，一個先解構之後，另一個就會出問題。指定運算子裡的 `if (this != &c)` 也不能省，不然寫 `a = a` 的時候，會先把自己清空，再從已經被刪掉的節點複製。

**四、維持「由大到小排好」，加法就變得很簡單。** 我要求使用者照指數由大到小輸入，這樣 `Append` 一項一項接在尾端，串列自然就是排好的。`operator+` 只要兩個迭代器一起往後走就好，不用排序，也不用回頭。

**五、減法和乘法都靠加法。** 減法是把 b 變號再相加；乘法是每一項乘整個 b，再用加法累加。這樣同次項合併、係數抵消變 0 的處理，只需要寫在 `operator+` 一個地方，其他函式都不用重複處理，我覺得這樣很省事。

**六、尾端指標讓插入從 O(L) 變成 O(1)。** 我一開始的 `InsertBack` 是每次都從 header 走到最後一個節點，後來寫效能分析才發現問題：`operator+` 雖然合併本身只要掃一遍，但每放一項進結果就要走到尾端，整體就變成 O((m+n)²) 了。所以後來我在 `Chain` 多加一個 `last` 指標，記錄最後一個節點，插入就直接接在後面。要小心的是，只要會動到尾端的地方（建構子、複製建構子、`Clear()`、`InsertBack()`）都要記得更新 `last`，不然它會指到已經被刪掉的節點。

### 這份程式的限制

- 輸入時我假設指數已經由大到小，程式不會幫忙排序，也不會合併重複的指數。
- 係數用 `int`，所以不支援小數係數。
- 沒有做加分項（Available Lists），節點是用 `new` 和 `delete` 管理。

## 申論及開發報告

### 這題用到的資料結構是環狀鏈結串列

多項式有幾項要等使用者輸入才知道，而且相加、相乘之後項數還會再變，所以比較適合用動態的資料結構。鏈結串列每多一項只要 `new` 一個節點，不用像陣列一樣要先決定大小，也不用搬資料。

### 為什麼只存非零項

多項式常見的存法有兩種：

| 存法 | 做法 | 優點 | 缺點 |
|------|------|------|------|
| 稠密（每個次方一格） | `coef[i]` 存 xⁱ 的係數 | 要取任一項的係數很快 | 像 x¹⁰⁰⁰ + 1 只有兩項，卻要用到 1001 格 |
| 稀疏（只存非零項） | 每一項存（係數，指數） | 空間只跟項數有關 | 要找特定次方比較花時間 |

這題的 `Term` 結構用的就是稀疏的做法。因為 `+`、`-`、`*`、`Evaluate`、輸出，都是「從頭走到尾，經過每一項」的操作，並不需要隨機去取某個次方，所以稀疏存法比較適合，空間也是跟著項數成長，而不是跟著最高次方成長。

### 為什麼用環狀加 header node

| 設計 | 好處 |
|------|------|
| 環狀（最後節點指回 header） | 走訪的結束條件統一成「回到 header」，不用判斷 `NULL` |
| header node | 空串列也有節點，插入和刪除不用特別處理空串列 |

兩個搭配起來，`Clear()`、`InsertBack()`、走訪都只要寫一種版本就好。

### 為什麼要維持「指數由大到小」

整個類別有一個一直要遵守的規則：串列永遠是由指數大到小排好的，而且沒有係數為 0 的項。這個規則有三個好處：

1. **加法可以用雙迭代器直接合併。** 兩邊都排好，每次比一下指數，只往前走不回頭，合併本身是 O(m + n)。
2. **輸出的順序固定。** 照串列順序印出來，就是標準寫法（高次在前）。
3. **乘法的暫存結果也是排好的。** 因為 `b` 是排好的，所以每一項乘上 `b` 得到的 `temp` 也是由大到小，可以直接交給 `operator+` 去合併。

### 為什麼乘法用「一項乘整個 b，再累加」

乘法比較麻煩的地方是：不同的兩項乘起來，可能會得到一樣的指數（例如 x² · 1 和 x · x），不能直接依序塞進結果。我有想過兩種做法：

| 做法 | 說明 |
|------|------|
| 全部乘出來，排序，再合併同次項 | 要多寫排序，而且鏈結串列不太好排序 |
| 一項乘整個 b 得到 `temp`，再用 `operator+` 累加 | `temp` 本身已經排好，直接用現成的加法，合併和消去都會自動處理 |

我選了第二種，因為不用另外寫排序和合併，程式最短，也最不容易寫錯。代價是每一輪都要把結果和 `temp` 合併再複製一次，複雜度是 O(m²n)（見效能分析）。不過這題的重點是正確性和鏈結串列的操作，所以我選擇比較簡單的寫法。

### 為什麼一定要寫三大函式

`Chain` 裡有指標 `header`，指向用 `new` 出來的節點。如果不自己寫複製建構子，編譯器預設的是「淺層複製」，兩個物件的 `header` 會指到同一串節點。這樣其中一個物件解構的時候把節點 `delete` 掉，另一個物件就變成懸空指標，之後再解構一次就會重複釋放，程式就會當掉。所以：

- **複製建構子**：建立自己的 header，再把對方的每個節點資料一個一個複製過來。
- **指定運算子**：先檢查是不是自己指定給自己，再 `Clear()` 掉舊的節點，最後逐一複製。
- **解構子**：`Clear()` 刪除所有資料節點，再 `delete header`。

### 沒有做 Available List 的原因與替代做法

題目的加分項是用一條 available-space list 來回收節點，下次要新節點的時候，先從裡面拿，沒有才去 `new`。這次作業我沒有做加分項，所以解構子和 `Clear()` 都是直接用 `delete` 把節點還給作業系統，要新節點就直接 `new`。功能上完全一樣，只是不會重複利用節點而已。
