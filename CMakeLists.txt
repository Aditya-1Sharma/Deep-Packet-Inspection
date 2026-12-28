cmake_minimum_required(VERSION 3.16)
project(PacketAnalyzer VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(PACKET_SOURCES
    src/main.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
)

set(SIMPLE_SOURCES
    src/main_working.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
    src/sni_extractor.cpp
    src/types.cpp
)

set(MT_SOURCES
    src/dpi_mt.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
    src/sni_extractor.cpp
    src/types.cpp
)

set(DPI_CORE_SOURCES
    src/main_dpi.cpp
    src/dpi_engine.cpp
    src/connection_tracker.cpp
    src/fast_path.cpp
    src/load_balancer.cpp
    src/pcap_reader.cpp
    src/packet_parser.cpp
    src/rule_manager.cpp
    src/sni_extractor.cpp
    src/types.cpp
)

add_executable(packet_analyzer ${PACKET_SOURCES})
add_executable(dpi_simple ${SIMPLE_SOURCES})
add_executable(dpi_engine ${MT_SOURCES})
add_executable(dpi_core ${DPI_CORE_SOURCES})

target_link_libraries(dpi_engine PRIVATE Threads::Threads)
target_link_libraries(dpi_core PRIVATE Threads::Threads)

enable_testing()
add_executable(test_types tests/test_types.cpp src/types.cpp)
add_test(NAME types_and_classification COMMAND test_types)
