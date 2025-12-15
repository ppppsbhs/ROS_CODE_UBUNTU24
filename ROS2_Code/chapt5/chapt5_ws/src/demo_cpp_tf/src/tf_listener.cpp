#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h" // 提供tf2四元素类
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp" // 消息类型转换函数
#include "tf2_ros/transform_listener.h" // 坐标监听类
#include "chrono"
#include "tf2_ros/buffer.h" // 提供buffer
#include "tf2/utils.h" // 四元素转欧辣椒
using namespace std::chrono_literals; // s ms

class TFListener: public rclcpp::Node
{
private:
    std::shared_ptr<tf2_ros::TransformListener> broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::shared_ptr<tf2_ros::Buffer> buffer_;
public:
    TFListener() : Node("tf_listener")
    {
        buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        this->broadcaster_ = std::make_shared<tf2_ros::TransformListener>(*buffer_, this);
        timer_ = this->create_wall_timer(100ms, std::bind(&TFListener::getTransform, this));
    }

    void getTransform()
    {
        try
        {
            // 查询坐标关系
            const auto transform = buffer_->lookupTransform(
                "base_link",
                "target_point",
                this->get_clock()->now(), rclcpp::Duration::from_seconds(1.0f)
            );
            // 获取查询结果
            auto translation = transform.transform.translation;
            auto rotation = transform.transform.rotation;
            double y, p, r;
            tf2::getEulerYPR(rotation, y, p, r);
            RCLCPP_INFO(get_logger(), "平移: %f, %f, %f", translation.x, translation.y, translation.z);
            RCLCPP_INFO(get_logger(), "旋转: %f, %f, %f", y, p, r);
        }
        catch(const std::exception& e)
        {
            RCLCPP_WARN(get_logger(), "%s", e.what());
        }
        
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TFListener>();
    rclcpp::spin(node);
    rclcpp::shutdown();
}
