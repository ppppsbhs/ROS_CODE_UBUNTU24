import rclpy
from rclpy.node import Node

class PersonNode(Node):
    def __init__(self,node_name: str, name_value: str, age_value: int) -> None:
        super().__init__(node_name)
        self.name = name_value
        self.age = age_value

    def eat(self,food_name: str):
        self.get_logger().info(f"{self.name},{self.age},{food_name}")
    
def main():
    rclpy.init()
    node = PersonNode('hh','ZhangSan',18)
    node.eat('Cola')
    rclpy.spin(node)
    rclpy.shutdown()
