import rclpy
from rclpy.node import Node
from demo_python_pkg.person_node import PersonNode

class WriterNode(PersonNode):
    def __init__(self,node_name:str, name:str, age:int,book: str):
        super().__init__(node_name, name,age)
        self.book = book

def main():
    rclpy.init()
    node = WriterNode('ii','Wangxi','25','illegal')
    node.eat('ManTou')
    rclpy.spin(node)
    rclpy.shutdown()