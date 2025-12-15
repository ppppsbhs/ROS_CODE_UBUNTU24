import face_recognition
import cv2
import os

# 获取功能包绝对路径
from ament_index_python.packages import get_package_share_directory

def main():
    # 获取图片真实路径
    default_image_path = os.path.join(get_package_share_directory('demo_python_service'), 'resource/default.jpg')

    image = cv2.imread(default_image_path)
    face_location = face_recognition.face_locations(image, number_of_times_to_upsample=1, model='hog')
    print(f"图片路径{default_image_path}")

    # 绘制人脸边框
    for top, right, bottom, left in face_location:
        cv2.rectangle(image, (left,top), (right, bottom), (255, 0, 0), 4)
    
    cv2.imshow('Face Detected', image)
    cv2.waitKey(0)