cmake_minimum_required(VERSION 3.2)

project(MyDataBase)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_library(date_time STATIC C++Code/Datetime.cpp)
add_library(table STATIC C++Code/Table.cpp)
add_library(subsidiary STATIC C++Code/Subsidiary.cpp)
add_library(work_with_storage STATIC C++Code/WorkWithStorage.cpp)
add_library(queries STATIC C++Code/Queries.cpp)
add_library(orders STATIC C++Code/Orders.cpp)
add_library(menu STATIC C++Code/Interface.cpp)

add_executable(MyDataBase C++Code/main.cpp)


target_link_libraries(MyDataBase
    PUBLIC menu
)

target_link_libraries(MyDataBase
    PUBLIC orders
    PUBLIC queries
)

target_link_libraries(queries
    PRIVATE subsidiary
    PUBLIC table
)

target_link_libraries(orders
    PUBLIC work_with_storage
    PRIVATE queries
)

target_link_libraries(work_with_storage
    PUBLIC subsidiary
    PUBLIC table
)

target_link_libraries(subsidiary
    PUBLIC date_time
    PUBLIC ${CURSES_LIBRARIES}
)

target_link_libraries(menu
    PRIVATE ${CURSES_LIBRARIES}
)