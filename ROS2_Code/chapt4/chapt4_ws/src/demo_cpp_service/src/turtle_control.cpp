#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>
#include "turtlesim/msg/pose.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include "rcl_interfaces/msg/set_parameters_result.hpp"

using SetParametersResult = rcl_interfaces::msg::SetParametersResult;
using Patrol = chapt4_interfaces::srv::Patrol;
using namespace std::chrono_literals;

class TurtlControlNode: public rclcpp::Node
{
    private:

        OnSetParametersCallbackHandle::SharedPtr parameter_callback_handle;
        rclcpp::Service<Patrol>::SharedPtr patrol_service_;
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
            this->declare_parameter("k", 1.0);
            this->declare_parameter("max_speed", 1.0);
            this->get_parameter("k", k_);
            this->get_parameter("max_speed", max_speed_);
            parameter_callback_handle = this->add_on_set_parameters_callback([&](const std::vector<rclcpp::Parameter> &parameters)->rcl_interfaces::msg::SetParametersResult{
                rcl_interfaces::msg::SetParametersResult result;
                result.successful = true;
                for (const auto & parameter : parameters)
                {
                    RCLCPP_INFO(this->get_logger(), "更新参数的值%s=%f", parameter.get_name().c_str(), parameter.as_double() );
                    if(parameter.get_name()=="k")
                    {
                        k_ = parameter.as_double();
                    }
                    if(parameter.get_name()=="max_speed")
                    {
                        max_speed_ = parameter.as_double();
                    }
                }

                return result;

            });
            patrol_service_ = this->create_service<Patrol>("patrol",[&](const Patrol::Request::SharedPtr request, Patrol::Response::SharedPtr response)->void{
                if(
                    (0<request->target_x&&request->target_x<12)&&
                    (0<request->target_y&&request->target_y<12)
                ){
                    this->target_x_ = request->target_x;
                    this->target_y_ = request->target_y;
                    response->result = Patrol::Response::SUCESS;
                }else{
                    response->result = Patrol::Response::FAIL;
                }
            });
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