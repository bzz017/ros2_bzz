#include <iostream>
#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QString>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);  // 创建QApplication对象，用于处理命令行参数
    QWidget w;  // 创建QWidget对象，用于创建窗口
    w.setWindowTitle(QString("Hello Qt!"));  // 设置窗口标题
    QVBoxLayout layout(&w);  // 创建QVBoxLayout对象，用于布局窗口中的控件
    QLabel *label = new QLabel("Hello wsq!", &w);  // 创建QLabel对象，用于显示文本
    layout.addWidget(label);  // 将QLabel对象添加到QVBoxLayout对象中
    w.setLayout(&layout);  // 设置窗口的布局为QVBoxLayout对象
    w.show();  // 显示窗口
    return a.exec();  // 进入事件循环，等待用户交互
}
