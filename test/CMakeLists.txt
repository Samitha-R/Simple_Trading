# If no build type is specified, default to Debug
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug, Release, RelWithDebInfo, MinSizeRel)" FORCE)
endif()
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(_GLIBCXX_DEBUG)
endif()

set(QUICKFIX_ROOT "/home/samitha/Projects/quickfix")
set(FIX44_DICTIONARY "${QUICKFIX_ROOT}/spec/FIX44.xml")

add_library(quickfix SHARED IMPORTED)
set_target_properties(quickfix PROPERTIES
    IMPORTED_LOCATION "${QUICKFIX_ROOT}/lib/libquickfix.so"
    INTERFACE_INCLUDE_DIRECTORIES "${QUICKFIX_ROOT}/include"
)

add_executable(MessageParseFix44 MessageParseFix44.cpp)
target_include_directories(MessageParseFix44 PUBLIC ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/message)
target_link_libraries(MessageParseFix44 PRIVATE util message)
add_test(NAME MessageParseFix44 COMMAND MessageParseFix44)

add_executable(MessageBuilderFix44 MessageBuilderFix44.cpp)
target_include_directories(MessageBuilderFix44 PUBLIC ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/message)
target_link_libraries(MessageBuilderFix44 PRIVATE util message)
add_test(NAME MessageBuilderFix44 COMMAND MessageBuilderFix44)

add_executable(Liquidity Liquidity.cpp)
target_include_directories(Liquidity PUBLIC ${PROJECT_SOURCE_DIR}/util)
target_link_libraries(Liquidity PRIVATE util)
add_test(NAME Liquidity COMMAND Liquidity)

add_executable(OrderManagerTest1 OrderManagerTest1.cpp)
target_include_directories(OrderManagerTest1 PUBLIC ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/execution ${PROJECT_SOURCE_DIR}/gateway ${PROJECT_SOURCE_DIR}/log)
target_link_libraries(OrderManagerTest1 PRIVATE util execution gateway log)
add_test(NAME OrderManagerTest1 COMMAND OrderManagerTest1)

add_executable(OrderManagerTest2 OrderManagerTest2.cpp)
target_include_directories(OrderManagerTest2 PUBLIC ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/execution ${PROJECT_SOURCE_DIR}/gateway ${PROJECT_SOURCE_DIR}/log)
target_link_libraries(OrderManagerTest2 PRIVATE util execution gateway log)
add_test(NAME OrderManagerTest2 COMMAND OrderManagerTest2)

add_executable(MWSRNoOverWriteSlotRingBufferTest MWSRNoOverWriteSlotRingBufferTest.cpp)
target_include_directories(MWSRNoOverWriteSlotRingBufferTest PUBLIC ${PROJECT_SOURCE_DIR}/util)
target_link_libraries(MWSRNoOverWriteSlotRingBufferTest PRIVATE util)
add_test(NAME MWSRNoOverWriteSlotRingBufferTest COMMAND MWSRNoOverWriteSlotRingBufferTest)

add_executable(SWSRNoOverWriteRingBufferTest SWSRNoOverWriteRingBufferTest.cpp)
target_include_directories(SWSRNoOverWriteRingBufferTest PUBLIC ${PROJECT_SOURCE_DIR}/util)
target_link_libraries(SWSRNoOverWriteRingBufferTest PRIVATE util)
add_test(NAME SWSRNoOverWriteRingBufferTest COMMAND SWSRNoOverWriteRingBufferTest)

add_executable(BinaryLoggerTest1 BinaryLoggerTest1.cpp)
target_include_directories(BinaryLoggerTest1 PUBLIC ${PROJECT_SOURCE_DIR}/log)
target_link_libraries(BinaryLoggerTest1 PRIVATE log)
add_test(NAME BinaryLoggerTest1 COMMAND BinaryLoggerTest1)

add_executable(BinaryLoggerTest2 BinaryLoggerTest2.cpp)
target_include_directories(BinaryLoggerTest2 PUBLIC ${PROJECT_SOURCE_DIR}/log)
target_link_libraries(BinaryLoggerTest2 PRIVATE log)
add_test(NAME BinaryLoggerTest2 COMMAND BinaryLoggerTest2)

add_executable(HeartBeatTest HeartBeatTest.cpp)
target_compile_definitions(HeartBeatTest PRIVATE
    FIX44_DICTIONARY="${FIX44_DICTIONARY}"
)
target_link_libraries(HeartBeatTest PRIVATE network util strategy message log market execution gateway quickfix)
target_include_directories(HeartBeatTest PUBLIC ${PROJECT_SOURCE_DIR}/network ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/strategy ${PROJECT_SOURCE_DIR}/message ${PROJECT_SOURCE_DIR}/log ${PROJECT_SOURCE_DIR}/market ${PROJECT_SOURCE_DIR}/execution ${PROJECT_SOURCE_DIR}/gateway)
add_test(HeartBeatTest HeartBeatTest)

add_executable(MarketDataTest MarketDataTest.cpp)
target_compile_definitions(MarketDataTest PRIVATE
    FIX44_DICTIONARY="${FIX44_DICTIONARY}"
)
target_link_libraries(MarketDataTest PRIVATE network util strategy message log market execution gateway quickfix)
target_include_directories(MarketDataTest PUBLIC ${PROJECT_SOURCE_DIR}/network ${PROJECT_SOURCE_DIR}/util ${PROJECT_SOURCE_DIR}/strategy ${PROJECT_SOURCE_DIR}/message ${PROJECT_SOURCE_DIR}/log ${PROJECT_SOURCE_DIR}/market ${PROJECT_SOURCE_DIR}/execution ${PROJECT_SOURCE_DIR}/gateway)
add_test(MarketDataTest MarketDataTest)
