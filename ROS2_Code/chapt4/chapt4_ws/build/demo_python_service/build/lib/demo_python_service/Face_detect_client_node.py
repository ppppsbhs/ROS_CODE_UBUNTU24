import rclpy
from rclpy.node import Node
from chapt4_interfaces.srv import FaceDetector
import face_recognition
import cv2
from ament_index_python.packages import get_package_share_directory
import os
from cv_bridge import CvBridge
import time
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import Parameter, ParameterValue, ParameterType

class FaceDetectClientNode(Node):
    def __init__(self):
        super().__init__('face_detect_client_node')
        self.bridge = CvBridge()
        self.default_image_path = os.path.join(get_package_share_directory('demo_python_service'), 'resource/test1.jpg')
        self.get_logger().info("人脸检测客户端已启动")
        self.client = self.create_client(FaceDetector, 'face_detect')
        self.image = cv2.imread(self.default_image_path)

    def call_set_parameters(self, parameters):
        # 调用服务，修改参数
        # 创建客户端
        update_param_client = self.create_client(SetParameters, '/face_detect_node/set_parameters')
        while update_param_client.wait_for_service(timeout_sec=1) is False:
            self.get_logger().info('等待参数更新服务服务上线')

        # 创建request
        request = SetParameters.Request()
        request.parameters = parameters

        # 调用服务端，更新参数
        future = update_param_client.call_async(request)
        rclpy.spin_until_future_complete(self, future)
        response = future.result()
        return response

    def update_detect_modell(self, model='hog'):
        # 调用call_set_parameters更新服务端的参数
        # 创建参数对象
        param = Parameter()
        param.name = 'model'
        
        # 赋值
        param_value = ParameterValue()
        param_value.string_value = model
        param_value.type = ParameterType.PARAMETER_STRING
        param.value = param_value

        # 请求更新参数
        response = self.call_set_parameters([param])
        for result in response.results:
            self.get_logger().info(f"设置参数结果:{result.successful} {result.reason}")

    def send_request(self):
        # 判断服务端是否在线
        while self.client.wait_for_service(timeout_sec=1.0) is False:
            self.get_logger().info('等待服务端上线')
        
        # 构造request
        request = FaceDetector.Request()
        request.image = self.bridge.cv2_to_imgmsg(self.image)

        # 发送请求并等待处理完成
        future = self.client.call_async(request) # future并没有包含响应结果，需要等待服务端处理完成
        rclpy.spin_until_future_complete(self,future) # 等待服务端 返回响应
        response = future.result() # 获取响应
        self.get_logger().info(f'接收到响应，共有{response.number}张人脸，耗时{response.use_time}')
        #self.show_response(response)
    
    def show_response(self, response):
        for i in range(response.number):
            top = response.top[i]
            right = response.right[i]
            bottom  = response.bottom[i]
            left = response.left[i]
            cv2.rectangle(self.image, (left,top), (right, bottom), (255, 0, 0), 4)
       # cv2.imshow('Face Detecte Result', self.image)
        #cv2.waitKey(0)


def main():
    rclpy.init()
    node = FaceDetectClientNode()
    node.update_detect_modell('hog')
    node.send_request()
    node.update_detect_modell('cnn')
    node.send_request()
    rclpy.spin(node)
    rclpy.shutdown()