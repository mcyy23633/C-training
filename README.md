# C-training

C 語言寫作練習的程式碼收藏。

## 摘要

本倉庫收錄 C 語言寫作練習的程式碼，分為 `C 寫作練習/` 與 `Coding/` 兩個資料夾：前者是依主題命名的練習程式，著重指標、記憶體、鏈結串列與排序演算法；後者是編號 1 到 8 的入門練習，照順序從基礎語法、函數、字串控制寫到溢位字元範例，另外放了上課簡報、Dev-C++ 安裝檔（[SourceForge 下載](https://sourceforge.net/projects/orwelldevcpp/files/Setup%20Releases/Dev-Cpp%205.11%20TDM-GCC%204.9.2%20Setup.exe/download)）與 ASCII 對照表。

## 關鍵字

C 語言；寫作練習；指標；鏈結串列；排序

## 背景

兩個資料夾的用途不同：`C 寫作練習/` 的練習程式依主題命名，題目較進階，著重指標、記憶體、鏈結串列與排序演算法；`Coding/` 是編號 1 到 8 的入門練習，照順序從基礎語法、函數、字串控制寫到溢位字元範例，另外放了上課簡報、Dev-C++ 安裝檔（[SourceForge 下載](https://sourceforge.net/projects/orwelldevcpp/files/Setup%20Releases/Dev-Cpp%205.11%20TDM-GCC%204.9.2%20Setup.exe/download)）與 ASCII 對照表。

## 內容

```text
C-training/
├── C 寫作練習/    依主題命名的練習程式（指標、鏈結串列、排序、字串）
├── Coding/        編號的入門練習與上課教材
└── .gitignore     忽略 *.exe
```

## 兩個資料夾的差別

- `C 寫作練習/`：依主題命名的練習程式，題目較進階，著重指標、記憶體、鏈結串列與排序演算法。
- `Coding/`：編號 1 到 8 的入門練習，照順序從基礎語法、函數、字串控制寫到溢位字元範例，另外放了上課簡報、Dev-C++ 安裝檔（[SourceForge 下載](https://sourceforge.net/projects/orwelldevcpp/files/Setup%20Releases/Dev-Cpp%205.11%20TDM-GCC%204.9.2%20Setup.exe/download)）與 ASCII 對照表。

## 使用方式

每個 `.c` 檔都是獨立的練習程式，用 gcc 或 Dev-C++ 編譯執行，例如：

```bash
gcc "C 寫作練習/99乘法表實作練習.c" -o 99乘法表
./99乘法表
```

## 研究流程圖、思維圖、時間表

```mermaid
flowchart TD
    A["C 語言寫作練習"] --> B["Coding 入門練習"]
    A --> C["C 寫作練習 進階主題"]
    B --> D["基礎語法"]
    B --> E["函數與字串控制"]
    B --> F["溢位字元範例"]
    C --> G["指標與記憶體"]
    C --> H["鏈結串列"]
    C --> I["排序與搜尋"]
    D --> J["用 gcc 或 Dev-C++ 編譯執行"]
    E --> J
    F --> J
    G --> J
    H --> J
    I --> J
```

```mermaid
mindmap
  root((C 語言寫作練習))
    Coding 入門練習
      基礎語法
      函數
      字串控制
      溢位字元
    C 寫作練習
      指標
      記憶體
      鏈結串列
      排序演算法
      字串
    教材
      上課簡報
      Dev-C++ 安裝檔（SourceForge 下載）
      ASCII 對照表
    編譯工具
      gcc
      Dev-C++
```

```mermaid
timeline
    title C 語言學習順序
    階段一 : 基礎語法入門
    階段二 : 函數與字串控制
    階段三 : 溢位字元範例
    階段四 : 指標與記憶體
    階段五 : 鏈結串列
    階段六 : 排序與搜尋演算法
```

## 結果

每個 `.c` 檔都是獨立的練習程式，用 gcc 或 Dev-C++ 編譯執行，例如 `gcc "C 寫作練習/99乘法表實作練習.c" -o 99乘法表`。本倉庫另以 `.gitignore` 忽略 `*.exe`。

## 小結

本倉庫以兩個資料夾收錄 C 語言練習程式：`Coding/` 為編號入門練習，`C 寫作練習/` 為依主題命名的進階練習，兩者皆以獨立的 `.c` 檔供 gcc 或 Dev-C++ 編譯執行。

## 參考資料

- 倉庫內資料夾與設定：`C 寫作練習/`、`Coding/`、`.gitignore`（忽略 `*.exe`）（檔內提及）

## 原文出處

本檔案未附原始貼文或外部原文連結。
