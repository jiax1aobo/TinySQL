#ifndef _file_op_hpp_
#define _file_op_hpp_

#include "error.hpp"
#include "misc.hpp"

#include <unistd.h>

namespace TinySQL {

using fd_t = int;

namespace FileIO {

constexpr Error::err_code_t ERRCODE_INVALID_ARG =
    Error::make_code( Module::FILE_IO, 0 );
constexpr Error::err_code_t ERRCODE_INCOMPLETE =
    Error::make_code( Module::FILE_IO, 1 );
constexpr Error::err_code_t ERRCODE_ACCESS =
    Error::make_code( Module::FILE_IO, 2 );
constexpr Error::err_code_t ERRCODE_EOF =
    Error::make_code( Module::FILE_IO, 3 );
constexpr Error::err_code_t ERRCODE_READ_FILE =
    Error::make_code( Module::FILE_IO, 11 );
constexpr Error::err_code_t ERRCODE_SYNC_FILE =
    Error::make_code( Module::FILE_IO, 13 );
constexpr Error::err_code_t ERRCODE_BAD_FILE =
    Error::make_code( Module::FILE_IO, 75 );

struct File {
    fd_t fd_;
};

static Status open_stdin( File &file )
{
    file.fd_ = STDIN_FILENO;
    return Status::OK;
}

static Status open_stdout( File &file )
{
    file.fd_ = STDOUT_FILENO;
    return Status::OK;
}

static Status open_stderr( File &file )
{
    file.fd_ = STDERR_FILENO;
    return Status::OK;
}

Status _read( File            &file,
              void            *buffer,
              std::size_t      bytes,
              std::size_t     &nread,
              Error::ErrStack &estack );

Status read_character( File &file, char &character, Error::ErrStack &estack );

Status read_string( File            &file,
                    char            *string,
                    std::size_t      length,
                    Error::ErrStack &estack );

Status _fsync( File &file, Error::ErrStack &estack );

}; // namespace FileIO
}; // namespace TinySQL

#endif // _file_op_hpp_
