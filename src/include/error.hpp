#ifndef _error_hpp_
#define _error_hpp_


#include "misc.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <vector>

namespace TinySQL {
namespace Error {

enum class ErrLevel : std::uint8_t {
    FATAL = 0,
    ABORT,
    WARNNING,
};

using ext_err_t  = std::uint32_t;
using sys_err_t  = std::uint32_t;
using err_code_t = std::uint32_t;

constexpr std::uint16_t ERROR_MESSAGE_MAX_SIZE = 512;

struct ErrStack;

struct ErrData {
    ErrLevel   level_;
    ext_err_t  ext_error_code_;
    err_code_t error_code_;
    sys_err_t  sys_error_code_;
    char       error_msg_[ERROR_MESSAGE_MAX_SIZE];
    char       detail_error_msg_[ERROR_MESSAGE_MAX_SIZE];

    ErrData( ErrLevel   level,
             ext_err_t  exterr,
             err_code_t err,
             sys_err_t  syserr,
             char      *detail_msg )
        : level_( level ), ext_error_code_( exterr ), error_code_( err ),
          sys_error_code_( syserr )
    {
        error_msg_[0] = '\0';
        if ( detail_msg != nullptr )
            std::strncpy( detail_error_msg_,
                          detail_msg,
                          ERROR_MESSAGE_MAX_SIZE );
        else
            detail_error_msg_[0] = '\0';
    }
};

constexpr std::size_t MAX_ERROR_STACK_DEPTH = 4;
struct ErrStack {
    std::deque<ErrData> error_data_;
    std::vector<void *> error_call_stack_;

    ErrStack()
    {
        error_call_stack_.reserve( 50 );
    }
};

static void init_error_stack( ErrStack &estack )
{
    estack.error_data_.clear();
}

void       push_error( ErrLevel   level,
                       err_code_t ecode,
                       char      *detail_msg,
                       ErrStack  *estack,
                       ... );
ErrData   *pop_error( ErrStack *estack );
err_code_t get_last_error_code( ErrStack &estack );

struct ErrorRecord {
    ext_err_t ext_error_code_;
    char     *error_msg_;
};
extern ErrorRecord *error_table_list[];
extern ErrorRecord  error_table[];

constexpr std::uint8_t ERROR_MODULE_BASE     = 10;
constexpr std::uint8_t ERROR_MAX_VALUE_COUNT = 1000;

using error_value_t = std::uint32_t;
static constexpr err_code_t make_code( Module module, error_value_t value )
{
    return value + ( SCAST( std::uint32_t, module ) + ERROR_MODULE_BASE ) *
                       ERROR_MAX_VALUE_COUNT;
}
static Module get_error_module( err_code_t ecode )
{
    return SCAST( Module, ecode / ERROR_MAX_VALUE_COUNT - ERROR_MODULE_BASE );
}
static error_value_t get_error_value( err_code_t ecode )
{
    return ecode % ERROR_MAX_VALUE_COUNT;
}
static void set_sys_error( ErrStack &estack, errno_t eno )
{
    estack.error_data_.back().sys_error_code_ = eno;
}

constexpr err_code_t ERRCODE_INVALID_ERR = make_code( Module::NONE, 0 );
}; // namespace Error
}; // namespace TinySQL

#endif // _error_hpp_#ifndef _ERROR_OP_H_
