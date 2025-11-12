// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
class QLineEdit;
class QGridLayout;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onButtonClicked(); // 這是我們唯一需要的 "插槽"，所有按鈕都會連到這裡

private:
    QLineEdit *display;
};
#endif // MAINWINDOW_H
