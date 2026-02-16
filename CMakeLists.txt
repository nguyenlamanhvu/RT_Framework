cmake_minimum_required(VERSION 3.14)
project(RTScheduler 
    VERSION 1.0.0 
    DESCRIPTION "High-performance Real-time Scheduler using timerfd"
    LANGUAGES CXX
)

add_library(rt_scheduler INTERFACE)
add_library(RTScheduler::rt_scheduler ALIAS rt_scheduler)

target_include_directories(rt_scheduler INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(rt_scheduler INTERFACE cxx_std_17)

option(RT_BUILD_BENCHMARK "Build jitter benchmark" ON)

if(RT_BUILD_BENCHMARK)
    add_executable(jitter_test benchmarks/jitter_test.cpp)
    target_link_libraries(jitter_test PRIVATE rt_scheduler pthread)
    
    target_compile_options(jitter_test PRIVATE -O3 -march=native)
    
    set_target_properties(jitter_test PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
endif()

install(TARGETS rt_scheduler EXPORT RTSchedulerTargets)
install(DIRECTORY include/RTScheduler DESTINATION include)