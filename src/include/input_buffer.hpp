#ifndef _input_buffer_hpp_
#define _input_buffer_hpp_

#include "misc.hpp"

#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace TinySQL {
namespace Parser {

static constexpr bcap_t INPUT_BUFFER_INIT_SIZE = 8_KB;

struct InputBuffer {
    std::vector<char> buffer_;

    explicit InputBuffer( const std::size_t sz = INPUT_BUFFER_INIT_SIZE )
        : buffer_( sz )
    { }

    void reset()
    {
        buffer_.clear();
    }

    void append( const char *data, const std::size_t len )
    {
        buffer_.insert( buffer_.end(), data, data + len );
    }

    char *buffer()
    {
        return buffer_.data();
    }

    void complete()
    {
        buffer_.push_back( '\0' );
        buffer_.push_back( '\0' );
    }

    auto size()
    {
        return buffer_.size();
    }
};

enum class InputMark : std::uint8_t {
    IN_NORMAL,
    IN_INLINE_COMMENT,
    IN_BLOCK_COMMENT,
    IN_SINGLE_QUOTE,
    IN_DOUBLE_QUOTE,
    BEGIN_MARK,
    END_MARK,
};

static InputMark check_mark( char *str, InputMark check )
{
    if ( check == InputMark::BEGIN_MARK ) {
        if ( *str == '\'' ) {
            return InputMark::IN_SINGLE_QUOTE;
        } else if ( *str == '"' ) {
            return InputMark::IN_DOUBLE_QUOTE;
        } else if ( *str == '-' && *++str == '-' ) {
            return InputMark::IN_INLINE_COMMENT;
        } else if ( *str == '/' && *++str == '*' ) {
            return InputMark::IN_BLOCK_COMMENT;
        } else {
            return InputMark::IN_NORMAL;
        }
    } else if ( check == InputMark::END_MARK ) {
        if ( *str == '\'' ) {
            return InputMark::IN_SINGLE_QUOTE;
        } else if ( *str == '"' ) {
            return InputMark::IN_DOUBLE_QUOTE;
        } else if ( *str == '*' && *++str == '/' ) {
            return InputMark::IN_BLOCK_COMMENT;
        } else if ( *str == '\n' ) {
            return InputMark::IN_INLINE_COMMENT;
        } else {
            return InputMark::IN_NORMAL;
        }
    } else {
        return InputMark::IN_NORMAL;
    }
}

static bool is_complete_sql( char *piece, InputMark &current )
{
    bool      complete = false;
    char     *ptr = piece, *end = piece + std::strlen( piece );
    InputMark quit = InputMark::IN_NORMAL;
    while ( ptr < end ) {
        if ( current == InputMark::IN_NORMAL ) {
            if ( *ptr == ';' ) {
                complete = true;
                break;
            } else {
                current = check_mark( ptr, InputMark::BEGIN_MARK );
            }
        } else {
            if ( current == check_mark( ptr, InputMark::END_MARK ) ) {
                current = InputMark::IN_NORMAL;
            } else {
                complete = false;
            }
        }
        ++ptr;
    }
    return complete;
}

static void refine_sql( char *str )
{
    char *end = str + std::strlen( str ) - 1;
    while ( end > str && std::isspace( *end ) ) {
        --end;
    }
    if ( *end == ';' ) {
        *end = ' ';
    }
}

static void print_prompt( std::size_t &lineno )
{
    if ( lineno == 1 )
        std::fprintf( stdout, "SQL> " );
    else
        std::fprintf( stdout, "%*zu ", 4, lineno );
    std::fflush( stdout );
    ++lineno;
}

static bool is_empty_string( char *str )
{
    char *ptr = str, *end = str + std::strlen( str ) - 1;
    while ( ptr <= end && std::isspace( *end ) )
        --end;
    if ( ptr < end )
        return false;
    else
        return true;
}

static bool is_comment_string( char *str )
{
    char *ptr    = str;
    bool  result = true;

    do {
        while ( std::isspace( *ptr ) )
            ++ptr; /* skip white space */
        if ( std::strncmp( ptr, "--", 2 ) == 0 ) {
            break;
        } else if ( std::strncmp( ptr, "/*", 2 ) == 0 ) {
            char *tok = std::strstr( ptr + 2, "*/" );
            if ( tok != nullptr ) {
                ptr = tok + 2;
            } else {
                result = false;
            }
        } else if ( *ptr == '\n' || *ptr == '\r' ) {
            break;
        } else {
            result = false;
        }
    } while ( result == true );

    return result;
}

}; // namespace Parser
}; // namespace TinySQL

#endif // _input_buffer_hpp_
