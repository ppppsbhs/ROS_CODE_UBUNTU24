#include <iostream>
#include <memory>

int main()
{
    auto p1 = std::make_shared<std::string>("dafadfsafasfas");
    std::cout<<"count of P1"<<p1.use_count()<<p1.get()<<std::endl;
}