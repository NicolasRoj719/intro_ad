set(INCLUDE_PATH "${PROJECT_SOURCE_DIR}/include")

set(headers "${INCLUDE_PATH}/ad/ad.h")

add_library(${PROJECT_NAME} "main.cpp" ${headers})

target_include_directories(
    ${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${INCLUDE_PATH}>
                      $<INSTALL_INTERFACE:include/${PROJECT_NAME}-${PROJECT_VERSION}>
)

CPMAddPackage(
    NAME Eigen
    VERSION 3.4.0
    URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.tar.gz
    # Eigen's CMakelists are not intended for library use
    DOWNLOAD_ONLY YES 
)

if(Eigen_ADDED)
    add_library(Eigen INTERFACE IMPORTED)
    target_include_directories(Eigen INTERFACE ${Eigen_SOURCE_DIR})
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC Eigen)

# C++20 is required for all users of the library
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

add_executable(main "main.cpp" ${headers})
target_compile_features(main PRIVATE cxx_std_20)
target_link_libraries(main PRIVATE ${PROJECT_NAME})

source_group(
    TREE "${INCLUDE_PATH}"
    PREFIX "Header Files"
    FILES ${headers})

packageProject(
    NAME ${PROJECT_NAME}
    VERSION ${PROJECT_VERSION}
    BINARY_DIR ${PROJECT_BINARY_DIR}
    INCLUDE_DIR ${INCLUDE_PATH}
    INCLUDE_DESTINATION include/${PROJECT_NAME}-${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
