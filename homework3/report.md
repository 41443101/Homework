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
3. **`ChainIterator<T>`**：迭代器，內部存 `cur` 指標，支援 `*`（取資料參考）、`++`（前置遞增走下一個）、`!=`（比較）。因為 `End()` 回傳的是 `header`，所以走訪串列的標準寫法是：
   ```cpp
   for (ChainIterator<Term> it = x.poly.Begin(); it != x.poly.End(); ++it)
