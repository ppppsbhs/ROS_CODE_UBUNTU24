import rclpy
from rclpy.node import Node
from tf2_ros import TransformBroadcaster # 静态坐标发布器
from geometry_msgs.msg import TransformStamped
from tf_transformations import quaternion_from_euler
import math

class TfBroadcaster(Node):
    def __init__(self):
        super().__init__('static_tf_broadcaster')
        self.broadcaster = TransformBroadcaster(self)
        self.timer_ = self.create_timer(0.01, self.publish_tf)
        #self.publish_static_tf()

    def publish_tf(self):
        transform = TransformStamped()
        transform.header.frame_id = 'camera_link'
        transform.child_frame_id = 'bottle_link'
        transform.header.stamp = self.get_clock().now().to_msg()

        transform.transform.translation.x = 0.2 
        transform.transform.translation.y = 0.3
        transform.transform.translation.z = 0.5

        # 欧辣椒 四元素
        q = quaternion_from_euler(0, 0, 0)
        # 旋转部分进行赋值
        transform.transform.rotation.x = q[0]
        transform.transform.rotation.y = q[1]
        transform.transform.rotation.z = q[2]
        transform.transform.rotation.w = q[3]
        #静态坐标发布
        self.broadcaster.sendTransform(transform)
        self.get_logger().info(f'发布TF: {transform}')

def main():
    rclpy.init()
    node = TfBroadcaster()
    rclpy.spin(node)
    rclpy.shutdown()