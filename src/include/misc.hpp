#ifndef _misc_hpp_
#define _misc_hpp_

#include <cstddef>

#define SCAST( _t, _e ) static_cast<_t>( _e )
#define RCAST( _t, _e ) reinterpret_cast<_t>( _e )
#define DCAST( _t, _e ) dynamic_cast<_t>( _e )
#define CCAST( _t, _e ) const_cast<_t>( _e )

#define GLOBAL_VAR

#define TRY( _expr )           \
    do {                       \
        if ( !( _expr ) )      \
            goto FINISH_LABEL; \
    } while ( false )

#define TRY_THROW( _expr, _label ) \
    do {                           \
        if ( !( _expr ) )          \
            goto _label;           \
    } while ( false )

#define THROW( _label ) goto _label;

#define LAND( _label ) \
_label:

#define CATCH( _label ) \
    goto FINISH_LABEL;  \
_label:

#define FINISH         \
    goto FINISH_LABEL; \
FINISH_LABEL:

namespace TinySQL {

enum class Status : bool {
    ERR = false,
    OK  = true
};

enum class Module {
    NONE,
    FILE_IO,
    MODULE_MAX,
};

// namespace Misc {

using bcap_t = unsigned long long; /**< binary capacity */

constexpr bcap_t operator""_MB( bcap_t n )
{
    return n * 1024 * 1024;
}
constexpr bcap_t operator""_KB( bcap_t n )
{
    return n * 1024;
}
constexpr bcap_t operator""_Byte( bcap_t n )
{
    return n;
}

// }; // namespace Misc
}; // namespace TinySQL

#endif // _misc_hpp_
