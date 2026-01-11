#include "error.hpp"
#include "file_op.hpp"
#include "input_buffer.hpp"
#include "misc.hpp"
#include "parse_node.hpp"
#include "parser.hpp"

#include <cstddef>
#include <cstdio>
#include <cstring>

using namespace TinySQL;

Status process_sql( char *str, std::size_t size, Error::ErrStack &estack )
{
    Parser::ParserCtx ctx( str );

    Parser::refine_sql( str );
    TRY( Parser::scanner_init( &ctx, str, size ) == Status::OK );
    TRY( yyparse( ctx.yyscanner_ ) == 0 );
    Parser::scanner_finish( &ctx );

    return Status::OK;

    FINISH

    return Status::ERR;
}

int main()
{
    Parser::InputBuffer ibuf( Parser::INPUT_BUFFER_INIT_SIZE );
    char                lbuf[Parser::INPUT_BUFFER_INIT_SIZE]{};
    std::size_t         lineno  = 1;
    char               *sql_cmd = nullptr;
    FileIO::File        file;
    Error::ErrStack     estack;
    auto                curr = Parser::InputMark::IN_NORMAL;
    Status              st   = Status::ERR;

    FileIO::open_stdin( file );

    do {
        lineno = 1;
        Parser::print_prompt( lineno );

        ibuf.reset();
        std::memset( lbuf, 0x00, Parser::INPUT_BUFFER_INIT_SIZE );

        if ( FileIO::read_string( file,
                                  lbuf,
                                  Parser::INPUT_BUFFER_INIT_SIZE,
                                  estack ) == Status::ERR ) {
            TRY( Error::get_last_error_code( estack ) == FileIO::ERRCODE_EOF );
            THROW( SKIP_READ );
        }
        ibuf.append( lbuf, std::strlen( lbuf ) );

        if ( Parser::is_empty_string( lbuf ) ||
             Parser::is_comment_string( lbuf ) )
            THROW( IGNORE_INPUT );

        while ( !Parser::is_complete_sql( lbuf, curr ) ) {
            Parser::print_prompt( lineno );
            std::memset( lbuf, 0x00, Parser::INPUT_BUFFER_INIT_SIZE );

            if ( FileIO::read_string( file,
                                      lbuf,
                                      Parser::INPUT_BUFFER_INIT_SIZE,
                                      estack ) == Status::ERR ) {
                TRY( Error::get_last_error_code( estack ) ==
                     FileIO::ERRCODE_EOF );
                THROW( SKIP_READ );
            }
            ibuf.append( lbuf, std::strlen( lbuf ) );
        }
        ibuf.complete();

        st = process_sql( ibuf.buffer(), ibuf.size(), estack );

        LAND( IGNORE_INPUT );
    } while ( true );

    LAND( SKIP_READ );

    return 0;

    FINISH

    return -1;
}
