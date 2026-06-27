import rclpy
from status_interfaces.msg import SystemStatus
from rclpy.node import Node
import psutil  # 导入psutil模块，用于获取系统信息
import platform  # 导入platform模块，用于获取系统信息

class SysStatusPublisher(Node):
    def __init__(self,node_name) -> None:
        super().__init__(node_name)
        self.publisher_ = self.create_publisher(SystemStatus, 'sys_status_topic', 10)
        self.timer = self.create_timer(1.0, self.timer_callback)  # 创建定时器，用于发布系统状态
    
    def timer_callback(self):
        cpu_percent = psutil.cpu_percent(interval=1)  # 获取CPU占用率，单位为百分比
        print(f"CPU占用率: {cpu_percent}%")
        memory_percent = psutil.virtual_memory().percent  # 获取内存占用率，单位为百分比
        print(f"内存占用率: {memory_percent}%")
        net_io = psutil.net_io_counters()  # 获取网络IO统计信息
        print(f"网络IO统计信息: {net_io}")
        
        # builtin_interfaces/Time stamp # 记录时间戳，stamp这个字段的名字，用来访问时间戳
        # string host_name # 主机名字
        # float32 cpu_percent # cpu使用率
        # float32 memory_percent # 内存使用率
        # float32 memory_total # 内存总大小
        # float32 memory_available # 内存可用大小
        # float64 net_sent # 网络发送数据总量 1MB=8Mb
        # float64 net_recv # 网络数据接受总量 MB
        msg = SystemStatus()
        msg.stamp = self.get_clock().now().to_msg() # 设置消息时间戳为当前时间
        msg.host_name = platform.node()  # 主机名
        msg.cpu_percent = cpu_percent  # CPU占用率
        msg.memory_percent = memory_percent  # 内存占用率
        msg.memory_total = float(psutil.virtual_memory().total) / 1024 / 1024 
        msg.memory_available = float(psutil.virtual_memory().available) / 1024 / 1024 
        msg.net_sent = net_io.bytes_sent / 1024 / 1024  # 网络发送数据总量，单位为MB
        msg.net_recv = net_io.bytes_recv / 1024 / 1024  # 网络数据接受总量，单位为MB
    
        self.get_logger().info(f"Published SystemStatus: {msg}")
        self.publisher_.publish(msg)

def main():
    rclpy.init()
    node = SysStatusPublisher('sys_status_publisher')
    rclpy.spin(node)
    rclpy.shutdown()