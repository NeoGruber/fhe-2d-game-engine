#include <iostream>

#include "application/Application.hpp"

int main()
{
    try {
        game::application::Startup();
        game::application::Run();
    } catch (std::exception& exception) {
        std::cerr << exception.what() << std::endl;
    } catch (...) {
        std::cerr << "Exception thrown" << std::endl;
    }

    try {
        game::application::Shutdown();
    } catch (std::exception& exception) {
        std::cerr << exception.what() << std::endl;
    } catch (...) {
        std::cerr << "Exception thrown" << std::endl;
    }
}