file(GLOB ALL_SUBDIRS "${CMAKE_CURRENT_SOURCE_DIR}/*")

foreach(subdir ${ALL_SUBDIRS})
    if(IS_DIRECTORY ${subdir})
        get_filename_component(subdir_name ${subdir} NAME)
        add_subdirectory(${subdir_name})
    endif()
endforeach()
