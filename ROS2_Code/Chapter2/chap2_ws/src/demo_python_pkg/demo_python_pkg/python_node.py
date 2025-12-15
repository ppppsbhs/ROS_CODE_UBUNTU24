import rclpy
from rclpy.node import Node

def main():
    rclpy.init()
    node = Node('python_node')
    node.get_logger().info('Hello python Node')
    node.get_logger().warn('Hallo python Node')
    rclpy.spin()
    rclpy.shutdown()