#include <rclcpp/rclcpp.hpp>

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/loggers/groot2_publisher.h>

#include "bt_demo/say_hello.hpp"
#include "bt_demo/count_action.hpp"

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<SayHello>("SayHello");
    factory.registerNodeType<CountAction>("CountAction");

    auto tree =
        factory.createTreeFromFile(
            "install/bt_demo/share/bt_demo/trees/test_tree.xml");

    BT::Groot2Publisher publisher(tree);

    BT::NodeStatus status = BT::NodeStatus::RUNNING;

    while(rclcpp::ok() && status == BT::NodeStatus::RUNNING)
    {
        status = tree.tickOnce();

        std::this_thread::sleep_for(
            std::chrono::seconds(1));
    }

    std::cout
        << "Tree Finished"
        << std::endl;

    rclcpp::shutdown();

    return 0;
}