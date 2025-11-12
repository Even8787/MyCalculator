// mainwindow.cpp
#include "mainwindow.h"

// 包含所有我們會用到的 UI 元件
// 我們在 .h 檔案中只用了 "前向宣告"，
// 在 .cpp 檔案中才需要 #include 完整的定義
#include <QLineEdit>     // 顯示框
#include <QPushButton>   // 按鈕
#include <QGridLayout>   // 格子佈局
#include <QVBoxLayout>   // 垂直佈局
#include <QWidget>       // 基礎元件 (用來當作中央容器)
#include <QJSEngine>     // JavaScript 引擎 (用來計算)
#include <QFont>         // 字型
#include <cstring>       // C-style 字串函式 (用來 strcmp)

// 這是建構函式 (Constructor)，UI 都在這裡建立
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // --- 步驟二：建立介面 (UI) ---

    this->setWindowTitle("我的計算機 (C++ Qt)");
    this->setFixedSize(400, 550); // 固定視窗大小

    // 1. 建立一個 "中央" 的 Widget，用來容納所有東西
    // 在 QMainWindow 中，我們需要一個 central widget
    QWidget *centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    // 2. 建立顯示框 (QLineEdit)
    // 我們在 .h 檔案中宣告了 display，現在在 .cpp 中 "new" (實例化) 它
    display = new QLineEdit();
    display->setReadOnly(true); // 設定為唯讀
    display->setFont(QFont("Arial", 28, QFont::Bold)); // 設定字型
    display->setAlignment(Qt::AlignRight); // 文字靠右對齊
    display->setMinimumHeight(70); // 設定最小高度

    // 3. 建立 QGridLayout (格子佈局)
    QGridLayout *gridLayout = new QGridLayout();

    // 4. 【修正】定義按鈕佈局 (完全符合你的作業手繪圖)
    //    第一排: ← / * -
    //    第二排: 7 8 9 +
    //    第三排: 4 5 6 + (佔位)
    //    第四排: 1 2 3 =
    //    第五排: 0 0 . = (佔位)
    const char* buttons[5][4] = {
        { "←", "/", "*", "-" },
        { "7", "8", "9", "+" },
        { "4", "5", "6", nullptr }, // + 會佔用 (1,3) 和 (2,3)
        { "1", "2", "3", "=" },
        { "0", nullptr, ".", nullptr } // 0 會佔用 (4,0) 和 (4,1) ; = 會佔用 (3,3) 和 (4,3)
    };

    // 5. 【修正】用迴圈建立按鈕 (已修復邏輯衝突)
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 4; ++c) {
            // 跳過所有空位置 (nullptr)
            if (buttons[r][c] == nullptr) continue;

            const char* text = buttons[r][c];
            QPushButton *btn = new QPushButton(text);
            btn->setFont(QFont("Arial", 18));

            // 讓按鈕自動填滿所在的格子
            btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            // --- 步驟四：連接邏輯 (Signals & Slots) ---
            connect(btn, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
            // -------------------------------------------

            // 6. 【修正】處理跨欄或跨列
            int rowSpan = 1;
            int colSpan = 1;

            if (strcmp(text, "+") == 0) {
                rowSpan = 2; // "+" 從 (1,3) 開始，佔 2 列 (R1, R2)
            } else if (strcmp(text, "=") == 0) {
                rowSpan = 2; // "=" 從 (3,3) 開始，佔 2 列 (R3, R4)
            } else if (strcmp(text, "0") == 0) {
                colSpan = 2; // "0" 從 (4,0) 開始，佔 2 欄 (C0, C1)
            }

            // 將按鈕加入格子 (元件, 列, 欄, 佔幾列, 佔幾欄)
            gridLayout->addWidget(btn, r, c, rowSpan, colSpan);

            // 如果 "0" 佔了 2 欄，迴圈的 c (欄) 就要多跳一格
            if (colSpan > 1) {
                c++;
            }
        }
    }

    // 7. 建立一個 "主" 佈局 (垂直佈局)，把顯示框和格子們放進去
    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addWidget(display);   // 上方是顯示框
    mainLayout->addLayout(gridLayout); // 下方是按鈕格子

    // 8. 把這個主佈局套用到我們的 centralWidget 上
    centralWidget->setLayout(mainLayout);
}

// 這是解構函式 (Destructor)，Qt 會自動處理記憶體，通常不用寫
MainWindow::~MainWindow()
{
}


// --- 步驟三：核心邏輯 (大腦) ---
// 這是我們的 "插槽" 函式
// 所有按鈕的 clicked() 訊號都會被送到這裡
void MainWindow::onButtonClicked()
{
    // 'sender()' 函式會回傳是 "哪一個" 物件 (按鈕) 觸發了這個訊號
    // 我們把它轉型 (cast) 成 QPushButton*
    QPushButton *button = qobject_cast<QPushButton*>(sender());

    // 取得按鈕上的文字
    QString buttonText = button->text();

    if (buttonText == "C") {
        // [註] 你雖然沒有 C 按鈕了，但這段邏輯留著不會怎樣
        display->clear();
    }
    else if (buttonText == "←") {
        // 退格 (Backspace)
        display->backspace();
    }
    else if (buttonText == "=") {
        // 計算
        try
        {
            // Qt 使用 QJSEngine 來執行 JavaScript 語法
            QJSEngine engine;

            // 取得顯示框的文字並交給 JS 引擎去 "evaluate" (計算)
            // QJSEngine 天生就支援浮點數
            QJSValue result = engine.evaluate(display->text());

            if (result.isError() || result.isUndefined() || result.isNull()) {
                // 如果計算出錯 (例如 1+/5 或 1/0)
                display->setText("Error");
            } else {
                // 顯示結果
                display->setText(result.toString());
            }if (result.isError() || result.isUndefined() || result.isNull()) {
                // 如果計算出錯 (例如 1+/5 或 1/0)
                display->setText("Error");
            } else {
                // 【修正】顯示結果

                // 1. 先把 QJSValue 轉成 C++ 的 double 數字
                double numResult = result.toNumber();

                // 2. 使用 QString::number 來格式化 double
                //    'g' 代表 "general" (通用) 格式
                //    15 是 Qt 預設的最大精確度，它會自動處理掉尾數的 . ...0004
                display->setText(QString::number(numResult, 'g', 15));
            }
        }
        catch (...)
        {
            // 捕捉其他可能的 C++ 錯誤
            display->setText("Error");
        }
    }
    else {
        // 其他按鈕 (數字, 運算子, 小數點)
        // 把按鈕文字附加到顯示框的最後面

        // 避免在 "Error" 後面繼續輸入
        if (display->text() == "Error") {
            display->clear();
        }
        display->setText(display->text() + buttonText);
    }
}
