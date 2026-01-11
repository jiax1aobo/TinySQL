#ifndef _parse_node_h_
#define _parse_node_h_

#include "db_type.hpp"
#include "misc.hpp"
// #include "parser.hpp"

#include <cstddef>
#include <cstdint>
#include <list>
#include <memory>
#include <string>


namespace TinySQL {
namespace Parser {

enum class NodeType : std::uint16_t {
    NONE,
    CREATE_TABLE_STMT,
    COLUMN_DEF,
    COL_TYPE_DECL,
    CONSTRAINT,
    CONSTANT_STRING,
    CONSTANT_NUMERIC_INTEGER,
    CONSTANT_NUMERIC_EXACT,
    CONSTANT_BOOL_TRUE,
    CONSTANT_BOOL_FALSE,
};

struct ParseNode {
    std::size_t position_{ 0 };
    NodeType    type_{ NodeType::NONE };

    ParseNode( const std::size_t pos, const NodeType type )
        : position_( pos ), type_( type )
    { }

    virtual ~ParseNode() = default;
};

struct ConstantValue : ParseNode {
    std::string value_;

    ConstantValue( const std::size_t pos,
                   const NodeType    type,
                   const char       *value )
        : ParseNode( pos, type ), value_( value )
    { }
};

struct ColTypeDecl : ParseNode {
    std::size_t length_;

    std::string decl_name_;

    DbType::DataType db_type_;
    std::size_t      char_length_;
    std::size_t      precision_;
    std::size_t      scale_;

    ColTypeDecl( const std::size_t      pos,
                 const char            *type_name,
                 const std::size_t      length,
                 const DbType::DataType dtype,
                 const std::size_t      char_len,
                 const std::size_t      precision,
                 const std::size_t      scale )
        : ParseNode( pos, NodeType::COL_TYPE_DECL ), decl_name_( type_name ),
          db_type_( dtype ), char_length_( char_len ), precision_( precision ),
          scale_( scale )
    { }
};

template <typename T> using uptr = std::unique_ptr<T>;

struct ColumnDef : ParseNode {
    std::size_t       position_;
    std::string       column_name_;
    uptr<ColTypeDecl> type_decl_;

    ColumnDef( std::size_t  pos,
               const char  *column_name,
               std::size_t  column_pos,
               ColTypeDecl *type_decl )
        : ParseNode( pos, NodeType::COLUMN_DEF ), column_name_( column_name ),
          type_decl_( type_decl )
    { }
};

struct Constraint : ParseNode { /* TODO */
};

using NodeUPtrList = std::list<uptr<ParseNode>>;

struct CreateTable : ParseNode {
    std::size_t        position_;
    std::string        table_name_;
    uptr<NodeUPtrList> elements_;

    CreateTable( std::size_t   pos,
                 const char   *table_name,
                 std::size_t   table_pos,
                 NodeUPtrList *elements )
        : ParseNode( pos, NodeType::CREATE_TABLE_STMT ),
          table_name_( table_name ), position_( table_pos ),
          elements_( elements )
    { }
};

using YY_BUFFER_STATE = struct yy_buffer_state *;
using yyscan_t        = void *;

struct ParserCtx {
    char           *buffer_;
    std::size_t     prev_lineno_;
    std::size_t     lineno_;
    std::size_t     column_;
    std::size_t     length_;
    std::size_t     curr_loc_;
    std::size_t     next_loc_;
    uptr<ParseNode> parse_tree_;
    Status          status_;
    uptr<char>      err_msg_;
    YY_BUFFER_STATE yy_buf_state_;
    yyscan_t        yyscanner_;

    ParserCtx( char *buff )
        : buffer_( buff ), prev_lineno_( 1 ), lineno_( 1 ), column_( 1 ),
          length_( 0 ), next_loc_( 0 ), curr_loc_( 0 ), parse_tree_( nullptr ),
          status_( Status::OK ), err_msg_( nullptr ), yy_buf_state_( nullptr ),
          yyscanner_( nullptr )
    { }
};


}; // namespace Parser
}; // namespace TinySQL

#endif // _parse_node_h_
