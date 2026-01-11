
#include "input_buffer.hpp"

#include "gtest/gtest.h"
#include <string>
#include <string_view>

using namespace TinySQL;
TEST( FunctionTest, IsCompleteSQL )
{
    auto             beg = Parser::InputMark::IN_NORMAL;
    std::string      sql( R"(
        -- 1st. this is inline comment
        /** 2nd. this is an
         * block comment
         */
        select /*+ this is hint comment */ *
          from dual;)" );

    std::string_view sv( sql );

    sv.find('/');
    EXPECT_TRUE( Parser::is_complete_sql( sql.data(), beg ) );

    // beg = Parser::InputMark::IN_INLINE_COMMENT;
    // EXPECT_FALSE( std::string )
}
