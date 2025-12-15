#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>
#include "turtlesim/msg/pose.hpp"
using namespace std::chrono_literals;

class TurtlControlNode: public rclcpp::Node
{
    private:
        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_; //发布者的指针
        rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscriber_;  //订阅者的指针
        double target_x_{1.0};
        double target_y_{1.0};
        double k_{1.0};  // 比例系数
        double max_speed_{3.0};


    public:
        explicit TurtlControlNode(const std::string& node_name):Node(node_name)
        // explicit防止隐式转换
        {
            publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
            subscriber_ = this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 10,
                std::bind(&TurtlControlNode::on_pose_received_, this, std::placeholders::_1));

         //   timer_ = this->create_wall_timer(1000ms,std::bind(&TurtlControlNode::timer_callback, this));
        };

        void on_pose_received_(const turtlesim::msg::Pose::SharedPtr pose)  //  参数：收到数据的共享指针
        {

            // 获取当前位置
            auto current_x = pose->x;
            auto current_y = pose->y;
            RCLCPP_INFO(get_logger(),"当前: x=%f, y=%f", current_x, current_y);

            // 计算当前和目标位置的距离和角度
            auto distance = std::sqrt(
                (target_x_ - current_x)*(target_x_ - current_x)+
                (target_y_ - current_y)*(target_y_ - current_y)
            );
            auto angle = std::atan2((target_y_ - current_y), (target_x_ - current_x)) - pose->theta;

            // 控制策略
            auto msg = geometry_msgs::msg::Twist();
            if(distance>0.1){
                if(abs(angle)>0.2){
                    msg.angular.z = abs(angle);
                }else{
                    msg.linear.x = k_*distance;
                }
            }

            if(msg.linear.x > max_speed_){
                msg.linear.x = max_speed_;
            }

            publisher_->publish(msg);
        };
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtlControlNode>("turtle_control");

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}