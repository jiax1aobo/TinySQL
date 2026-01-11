#ifndef _db_type_h_
#define _db_type_h_

#include <cstdint>

namespace DbType {

enum class DataType : std::uint8_t {
    INTEGER,
    FLOAT,
    DOUBLE,
    CHAR,
};

};

#endif // _db_type_h_