# Check/Count Key Word
set(CHECK_KEYWORD_PY ${CMAKE_CURRENT_SOURCE_DIR}/script/check_keyword_list.py)
set(KEYWORD_LIST_RC ${CMAKE_CURRENT_SOURCE_DIR}/include/keyword_list.hpp)
message(STATUS "Checking sql keyword order...")
execute_process(COMMAND ${PYTHON_EXECUTABLE} ${CHECK_KEYWORD_PY} ${KEYWORD_LIST_RC}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE SORT_CHECK_OUTPUT
    ERROR_VARIABLE SORT_CHECK_ERROR
    RESULT_VARIABLE SORT_CHECK_RESULT
    COMMAND_ERROR_IS_FATAL ANY
    ECHO_ERROR_VARIABLE)
if (NOT SORT_CHECK_RESULT EQUAL 0)
    message(FATAL_ERROR "SQL keyword sort check failed! Error info:\n${SORT_CHECK_ERROR}")
else()
    string(REGEX MATCH "SQL_KEYWORD_COUNT: ([0-9]+)" _ ${SORT_CHECK_OUTPUT})
    set(SQL_KEYWORD_COUNT ${CMAKE_MATCH_1})
    message(STATUS "Total SQL keywords found: ${SQL_KEYWORD_COUNT}")
endif()
# Set Flex/Bison Debug Option
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    set(BISON_DEBUG_OPTION "%define parse.trace")
    set(FLEX_DEBUG_OPTION  "%option debug")
else()
    set(BISON_DEBUG_OPTION "")
    set(FLEX_DEBUG_OPTION  "")
endif()
# Set Key Word List Required By Identifier Lookup
set(SCANNER_INC_KEYWORD "#include \"${CMAKE_CURRENT_SOURCE_DIR}/include/keyword_list.hpp\"")
# Set Header Required By Parser
set(BISON_INCLUDE_PATH
    "#include \"${CMAKE_CURRENT_SOURCE_DIR}/include/db_type.hpp\"\n#include \"${CMAKE_CURRENT_SOURCE_DIR}/include/parse_node.hpp\"")
# Set Input/Output/Resource File of Flex/Bison
set(BISON_RC ${CMAKE_CURRENT_SOURCE_DIR}/parser.y.in)
set(BISON_IN ${CMAKE_CURRENT_BINARY_DIR}/parser.y)
set(BISON_OUT ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp ${CMAKE_CURRENT_BINARY_DIR}/parser.hpp ${CMAKE_CURRENT_BINARY_DIR}/parser.output)
set(FLEX_RC ${CMAKE_CURRENT_SOURCE_DIR}/scanner.l.in)
set(FLEX_IN ${CMAKE_CURRENT_BINARY_DIR}/scanner.l)
set(FLEX_OUT ${CMAKE_CURRENT_BINARY_DIR}/scanner.cpp)
# Make additional clean fles
set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES "${BISON_IN};${FLEX_IN}")
# Configure & Call Bison to Generate Parser implement files
configure_file(${BISON_RC} ${BISON_IN} USE_SOURCE_PERMISSIONS @ONLY NEWLINE_STYLE UNIX)
add_custom_command(OUTPUT ${BISON_OUT} COMMAND ${BISON_EXECUTABLE} ${BISON_IN} DEPENDS ${BISON_IN}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generation parser implement file...")
# Configure & Call Flex to Generate Scanner implement files
configure_file(${FLEX_RC} ${FLEX_IN} USE_SOURCE_PERMISSIONS @ONLY NEWLINE_STYLE UNIX)
add_custom_command(OUTPUT ${FLEX_OUT} COMMAND ${FLEX_EXECUTABLE} ${FLEX_IN} DEPENDS ${FLEX_IN}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating scanner implement file...")
# Set Scanner/Parser Implement files
set(FLEX_BISON_IMPL ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp ${CMAKE_CURRENT_BINARY_DIR}/scanner.cpp)

add_executable(main
    main.cpp
    ${FLEX_BISON_IMPL}
    file_op.cpp
    error.cpp)
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_BINARY_DIR})

