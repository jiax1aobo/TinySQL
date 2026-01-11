#include "error.hpp"

#include "misc.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace TinySQL {
namespace Error {

GLOBAL_VAR ErrorRecord
    *error_table_list[SCAST( std::size_t, Module::MODULE_MAX )];
GLOBAL_VAR ErrorRecord error_table[] = {};

ext_err_t to_external_error( err_code_t ecode )
{
    if ( ecode != ERRCODE_INVALID_ERR ) {
        Module   emodule = get_error_module( ecode );
        error_value_t evalue  = get_error_value( ecode );
        ErrorRecord  &erecord =
            error_table_list[SCAST( std::uint16_t, emodule )][evalue];
        return erecord.ext_error_code_;
    } else {
        return ERRCODE_INVALID_ERR;
    }
}

void push_error( ErrLevel   level,
                 err_code_t ecode,
                 char        *detail_msg,
                 ErrStack  *estack,
                 ... )
{
    std::deque<ErrData> &datas   = estack->error_data_;
    Module            emodule = get_error_module( ecode );
    error_value_t          evalue  = get_error_value( ecode );
    std::va_list           valist;
    char                  *eformat =
        error_table_list[SCAST( std::uint16_t, emodule )][evalue].error_msg_;

    if ( datas.size() == MAX_ERROR_STACK_DEPTH ) {
        datas.pop_front();
    }

    if ( datas.empty() ) {
        // TODO: add backtrace
    }

    datas.emplace_back( level,
                        to_external_error( ecode ),
                        ecode,
                        0,
                        detail_msg );

    va_start( valist, estack );
    std::vsnprintf( datas.back().error_msg_,
                    ERROR_MESSAGE_MAX_SIZE,
                    eformat,
                    valist );
    va_end( valist );
}

ErrData *pop_error( ErrStack *estack )
{
    if ( estack != nullptr ) {
        if ( estack->error_data_.empty() ) {
            return nullptr;
        } else {
            ErrData &edata = estack->error_data_.back();
            estack->error_data_.pop_back();
            return &edata;
        }
    } else {
        return nullptr;
    }
}

err_code_t get_last_error_code( ErrStack &estack )
{
    if ( estack.error_data_.empty() )
        return ERRCODE_INVALID_ERR;
    else
        return estack.error_data_.back().error_code_;
}

}; // namespace Error
}; // namespace TinySQL
