#include <qcoreapplication.h>
#include <rclcpp/rclcpp.hpp>
#include <QApplication>
#include <QLabel>
#include <QString>
#include <qstringliteral.h>
#include <sstream>
#include <status_interfaces/msg/system_status.hpp>
#include <iostream>
using namespace std;

using SystemStatus = status_interfaces::msg::SystemStatus;

class SystemStatusDisplay : public rclcpp::Node
{
    rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;
    QLabel* label_;  // 标签指针
    QString message_;  // 系统状态消息

public:
    SystemStatusDisplay(const std::string& name) : Node(name) {
        label_ = new QLabel("Hello wsq!");  // 创建标签
        subscription_ = create_subscription<SystemStatus>("sys_status_topic", 10, 
        [this](const SystemStatus::SharedPtr msg) {
            label_->setText(getMessage(msg));
        });
        label_->setText(getMessage(std::make_shared<SystemStatus>()));
        label_->show();
    }
        // builtin_interfaces/Time stamp # 记录时间戳，stamp这个字段的名字，用来访问时间戳
        // string host_name # 主机名字
        // float32 cpu_percent # cpu使用率
        // float32 memory_percent # 内存使用率
        // float32 memory_total # 内存总大小
        // float32 memory_available # 内存可用大小
        // float64 net_sent # 网络发送数据总量 1MB=8Mb
        // float64 net_recv # 网络数据接受总量 MB

private:
    QString getMessage(const SystemStatus::SharedPtr msg) {
        stringstream show_str;
        show_str <<"===========可视化系统状态信息==============="<<endl;
        show_str << "数据时间： " << msg->stamp.sec << "." << msg->stamp.nanosec << endl;
        show_str << "主机名字： " << msg->host_name << endl;
        show_str << "cpu使用率： " << msg->cpu_percent << endl;
        show_str << "内存使用率： " << msg->memory_percent << endl;
        show_str << "内存总大小： " << msg->memory_total << endl;
        show_str << "内存可用大小： " << msg->memory_available << endl;
        show_str << "网络发送数据总量： " << msg->net_sent << endl;
        show_str << "网络数据接受总量： " << msg->net_recv << endl;
        return QString::fromStdString(show_str.str());
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    QApplication a(argc, argv);
    auto node = std::make_shared<SystemStatusDisplay>("system_status_display");    
    thread spin_thread([&node]() {
        rclcpp::spin(node);
    });
    spin_thread.detach();
    // QLabel *label = new QLabel("Hello wsq!");
    // QString message =QString::fromStdString("Hello qt!");
    // label->setText(message);
    // label->show();
    //ggg
    return a.exec();
}
