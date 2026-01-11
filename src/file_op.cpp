
#include "file_op.hpp"

#include "misc.hpp"

#include <cerrno>

namespace TinySQL {

namespace FileIO {

Status _read( File            &file,
              void            *buffer,
              std::size_t      bytes,
              std::size_t     &nread,
              Error::ErrStack &estack )
{
    errno_t     old_err   = errno;
    std::size_t cur_bytes = 0;
    std::size_t tot_bytes = 0;

    TRY_THROW( bytes > 0, SKIP_READ );
    do {
        do {
            errno     = 0;
            cur_bytes = read( file.fd_, (char *) buffer + tot_bytes, bytes );
        } while ( cur_bytes == -1 && errno == EINTR );

        if ( cur_bytes == 0 && tot_bytes == 0 ) {
            nread = tot_bytes;
            THROW( ERR_EOF );
        }

        if ( cur_bytes == 0 && tot_bytes != 0 )
            break;

        if ( cur_bytes < 0 ) {
            nread = 0;
            THROW( ERR_ERROR );
        }

        tot_bytes += cur_bytes;
        bytes     -= cur_bytes;
    } while ( bytes > 0 );

    LAND( SKIP_READ );

    nread = tot_bytes;

    return Status::OK;

    CATCH( ERR_EOF ) {
        push_error( Error::ErrLevel::ABORT,
                    FileIO::ERRCODE_EOF,
                    nullptr,
                    &estack );
        set_sys_error( estack, errno );
    }

    CATCH( ERR_ERROR ) {
        switch ( errno ) {
        case EBADF:
            push_error( Error::ErrLevel::ABORT,
                        FileIO::ERRCODE_BAD_FILE,
                        nullptr,
                        &estack );
            break;
        default:
            push_error( Error::ErrLevel::ABORT,
                        FileIO::ERRCODE_READ_FILE,
                        nullptr,
                        &estack );
            break;
        }
        set_sys_error( estack, errno );
    }

    FINISH;

    return Status::ERR;
}

Status read_character( File &file, char &character, Error::ErrStack &estack )
{
    std::size_t bytes = 1;
    std::size_t nread;

    TRY( _read( file, &character, bytes, nread, estack ) == Status::OK );

    return Status::OK;

    FINISH;

    return Status::ERR;
}

Status read_string( File            &file,
                    char            *string,
                    std::size_t      length,
                    Error::ErrStack &estack )
{
    std::uint32_t i               = 0;
    std::size_t   str_content_len = length - 1;

    TRY_THROW( str_content_len > 0, SKIP_RESERVED_NULL_TERM );

    while ( i < str_content_len ) {
        if ( read_character( file, string[i], estack ) == Status::ERR ) {
            TRY( get_last_error_code( estack ) == FileIO::ERRCODE_EOF );
            TRY( i != 0 );
            pop_error( &estack );
            break;
        }
        if ( string[i] == '\n' ) {
            ++i;
            break;
        }
        ++i;
    }

    LAND( SKIP_RESERVED_NULL_TERM )

    string[i] = '\0';

    return Status::OK;

    FINISH;

    return Status::ERR;
}

Status _fsync( File &file, Error::ErrStack &estack )
{
    TRY_THROW( fsync( file.fd_ ) == 0, ERR_FSYNC );

    return Status::OK;

    CATCH( ERR_FSYNC ) {
        push_error( Error::ErrLevel::ABORT,
                    FileIO::ERRCODE_SYNC_FILE,
                    nullptr,
                    &estack );
        set_sys_error( estack, errno );
    }

    FINISH;

    return Status::ERR;
}


}; // namespace FileIO
}; // namespace TinySQL
