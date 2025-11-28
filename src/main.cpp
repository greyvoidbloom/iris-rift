#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <chrono>
#include<thread>

#include "cpu.h"
#include "mem.h"
//boiler plate
int main(){
    Cpu cpu("/proc/stat");
    Ram ram("/proc/meminfo");
    float cpu_usage = 0;
    float ram_usage = 0;

    auto screen = ftxui::ScreenInteractive::Fullscreen();
    auto renderer = ftxui::Renderer([&] {
        auto databox = ftxui::vbox({
                ftxui::text(std::format(" CPU: {:.2f}% ",cpu_usage)),
                ftxui::text(std::format(" RAM: {:.2f}% ",ram_usage)),
            }) | ftxui::border | ftxui::center;
        auto content = ftxui::vbox({
            ftxui::text("rift") | ftxui::bold | ftxui::center,
            ftxui::separator(),
            ftxui::filler() ,
            ftxui::vcenter(databox),
            ftxui::filler(),
        });
        return content | ftxui::border;  
    });

    std::thread main_update_thread([&] {
        while (true){
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            cpu_usage = cpu.read_usage();
            ram_usage = ram.get_mem_usage();

            screen.PostEvent(ftxui::Event::Custom);
        }
    });
    main_update_thread.detach();
    screen.Loop(renderer);
}
