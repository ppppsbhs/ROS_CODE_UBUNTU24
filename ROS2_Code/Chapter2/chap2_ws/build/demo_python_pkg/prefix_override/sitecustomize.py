import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/jj/ROS2_Code/Chapter2/chap2_ws/install/demo_python_pkg'
