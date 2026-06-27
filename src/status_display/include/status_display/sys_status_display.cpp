#include <qcoreapplication.h>
#include <rclcpp/rclcpp.hpp>
#include <QApplication>
#include <QLabel>
#include <QString>
#include <qstringliteral.h>
#include <status_interfaces/msg/system_status.hpp>
#include <iostream>
#include <thread>
using namespace std;

using SystemStatus = status_interfaces::msg::SystemStatus;

class SystemStatusDisplay : public rclcpp::Node
{
    rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;
    QLabel* label_;

public:
    SystemStatusDisplay(const string& name) : Node(name) {
        label_ = new QLabel("Hello wsq!");  // 创建标签
        subscription_ = create_subscription<SystemStatus>(
            "sys_status_topic", 10,
            std::bind(&SystemStatusDisplay::on_system_status, this, std::placeholders::_1)
        );
        label_->setText(getMessage(std::make_shared<SystemStatus>()));
        label_->show();
    }

    void on_system_status(const SystemStatus::SharedPtr msg) {
        QString message = getMessage(msg);  // 获取系统状态消息
        QMetaObject::invokeMethod(
    label_,                    // ① 要操作的对象
    "setText",                 // ② 要调用的方法名
    Qt::QueuedConnection,      // ③ 调用方式（异步）
    Q_ARG(QString, message)    // ④ 方法的参数
);
    }

private:
    QString getMessage(const SystemStatus::SharedPtr msg) {
        QString show_str = QString(
            "===========可视化系统状态信息===============\n"
            "数据时间： %1.%2\n"
            "主机名称： %3\n"
            "cpu使用率： %4%\n"
            "内存使用率： %5%\n"
            "内存总大小： %6\n"
            "内存可用大小： %7\n"
            "网络发送数据总量： %8\n"
            "网络数据接受总量： %9\n"
        ).arg(msg->stamp.sec)
         .arg(msg->stamp.nanosec)
         .arg(QString::fromStdString(msg->host_name))
         .arg(msg->cpu_percent)
         .arg(msg->memory_percent)
         .arg(msg->memory_total)
         .arg(msg->memory_available)
         .arg(msg->net_sent)
         .arg(msg->net_recv);
        return show_str;
    }
};

void spin_thread_func(rclcpp::Node::SharedPtr node) {
    rclcpp::spin(node);
}

#include "sys_status_display.moc"

int main(int argc, char **argv)
{
    QApplication a(argc, argv);
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SystemStatusDisplay>("system_status_display");    
    thread spin_thread(spin_thread_func, node);
    spin_thread.detach();
    return a.exec();
}