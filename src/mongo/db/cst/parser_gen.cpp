// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.





#include "parser_gen.hpp"


// Unqualified %code blocks.
#line 82 "/opt/dds/src/mongo/db/cst/grammar.yy"

    #include <boost/algorithm/string.hpp>
    #include <iterator>
    #include <utility>

    #include "mongo/db/cst/bson_lexer.h"
    #include "mongo/db/cst/c_node_disambiguation.h"
    #include "mongo/db/cst/c_node_validation.h"
    #include "mongo/db/cst/key_fieldname.h"
    #include "mongo/db/query/util/make_data_structure.h"
    #include "mongo/platform/decimal128.h"
    #include "mongo/stdx/variant.h"

    namespace mongo {
        // Mandatory error function.
        void ParserGen::error (const ParserGen::location_type& loc,
                                       const std::string& msg) {
            uasserted(ErrorCodes::FailedToParse, str::stream() << msg << " at element " << loc);
        }
    }  // namespace mongo

    // Default location for actions, called each time a rule is matched but before the action is
    // run. Also called when bison encounters a syntax ambiguity, which should not be relevant for
    // mongo.
    #define YYLLOC_DEFAULT(newPos, rhsPositions, nRhs)

#line 73 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"


#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 57 "/opt/dds/src/mongo/db/cst/grammar.yy"
namespace mongo {
#line 166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

  /// Build a parser object.
  ParserGen::ParserGen (BSONLexer& lexer_yyarg, CNode* cst_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      lexer (lexer_yyarg),
      cst (cst_yyarg)
  {}

  ParserGen::~ParserGen ()
  {}

  ParserGen::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/



  // by_state.
  ParserGen::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  ParserGen::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  ParserGen::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  ParserGen::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  ParserGen::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  ParserGen::symbol_kind_type
  ParserGen::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  ParserGen::stack_symbol_type::stack_symbol_type ()
  {}

  ParserGen::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_BINARY: // "BinData"
        value.YY_MOVE_OR_COPY< BSONBinData > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JAVASCRIPT: // "Code"
        value.YY_MOVE_OR_COPY< BSONCode > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JAVASCRIPT_W_SCOPE: // "CodeWScope"
        value.YY_MOVE_OR_COPY< BSONCodeWScope > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DB_POINTER: // "dbPointer"
        value.YY_MOVE_OR_COPY< BSONDBRef > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_REGEX: // "regex"
        value.YY_MOVE_OR_COPY< BSONRegEx > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_SYMBOL: // "Symbol"
        value.YY_MOVE_OR_COPY< BSONSymbol > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_pipeline: // pipeline
      case symbol_kind::S_stageList: // stageList
      case symbol_kind::S_stage: // stage
      case symbol_kind::S_sample: // sample
      case symbol_kind::S_inhibitOptimization: // inhibitOptimization
      case symbol_kind::S_unionWith: // unionWith
      case symbol_kind::S_num: // num
      case symbol_kind::S_skip: // skip
      case symbol_kind::S_limit: // limit
      case symbol_kind::S_matchStage: // matchStage
      case symbol_kind::S_project: // project
      case symbol_kind::S_aggregationProjectFields: // aggregationProjectFields
      case symbol_kind::S_topLevelAggregationProjection: // topLevelAggregationProjection
      case symbol_kind::S_aggregationProjection: // aggregationProjection
      case symbol_kind::S_projectionCommon: // projectionCommon
      case symbol_kind::S_aggregationProjectionObject: // aggregationProjectionObject
      case symbol_kind::S_aggregationProjectionObjectFields: // aggregationProjectionObjectFields
      case symbol_kind::S_matchExpression: // matchExpression
      case symbol_kind::S_predicates: // predicates
      case symbol_kind::S_predValue: // predValue
      case symbol_kind::S_compoundMatchExprs: // compoundMatchExprs
      case symbol_kind::S_typeArray: // typeArray
      case symbol_kind::S_typeValue: // typeValue
      case symbol_kind::S_additionalExprs: // additionalExprs
      case symbol_kind::S_textArgCaseSensitive: // textArgCaseSensitive
      case symbol_kind::S_textArgDiacriticSensitive: // textArgDiacriticSensitive
      case symbol_kind::S_textArgLanguage: // textArgLanguage
      case symbol_kind::S_textArgSearch: // textArgSearch
      case symbol_kind::S_string: // string
      case symbol_kind::S_aggregationFieldPath: // aggregationFieldPath
      case symbol_kind::S_variable: // variable
      case symbol_kind::S_binary: // binary
      case symbol_kind::S_undefined: // undefined
      case symbol_kind::S_objectId: // objectId
      case symbol_kind::S_date: // date
      case symbol_kind::S_null: // null
      case symbol_kind::S_regex: // regex
      case symbol_kind::S_dbPointer: // dbPointer
      case symbol_kind::S_javascript: // javascript
      case symbol_kind::S_symbol: // symbol
      case symbol_kind::S_javascriptWScope: // javascriptWScope
      case symbol_kind::S_timestamp: // timestamp
      case symbol_kind::S_minKey: // minKey
      case symbol_kind::S_maxKey: // maxKey
      case symbol_kind::S_int: // int
      case symbol_kind::S_long: // long
      case symbol_kind::S_double: // double
      case symbol_kind::S_decimal: // decimal
      case symbol_kind::S_bool: // bool
      case symbol_kind::S_simpleValue: // simpleValue
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_nonArrayExpression: // nonArrayExpression
      case symbol_kind::S_nonArrayNonObjExpression: // nonArrayNonObjExpression
      case symbol_kind::S_nonArrayCompoundExpression: // nonArrayCompoundExpression
      case symbol_kind::S_aggregationOperator: // aggregationOperator
      case symbol_kind::S_aggregationOperatorWithoutSlice: // aggregationOperatorWithoutSlice
      case symbol_kind::S_exprFixedTwoArg: // exprFixedTwoArg
      case symbol_kind::S_exprFixedThreeArg: // exprFixedThreeArg
      case symbol_kind::S_slice: // slice
      case symbol_kind::S_expressionArray: // expressionArray
      case symbol_kind::S_expressionSingletonArray: // expressionSingletonArray
      case symbol_kind::S_singleArgExpression: // singleArgExpression
      case symbol_kind::S_expressionObject: // expressionObject
      case symbol_kind::S_expressionFields: // expressionFields
      case symbol_kind::S_maths: // maths
      case symbol_kind::S_meta: // meta
      case symbol_kind::S_trig: // trig
      case symbol_kind::S_add: // add
      case symbol_kind::S_atan2: // atan2
      case symbol_kind::S_abs: // abs
      case symbol_kind::S_ceil: // ceil
      case symbol_kind::S_divide: // divide
      case symbol_kind::S_exponent: // exponent
      case symbol_kind::S_floor: // floor
      case symbol_kind::S_ln: // ln
      case symbol_kind::S_log: // log
      case symbol_kind::S_logten: // logten
      case symbol_kind::S_mod: // mod
      case symbol_kind::S_multiply: // multiply
      case symbol_kind::S_cosineDistance: // cosineDistance
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_pow: // pow
      case symbol_kind::S_round: // round
      case symbol_kind::S_sqrt: // sqrt
      case symbol_kind::S_subtract: // subtract
      case symbol_kind::S_trunc: // trunc
      case symbol_kind::S_sin: // sin
      case symbol_kind::S_cos: // cos
      case symbol_kind::S_tan: // tan
      case symbol_kind::S_sinh: // sinh
      case symbol_kind::S_cosh: // cosh
      case symbol_kind::S_tanh: // tanh
      case symbol_kind::S_asin: // asin
      case symbol_kind::S_acos: // acos
      case symbol_kind::S_atan: // atan
      case symbol_kind::S_asinh: // asinh
      case symbol_kind::S_acosh: // acosh
      case symbol_kind::S_atanh: // atanh
      case symbol_kind::S_degreesToRadians: // degreesToRadians
      case symbol_kind::S_radiansToDegrees: // radiansToDegrees
      case symbol_kind::S_boolExprs: // boolExprs
      case symbol_kind::S_and: // and
      case symbol_kind::S_or: // or
      case symbol_kind::S_not: // not
      case symbol_kind::S_arrayExps: // arrayExps
      case symbol_kind::S_arrayElemAt: // arrayElemAt
      case symbol_kind::S_arrayToObject: // arrayToObject
      case symbol_kind::S_concatArrays: // concatArrays
      case symbol_kind::S_filter: // filter
      case symbol_kind::S_first: // first
      case symbol_kind::S_in: // in
      case symbol_kind::S_indexOfArray: // indexOfArray
      case symbol_kind::S_isArray: // isArray
      case symbol_kind::S_stringExps: // stringExps
      case symbol_kind::S_concat: // concat
      case symbol_kind::S_dateFromString: // dateFromString
      case symbol_kind::S_dateToString: // dateToString
      case symbol_kind::S_dateExps: // dateExps
      case symbol_kind::S_dateFromParts: // dateFromParts
      case symbol_kind::S_dateToParts: // dateToParts
      case symbol_kind::S_dayOfMonth: // dayOfMonth
      case symbol_kind::S_dayOfWeek: // dayOfWeek
      case symbol_kind::S_isoDayOfWeek: // isoDayOfWeek
      case symbol_kind::S_dayOfYear: // dayOfYear
      case symbol_kind::S_hour: // hour
      case symbol_kind::S_month: // month
      case symbol_kind::S_week: // week
      case symbol_kind::S_isoWeek: // isoWeek
      case symbol_kind::S_isoWeekYear: // isoWeekYear
      case symbol_kind::S_year: // year
      case symbol_kind::S_second: // second
      case symbol_kind::S_millisecond: // millisecond
      case symbol_kind::S_minute: // minute
      case symbol_kind::S_indexOfBytes: // indexOfBytes
      case symbol_kind::S_indexOfCP: // indexOfCP
      case symbol_kind::S_ltrim: // ltrim
      case symbol_kind::S_rtrim: // rtrim
      case symbol_kind::S_trim: // trim
      case symbol_kind::S_regexArgs: // regexArgs
      case symbol_kind::S_regexFind: // regexFind
      case symbol_kind::S_regexFindAll: // regexFindAll
      case symbol_kind::S_regexMatch: // regexMatch
      case symbol_kind::S_replaceOne: // replaceOne
      case symbol_kind::S_replaceAll: // replaceAll
      case symbol_kind::S_split: // split
      case symbol_kind::S_strLenBytes: // strLenBytes
      case symbol_kind::S_strLenCP: // strLenCP
      case symbol_kind::S_strcasecmp: // strcasecmp
      case symbol_kind::S_substr: // substr
      case symbol_kind::S_substrBytes: // substrBytes
      case symbol_kind::S_substrCP: // substrCP
      case symbol_kind::S_toLower: // toLower
      case symbol_kind::S_toUpper: // toUpper
      case symbol_kind::S_metaSortKeyword: // metaSortKeyword
      case symbol_kind::S_metaSort: // metaSort
      case symbol_kind::S_sortSpecs: // sortSpecs
      case symbol_kind::S_specList: // specList
      case symbol_kind::S_oneOrNegOne: // oneOrNegOne
      case symbol_kind::S_findProject: // findProject
      case symbol_kind::S_findProjectFields: // findProjectFields
      case symbol_kind::S_topLevelFindProjection: // topLevelFindProjection
      case symbol_kind::S_findProjection: // findProjection
      case symbol_kind::S_elemMatch: // elemMatch
      case symbol_kind::S_findProjectionSlice: // findProjectionSlice
      case symbol_kind::S_findProjectionObject: // findProjectionObject
      case symbol_kind::S_findProjectionObjectFields: // findProjectionObjectFields
      case symbol_kind::S_setExpression: // setExpression
      case symbol_kind::S_allElementsTrue: // allElementsTrue
      case symbol_kind::S_anyElementTrue: // anyElementTrue
      case symbol_kind::S_setDifference: // setDifference
      case symbol_kind::S_setEquals: // setEquals
      case symbol_kind::S_setIntersection: // setIntersection
      case symbol_kind::S_setIsSubset: // setIsSubset
      case symbol_kind::S_setUnion: // setUnion
      case symbol_kind::S_literalEscapes: // literalEscapes
      case symbol_kind::S_const: // const
      case symbol_kind::S_literal: // literal
      case symbol_kind::S_value: // value
      case symbol_kind::S_compoundValue: // compoundValue
      case symbol_kind::S_valueArray: // valueArray
      case symbol_kind::S_valueObject: // valueObject
      case symbol_kind::S_valueFields: // valueFields
      case symbol_kind::S_compExprs: // compExprs
      case symbol_kind::S_cmp: // cmp
      case symbol_kind::S_eq: // eq
      case symbol_kind::S_gt: // gt
      case symbol_kind::S_gte: // gte
      case symbol_kind::S_lt: // lt
      case symbol_kind::S_lte: // lte
      case symbol_kind::S_ne: // ne
      case symbol_kind::S_typeExpression: // typeExpression
      case symbol_kind::S_convert: // convert
      case symbol_kind::S_toBool: // toBool
      case symbol_kind::S_toDate: // toDate
      case symbol_kind::S_toDecimal: // toDecimal
      case symbol_kind::S_toDouble: // toDouble
      case symbol_kind::S_toInt: // toInt
      case symbol_kind::S_toLong: // toLong
      case symbol_kind::S_toObjectId: // toObjectId
      case symbol_kind::S_toString: // toString
      case symbol_kind::S_type: // type
        value.YY_MOVE_OR_COPY< CNode > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_aggregationProjectionFieldname: // aggregationProjectionFieldname
      case symbol_kind::S_projectionFieldname: // projectionFieldname
      case symbol_kind::S_logicalExprField: // logicalExprField
      case symbol_kind::S_predFieldname: // predFieldname
      case symbol_kind::S_invariableUserFieldname: // invariableUserFieldname
      case symbol_kind::S_stageAsUserFieldname: // stageAsUserFieldname
      case symbol_kind::S_argAsUserFieldname: // argAsUserFieldname
      case symbol_kind::S_argAsProjectionPath: // argAsProjectionPath
      case symbol_kind::S_aggExprAsUserFieldname: // aggExprAsUserFieldname
      case symbol_kind::S_expressionFieldname: // expressionFieldname
      case symbol_kind::S_idAsUserFieldname: // idAsUserFieldname
      case symbol_kind::S_elemMatchAsUserFieldname: // elemMatchAsUserFieldname
      case symbol_kind::S_idAsProjectionPath: // idAsProjectionPath
      case symbol_kind::S_sortFieldname: // sortFieldname
      case symbol_kind::S_valueFieldname: // valueFieldname
        value.YY_MOVE_OR_COPY< CNode::Fieldname > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DATE_LITERAL: // "Date"
        value.YY_MOVE_OR_COPY< Date_t > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DECIMAL_OTHER: // "arbitrary decimal"
        value.YY_MOVE_OR_COPY< Decimal128 > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_OBJECT_ID: // "ObjectID"
        value.YY_MOVE_OR_COPY< OID > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_TIMESTAMP: // "Timestamp"
        value.YY_MOVE_OR_COPY< Timestamp > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_MAX_KEY: // "maxKey"
        value.YY_MOVE_OR_COPY< UserMaxKey > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_MIN_KEY: // "minKey"
        value.YY_MOVE_OR_COPY< UserMinKey > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JSNULL: // "null"
        value.YY_MOVE_OR_COPY< UserNull > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_UNDEFINED: // "undefined"
        value.YY_MOVE_OR_COPY< UserUndefined > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DOUBLE_OTHER: // "arbitrary double"
        value.YY_MOVE_OR_COPY< double > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INT_OTHER: // "arbitrary integer"
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_LONG_OTHER: // "arbitrary long"
        value.YY_MOVE_OR_COPY< long long > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_aggregationProjectField: // aggregationProjectField
      case symbol_kind::S_aggregationProjectionObjectField: // aggregationProjectionObjectField
      case symbol_kind::S_predicate: // predicate
      case symbol_kind::S_fieldPredicate: // fieldPredicate
      case symbol_kind::S_operatorExpression: // operatorExpression
      case symbol_kind::S_existsExpr: // existsExpr
      case symbol_kind::S_typeExpr: // typeExpr
      case symbol_kind::S_commentExpr: // commentExpr
      case symbol_kind::S_notExpr: // notExpr
      case symbol_kind::S_matchMod: // matchMod
      case symbol_kind::S_logicalExpr: // logicalExpr
      case symbol_kind::S_matchExpr: // matchExpr
      case symbol_kind::S_matchText: // matchText
      case symbol_kind::S_matchWhere: // matchWhere
      case symbol_kind::S_expressionField: // expressionField
      case symbol_kind::S_asArg: // asArg
      case symbol_kind::S_formatArg: // formatArg
      case symbol_kind::S_timezoneArg: // timezoneArg
      case symbol_kind::S_hourArg: // hourArg
      case symbol_kind::S_minuteArg: // minuteArg
      case symbol_kind::S_secondArg: // secondArg
      case symbol_kind::S_millisecondArg: // millisecondArg
      case symbol_kind::S_dayArg: // dayArg
      case symbol_kind::S_isoDayOfWeekArg: // isoDayOfWeekArg
      case symbol_kind::S_isoWeekArg: // isoWeekArg
      case symbol_kind::S_iso8601Arg: // iso8601Arg
      case symbol_kind::S_monthArg: // monthArg
      case symbol_kind::S_charsArg: // charsArg
      case symbol_kind::S_optionsArg: // optionsArg
      case symbol_kind::S_sortSpec: // sortSpec
      case symbol_kind::S_findProjectField: // findProjectField
      case symbol_kind::S_findProjectionObjectField: // findProjectionObjectField
      case symbol_kind::S_valueField: // valueField
      case symbol_kind::S_onErrorArg: // onErrorArg
      case symbol_kind::S_onNullArg: // onNullArg
        value.YY_MOVE_OR_COPY< std::pair<CNode::Fieldname, CNode> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_FIELDNAME: // "fieldname"
      case symbol_kind::S_DOLLAR_PREF_FIELDNAME: // "$-prefixed fieldname"
      case symbol_kind::S_STRING: // "string"
      case symbol_kind::S_DOLLAR_STRING: // "$-prefixed string"
      case symbol_kind::S_DOLLAR_DOLLAR_STRING: // "$$-prefixed string"
      case symbol_kind::S_arg: // arg
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_typeValues: // typeValues
      case symbol_kind::S_expressions: // expressions
      case symbol_kind::S_exprZeroToTwo: // exprZeroToTwo
      case symbol_kind::S_values: // values
        value.YY_MOVE_OR_COPY< std::vector<CNode> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DOTTED_FIELDNAME: // "fieldname containing dotted path"
        value.YY_MOVE_OR_COPY< std::vector<std::string> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  ParserGen::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_BINARY: // "BinData"
        value.move< BSONBinData > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JAVASCRIPT: // "Code"
        value.move< BSONCode > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JAVASCRIPT_W_SCOPE: // "CodeWScope"
        value.move< BSONCodeWScope > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DB_POINTER: // "dbPointer"
        value.move< BSONDBRef > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_REGEX: // "regex"
        value.move< BSONRegEx > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_SYMBOL: // "Symbol"
        value.move< BSONSymbol > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_pipeline: // pipeline
      case symbol_kind::S_stageList: // stageList
      case symbol_kind::S_stage: // stage
      case symbol_kind::S_sample: // sample
      case symbol_kind::S_inhibitOptimization: // inhibitOptimization
      case symbol_kind::S_unionWith: // unionWith
      case symbol_kind::S_num: // num
      case symbol_kind::S_skip: // skip
      case symbol_kind::S_limit: // limit
      case symbol_kind::S_matchStage: // matchStage
      case symbol_kind::S_project: // project
      case symbol_kind::S_aggregationProjectFields: // aggregationProjectFields
      case symbol_kind::S_topLevelAggregationProjection: // topLevelAggregationProjection
      case symbol_kind::S_aggregationProjection: // aggregationProjection
      case symbol_kind::S_projectionCommon: // projectionCommon
      case symbol_kind::S_aggregationProjectionObject: // aggregationProjectionObject
      case symbol_kind::S_aggregationProjectionObjectFields: // aggregationProjectionObjectFields
      case symbol_kind::S_matchExpression: // matchExpression
      case symbol_kind::S_predicates: // predicates
      case symbol_kind::S_predValue: // predValue
      case symbol_kind::S_compoundMatchExprs: // compoundMatchExprs
      case symbol_kind::S_typeArray: // typeArray
      case symbol_kind::S_typeValue: // typeValue
      case symbol_kind::S_additionalExprs: // additionalExprs
      case symbol_kind::S_textArgCaseSensitive: // textArgCaseSensitive
      case symbol_kind::S_textArgDiacriticSensitive: // textArgDiacriticSensitive
      case symbol_kind::S_textArgLanguage: // textArgLanguage
      case symbol_kind::S_textArgSearch: // textArgSearch
      case symbol_kind::S_string: // string
      case symbol_kind::S_aggregationFieldPath: // aggregationFieldPath
      case symbol_kind::S_variable: // variable
      case symbol_kind::S_binary: // binary
      case symbol_kind::S_undefined: // undefined
      case symbol_kind::S_objectId: // objectId
      case symbol_kind::S_date: // date
      case symbol_kind::S_null: // null
      case symbol_kind::S_regex: // regex
      case symbol_kind::S_dbPointer: // dbPointer
      case symbol_kind::S_javascript: // javascript
      case symbol_kind::S_symbol: // symbol
      case symbol_kind::S_javascriptWScope: // javascriptWScope
      case symbol_kind::S_timestamp: // timestamp
      case symbol_kind::S_minKey: // minKey
      case symbol_kind::S_maxKey: // maxKey
      case symbol_kind::S_int: // int
      case symbol_kind::S_long: // long
      case symbol_kind::S_double: // double
      case symbol_kind::S_decimal: // decimal
      case symbol_kind::S_bool: // bool
      case symbol_kind::S_simpleValue: // simpleValue
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_nonArrayExpression: // nonArrayExpression
      case symbol_kind::S_nonArrayNonObjExpression: // nonArrayNonObjExpression
      case symbol_kind::S_nonArrayCompoundExpression: // nonArrayCompoundExpression
      case symbol_kind::S_aggregationOperator: // aggregationOperator
      case symbol_kind::S_aggregationOperatorWithoutSlice: // aggregationOperatorWithoutSlice
      case symbol_kind::S_exprFixedTwoArg: // exprFixedTwoArg
      case symbol_kind::S_exprFixedThreeArg: // exprFixedThreeArg
      case symbol_kind::S_slice: // slice
      case symbol_kind::S_expressionArray: // expressionArray
      case symbol_kind::S_expressionSingletonArray: // expressionSingletonArray
      case symbol_kind::S_singleArgExpression: // singleArgExpression
      case symbol_kind::S_expressionObject: // expressionObject
      case symbol_kind::S_expressionFields: // expressionFields
      case symbol_kind::S_maths: // maths
      case symbol_kind::S_meta: // meta
      case symbol_kind::S_trig: // trig
      case symbol_kind::S_add: // add
      case symbol_kind::S_atan2: // atan2
      case symbol_kind::S_abs: // abs
      case symbol_kind::S_ceil: // ceil
      case symbol_kind::S_divide: // divide
      case symbol_kind::S_exponent: // exponent
      case symbol_kind::S_floor: // floor
      case symbol_kind::S_ln: // ln
      case symbol_kind::S_log: // log
      case symbol_kind::S_logten: // logten
      case symbol_kind::S_mod: // mod
      case symbol_kind::S_multiply: // multiply
      case symbol_kind::S_cosineDistance: // cosineDistance
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_pow: // pow
      case symbol_kind::S_round: // round
      case symbol_kind::S_sqrt: // sqrt
      case symbol_kind::S_subtract: // subtract
      case symbol_kind::S_trunc: // trunc
      case symbol_kind::S_sin: // sin
      case symbol_kind::S_cos: // cos
      case symbol_kind::S_tan: // tan
      case symbol_kind::S_sinh: // sinh
      case symbol_kind::S_cosh: // cosh
      case symbol_kind::S_tanh: // tanh
      case symbol_kind::S_asin: // asin
      case symbol_kind::S_acos: // acos
      case symbol_kind::S_atan: // atan
      case symbol_kind::S_asinh: // asinh
      case symbol_kind::S_acosh: // acosh
      case symbol_kind::S_atanh: // atanh
      case symbol_kind::S_degreesToRadians: // degreesToRadians
      case symbol_kind::S_radiansToDegrees: // radiansToDegrees
      case symbol_kind::S_boolExprs: // boolExprs
      case symbol_kind::S_and: // and
      case symbol_kind::S_or: // or
      case symbol_kind::S_not: // not
      case symbol_kind::S_arrayExps: // arrayExps
      case symbol_kind::S_arrayElemAt: // arrayElemAt
      case symbol_kind::S_arrayToObject: // arrayToObject
      case symbol_kind::S_concatArrays: // concatArrays
      case symbol_kind::S_filter: // filter
      case symbol_kind::S_first: // first
      case symbol_kind::S_in: // in
      case symbol_kind::S_indexOfArray: // indexOfArray
      case symbol_kind::S_isArray: // isArray
      case symbol_kind::S_stringExps: // stringExps
      case symbol_kind::S_concat: // concat
      case symbol_kind::S_dateFromString: // dateFromString
      case symbol_kind::S_dateToString: // dateToString
      case symbol_kind::S_dateExps: // dateExps
      case symbol_kind::S_dateFromParts: // dateFromParts
      case symbol_kind::S_dateToParts: // dateToParts
      case symbol_kind::S_dayOfMonth: // dayOfMonth
      case symbol_kind::S_dayOfWeek: // dayOfWeek
      case symbol_kind::S_isoDayOfWeek: // isoDayOfWeek
      case symbol_kind::S_dayOfYear: // dayOfYear
      case symbol_kind::S_hour: // hour
      case symbol_kind::S_month: // month
      case symbol_kind::S_week: // week
      case symbol_kind::S_isoWeek: // isoWeek
      case symbol_kind::S_isoWeekYear: // isoWeekYear
      case symbol_kind::S_year: // year
      case symbol_kind::S_second: // second
      case symbol_kind::S_millisecond: // millisecond
      case symbol_kind::S_minute: // minute
      case symbol_kind::S_indexOfBytes: // indexOfBytes
      case symbol_kind::S_indexOfCP: // indexOfCP
      case symbol_kind::S_ltrim: // ltrim
      case symbol_kind::S_rtrim: // rtrim
      case symbol_kind::S_trim: // trim
      case symbol_kind::S_regexArgs: // regexArgs
      case symbol_kind::S_regexFind: // regexFind
      case symbol_kind::S_regexFindAll: // regexFindAll
      case symbol_kind::S_regexMatch: // regexMatch
      case symbol_kind::S_replaceOne: // replaceOne
      case symbol_kind::S_replaceAll: // replaceAll
      case symbol_kind::S_split: // split
      case symbol_kind::S_strLenBytes: // strLenBytes
      case symbol_kind::S_strLenCP: // strLenCP
      case symbol_kind::S_strcasecmp: // strcasecmp
      case symbol_kind::S_substr: // substr
      case symbol_kind::S_substrBytes: // substrBytes
      case symbol_kind::S_substrCP: // substrCP
      case symbol_kind::S_toLower: // toLower
      case symbol_kind::S_toUpper: // toUpper
      case symbol_kind::S_metaSortKeyword: // metaSortKeyword
      case symbol_kind::S_metaSort: // metaSort
      case symbol_kind::S_sortSpecs: // sortSpecs
      case symbol_kind::S_specList: // specList
      case symbol_kind::S_oneOrNegOne: // oneOrNegOne
      case symbol_kind::S_findProject: // findProject
      case symbol_kind::S_findProjectFields: // findProjectFields
      case symbol_kind::S_topLevelFindProjection: // topLevelFindProjection
      case symbol_kind::S_findProjection: // findProjection
      case symbol_kind::S_elemMatch: // elemMatch
      case symbol_kind::S_findProjectionSlice: // findProjectionSlice
      case symbol_kind::S_findProjectionObject: // findProjectionObject
      case symbol_kind::S_findProjectionObjectFields: // findProjectionObjectFields
      case symbol_kind::S_setExpression: // setExpression
      case symbol_kind::S_allElementsTrue: // allElementsTrue
      case symbol_kind::S_anyElementTrue: // anyElementTrue
      case symbol_kind::S_setDifference: // setDifference
      case symbol_kind::S_setEquals: // setEquals
      case symbol_kind::S_setIntersection: // setIntersection
      case symbol_kind::S_setIsSubset: // setIsSubset
      case symbol_kind::S_setUnion: // setUnion
      case symbol_kind::S_literalEscapes: // literalEscapes
      case symbol_kind::S_const: // const
      case symbol_kind::S_literal: // literal
      case symbol_kind::S_value: // value
      case symbol_kind::S_compoundValue: // compoundValue
      case symbol_kind::S_valueArray: // valueArray
      case symbol_kind::S_valueObject: // valueObject
      case symbol_kind::S_valueFields: // valueFields
      case symbol_kind::S_compExprs: // compExprs
      case symbol_kind::S_cmp: // cmp
      case symbol_kind::S_eq: // eq
      case symbol_kind::S_gt: // gt
      case symbol_kind::S_gte: // gte
      case symbol_kind::S_lt: // lt
      case symbol_kind::S_lte: // lte
      case symbol_kind::S_ne: // ne
      case symbol_kind::S_typeExpression: // typeExpression
      case symbol_kind::S_convert: // convert
      case symbol_kind::S_toBool: // toBool
      case symbol_kind::S_toDate: // toDate
      case symbol_kind::S_toDecimal: // toDecimal
      case symbol_kind::S_toDouble: // toDouble
      case symbol_kind::S_toInt: // toInt
      case symbol_kind::S_toLong: // toLong
      case symbol_kind::S_toObjectId: // toObjectId
      case symbol_kind::S_toString: // toString
      case symbol_kind::S_type: // type
        value.move< CNode > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_aggregationProjectionFieldname: // aggregationProjectionFieldname
      case symbol_kind::S_projectionFieldname: // projectionFieldname
      case symbol_kind::S_logicalExprField: // logicalExprField
      case symbol_kind::S_predFieldname: // predFieldname
      case symbol_kind::S_invariableUserFieldname: // invariableUserFieldname
      case symbol_kind::S_stageAsUserFieldname: // stageAsUserFieldname
      case symbol_kind::S_argAsUserFieldname: // argAsUserFieldname
      case symbol_kind::S_argAsProjectionPath: // argAsProjectionPath
      case symbol_kind::S_aggExprAsUserFieldname: // aggExprAsUserFieldname
      case symbol_kind::S_expressionFieldname: // expressionFieldname
      case symbol_kind::S_idAsUserFieldname: // idAsUserFieldname
      case symbol_kind::S_elemMatchAsUserFieldname: // elemMatchAsUserFieldname
      case symbol_kind::S_idAsProjectionPath: // idAsProjectionPath
      case symbol_kind::S_sortFieldname: // sortFieldname
      case symbol_kind::S_valueFieldname: // valueFieldname
        value.move< CNode::Fieldname > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DATE_LITERAL: // "Date"
        value.move< Date_t > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DECIMAL_OTHER: // "arbitrary decimal"
        value.move< Decimal128 > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_OBJECT_ID: // "ObjectID"
        value.move< OID > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_TIMESTAMP: // "Timestamp"
        value.move< Timestamp > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_MAX_KEY: // "maxKey"
        value.move< UserMaxKey > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_MIN_KEY: // "minKey"
        value.move< UserMinKey > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_JSNULL: // "null"
        value.move< UserNull > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_UNDEFINED: // "undefined"
        value.move< UserUndefined > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DOUBLE_OTHER: // "arbitrary double"
        value.move< double > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INT_OTHER: // "arbitrary integer"
        value.move< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_LONG_OTHER: // "arbitrary long"
        value.move< long long > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_aggregationProjectField: // aggregationProjectField
      case symbol_kind::S_aggregationProjectionObjectField: // aggregationProjectionObjectField
      case symbol_kind::S_predicate: // predicate
      case symbol_kind::S_fieldPredicate: // fieldPredicate
      case symbol_kind::S_operatorExpression: // operatorExpression
      case symbol_kind::S_existsExpr: // existsExpr
      case symbol_kind::S_typeExpr: // typeExpr
      case symbol_kind::S_commentExpr: // commentExpr
      case symbol_kind::S_notExpr: // notExpr
      case symbol_kind::S_matchMod: // matchMod
      case symbol_kind::S_logicalExpr: // logicalExpr
      case symbol_kind::S_matchExpr: // matchExpr
      case symbol_kind::S_matchText: // matchText
      case symbol_kind::S_matchWhere: // matchWhere
      case symbol_kind::S_expressionField: // expressionField
      case symbol_kind::S_asArg: // asArg
      case symbol_kind::S_formatArg: // formatArg
      case symbol_kind::S_timezoneArg: // timezoneArg
      case symbol_kind::S_hourArg: // hourArg
      case symbol_kind::S_minuteArg: // minuteArg
      case symbol_kind::S_secondArg: // secondArg
      case symbol_kind::S_millisecondArg: // millisecondArg
      case symbol_kind::S_dayArg: // dayArg
      case symbol_kind::S_isoDayOfWeekArg: // isoDayOfWeekArg
      case symbol_kind::S_isoWeekArg: // isoWeekArg
      case symbol_kind::S_iso8601Arg: // iso8601Arg
      case symbol_kind::S_monthArg: // monthArg
      case symbol_kind::S_charsArg: // charsArg
      case symbol_kind::S_optionsArg: // optionsArg
      case symbol_kind::S_sortSpec: // sortSpec
      case symbol_kind::S_findProjectField: // findProjectField
      case symbol_kind::S_findProjectionObjectField: // findProjectionObjectField
      case symbol_kind::S_valueField: // valueField
      case symbol_kind::S_onErrorArg: // onErrorArg
      case symbol_kind::S_onNullArg: // onNullArg
        value.move< std::pair<CNode::Fieldname, CNode> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_FIELDNAME: // "fieldname"
      case symbol_kind::S_DOLLAR_PREF_FIELDNAME: // "$-prefixed fieldname"
      case symbol_kind::S_STRING: // "string"
      case symbol_kind::S_DOLLAR_STRING: // "$-prefixed string"
      case symbol_kind::S_DOLLAR_DOLLAR_STRING: // "$$-prefixed string"
      case symbol_kind::S_arg: // arg
        value.move< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_typeValues: // typeValues
      case symbol_kind::S_expressions: // expressions
      case symbol_kind::S_exprZeroToTwo: // exprZeroToTwo
      case symbol_kind::S_values: // values
        value.move< std::vector<CNode> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_DOTTED_FIELDNAME: // "fieldname containing dotted path"
        value.move< std::vector<std::string> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  ParserGen::stack_symbol_type&
  ParserGen::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_BINARY: // "BinData"
        value.copy< BSONBinData > (that.value);
        break;

      case symbol_kind::S_JAVASCRIPT: // "Code"
        value.copy< BSONCode > (that.value);
        break;

      case symbol_kind::S_JAVASCRIPT_W_SCOPE: // "CodeWScope"
        value.copy< BSONCodeWScope > (that.value);
        break;

      case symbol_kind::S_DB_POINTER: // "dbPointer"
        value.copy< BSONDBRef > (that.value);
        break;

      case symbol_kind::S_REGEX: // "regex"
        value.copy< BSONRegEx > (that.value);
        break;

      case symbol_kind::S_SYMBOL: // "Symbol"
        value.copy< BSONSymbol > (that.value);
        break;

      case symbol_kind::S_pipeline: // pipeline
      case symbol_kind::S_stageList: // stageList
      case symbol_kind::S_stage: // stage
      case symbol_kind::S_sample: // sample
      case symbol_kind::S_inhibitOptimization: // inhibitOptimization
      case symbol_kind::S_unionWith: // unionWith
      case symbol_kind::S_num: // num
      case symbol_kind::S_skip: // skip
      case symbol_kind::S_limit: // limit
      case symbol_kind::S_matchStage: // matchStage
      case symbol_kind::S_project: // project
      case symbol_kind::S_aggregationProjectFields: // aggregationProjectFields
      case symbol_kind::S_topLevelAggregationProjection: // topLevelAggregationProjection
      case symbol_kind::S_aggregationProjection: // aggregationProjection
      case symbol_kind::S_projectionCommon: // projectionCommon
      case symbol_kind::S_aggregationProjectionObject: // aggregationProjectionObject
      case symbol_kind::S_aggregationProjectionObjectFields: // aggregationProjectionObjectFields
      case symbol_kind::S_matchExpression: // matchExpression
      case symbol_kind::S_predicates: // predicates
      case symbol_kind::S_predValue: // predValue
      case symbol_kind::S_compoundMatchExprs: // compoundMatchExprs
      case symbol_kind::S_typeArray: // typeArray
      case symbol_kind::S_typeValue: // typeValue
      case symbol_kind::S_additionalExprs: // additionalExprs
      case symbol_kind::S_textArgCaseSensitive: // textArgCaseSensitive
      case symbol_kind::S_textArgDiacriticSensitive: // textArgDiacriticSensitive
      case symbol_kind::S_textArgLanguage: // textArgLanguage
      case symbol_kind::S_textArgSearch: // textArgSearch
      case symbol_kind::S_string: // string
      case symbol_kind::S_aggregationFieldPath: // aggregationFieldPath
      case symbol_kind::S_variable: // variable
      case symbol_kind::S_binary: // binary
      case symbol_kind::S_undefined: // undefined
      case symbol_kind::S_objectId: // objectId
      case symbol_kind::S_date: // date
      case symbol_kind::S_null: // null
      case symbol_kind::S_regex: // regex
      case symbol_kind::S_dbPointer: // dbPointer
      case symbol_kind::S_javascript: // javascript
      case symbol_kind::S_symbol: // symbol
      case symbol_kind::S_javascriptWScope: // javascriptWScope
      case symbol_kind::S_timestamp: // timestamp
      case symbol_kind::S_minKey: // minKey
      case symbol_kind::S_maxKey: // maxKey
      case symbol_kind::S_int: // int
      case symbol_kind::S_long: // long
      case symbol_kind::S_double: // double
      case symbol_kind::S_decimal: // decimal
      case symbol_kind::S_bool: // bool
      case symbol_kind::S_simpleValue: // simpleValue
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_nonArrayExpression: // nonArrayExpression
      case symbol_kind::S_nonArrayNonObjExpression: // nonArrayNonObjExpression
      case symbol_kind::S_nonArrayCompoundExpression: // nonArrayCompoundExpression
      case symbol_kind::S_aggregationOperator: // aggregationOperator
      case symbol_kind::S_aggregationOperatorWithoutSlice: // aggregationOperatorWithoutSlice
      case symbol_kind::S_exprFixedTwoArg: // exprFixedTwoArg
      case symbol_kind::S_exprFixedThreeArg: // exprFixedThreeArg
      case symbol_kind::S_slice: // slice
      case symbol_kind::S_expressionArray: // expressionArray
      case symbol_kind::S_expressionSingletonArray: // expressionSingletonArray
      case symbol_kind::S_singleArgExpression: // singleArgExpression
      case symbol_kind::S_expressionObject: // expressionObject
      case symbol_kind::S_expressionFields: // expressionFields
      case symbol_kind::S_maths: // maths
      case symbol_kind::S_meta: // meta
      case symbol_kind::S_trig: // trig
      case symbol_kind::S_add: // add
      case symbol_kind::S_atan2: // atan2
      case symbol_kind::S_abs: // abs
      case symbol_kind::S_ceil: // ceil
      case symbol_kind::S_divide: // divide
      case symbol_kind::S_exponent: // exponent
      case symbol_kind::S_floor: // floor
      case symbol_kind::S_ln: // ln
      case symbol_kind::S_log: // log
      case symbol_kind::S_logten: // logten
      case symbol_kind::S_mod: // mod
      case symbol_kind::S_multiply: // multiply
      case symbol_kind::S_cosineDistance: // cosineDistance
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_pow: // pow
      case symbol_kind::S_round: // round
      case symbol_kind::S_sqrt: // sqrt
      case symbol_kind::S_subtract: // subtract
      case symbol_kind::S_trunc: // trunc
      case symbol_kind::S_sin: // sin
      case symbol_kind::S_cos: // cos
      case symbol_kind::S_tan: // tan
      case symbol_kind::S_sinh: // sinh
      case symbol_kind::S_cosh: // cosh
      case symbol_kind::S_tanh: // tanh
      case symbol_kind::S_asin: // asin
      case symbol_kind::S_acos: // acos
      case symbol_kind::S_atan: // atan
      case symbol_kind::S_asinh: // asinh
      case symbol_kind::S_acosh: // acosh
      case symbol_kind::S_atanh: // atanh
      case symbol_kind::S_degreesToRadians: // degreesToRadians
      case symbol_kind::S_radiansToDegrees: // radiansToDegrees
      case symbol_kind::S_boolExprs: // boolExprs
      case symbol_kind::S_and: // and
      case symbol_kind::S_or: // or
      case symbol_kind::S_not: // not
      case symbol_kind::S_arrayExps: // arrayExps
      case symbol_kind::S_arrayElemAt: // arrayElemAt
      case symbol_kind::S_arrayToObject: // arrayToObject
      case symbol_kind::S_concatArrays: // concatArrays
      case symbol_kind::S_filter: // filter
      case symbol_kind::S_first: // first
      case symbol_kind::S_in: // in
      case symbol_kind::S_indexOfArray: // indexOfArray
      case symbol_kind::S_isArray: // isArray
      case symbol_kind::S_stringExps: // stringExps
      case symbol_kind::S_concat: // concat
      case symbol_kind::S_dateFromString: // dateFromString
      case symbol_kind::S_dateToString: // dateToString
      case symbol_kind::S_dateExps: // dateExps
      case symbol_kind::S_dateFromParts: // dateFromParts
      case symbol_kind::S_dateToParts: // dateToParts
      case symbol_kind::S_dayOfMonth: // dayOfMonth
      case symbol_kind::S_dayOfWeek: // dayOfWeek
      case symbol_kind::S_isoDayOfWeek: // isoDayOfWeek
      case symbol_kind::S_dayOfYear: // dayOfYear
      case symbol_kind::S_hour: // hour
      case symbol_kind::S_month: // month
      case symbol_kind::S_week: // week
      case symbol_kind::S_isoWeek: // isoWeek
      case symbol_kind::S_isoWeekYear: // isoWeekYear
      case symbol_kind::S_year: // year
      case symbol_kind::S_second: // second
      case symbol_kind::S_millisecond: // millisecond
      case symbol_kind::S_minute: // minute
      case symbol_kind::S_indexOfBytes: // indexOfBytes
      case symbol_kind::S_indexOfCP: // indexOfCP
      case symbol_kind::S_ltrim: // ltrim
      case symbol_kind::S_rtrim: // rtrim
      case symbol_kind::S_trim: // trim
      case symbol_kind::S_regexArgs: // regexArgs
      case symbol_kind::S_regexFind: // regexFind
      case symbol_kind::S_regexFindAll: // regexFindAll
      case symbol_kind::S_regexMatch: // regexMatch
      case symbol_kind::S_replaceOne: // replaceOne
      case symbol_kind::S_replaceAll: // replaceAll
      case symbol_kind::S_split: // split
      case symbol_kind::S_strLenBytes: // strLenBytes
      case symbol_kind::S_strLenCP: // strLenCP
      case symbol_kind::S_strcasecmp: // strcasecmp
      case symbol_kind::S_substr: // substr
      case symbol_kind::S_substrBytes: // substrBytes
      case symbol_kind::S_substrCP: // substrCP
      case symbol_kind::S_toLower: // toLower
      case symbol_kind::S_toUpper: // toUpper
      case symbol_kind::S_metaSortKeyword: // metaSortKeyword
      case symbol_kind::S_metaSort: // metaSort
      case symbol_kind::S_sortSpecs: // sortSpecs
      case symbol_kind::S_specList: // specList
      case symbol_kind::S_oneOrNegOne: // oneOrNegOne
      case symbol_kind::S_findProject: // findProject
      case symbol_kind::S_findProjectFields: // findProjectFields
      case symbol_kind::S_topLevelFindProjection: // topLevelFindProjection
      case symbol_kind::S_findProjection: // findProjection
      case symbol_kind::S_elemMatch: // elemMatch
      case symbol_kind::S_findProjectionSlice: // findProjectionSlice
      case symbol_kind::S_findProjectionObject: // findProjectionObject
      case symbol_kind::S_findProjectionObjectFields: // findProjectionObjectFields
      case symbol_kind::S_setExpression: // setExpression
      case symbol_kind::S_allElementsTrue: // allElementsTrue
      case symbol_kind::S_anyElementTrue: // anyElementTrue
      case symbol_kind::S_setDifference: // setDifference
      case symbol_kind::S_setEquals: // setEquals
      case symbol_kind::S_setIntersection: // setIntersection
      case symbol_kind::S_setIsSubset: // setIsSubset
      case symbol_kind::S_setUnion: // setUnion
      case symbol_kind::S_literalEscapes: // literalEscapes
      case symbol_kind::S_const: // const
      case symbol_kind::S_literal: // literal
      case symbol_kind::S_value: // value
      case symbol_kind::S_compoundValue: // compoundValue
      case symbol_kind::S_valueArray: // valueArray
      case symbol_kind::S_valueObject: // valueObject
      case symbol_kind::S_valueFields: // valueFields
      case symbol_kind::S_compExprs: // compExprs
      case symbol_kind::S_cmp: // cmp
      case symbol_kind::S_eq: // eq
      case symbol_kind::S_gt: // gt
      case symbol_kind::S_gte: // gte
      case symbol_kind::S_lt: // lt
      case symbol_kind::S_lte: // lte
      case symbol_kind::S_ne: // ne
      case symbol_kind::S_typeExpression: // typeExpression
      case symbol_kind::S_convert: // convert
      case symbol_kind::S_toBool: // toBool
      case symbol_kind::S_toDate: // toDate
      case symbol_kind::S_toDecimal: // toDecimal
      case symbol_kind::S_toDouble: // toDouble
      case symbol_kind::S_toInt: // toInt
      case symbol_kind::S_toLong: // toLong
      case symbol_kind::S_toObjectId: // toObjectId
      case symbol_kind::S_toString: // toString
      case symbol_kind::S_type: // type
        value.copy< CNode > (that.value);
        break;

      case symbol_kind::S_aggregationProjectionFieldname: // aggregationProjectionFieldname
      case symbol_kind::S_projectionFieldname: // projectionFieldname
      case symbol_kind::S_logicalExprField: // logicalExprField
      case symbol_kind::S_predFieldname: // predFieldname
      case symbol_kind::S_invariableUserFieldname: // invariableUserFieldname
      case symbol_kind::S_stageAsUserFieldname: // stageAsUserFieldname
      case symbol_kind::S_argAsUserFieldname: // argAsUserFieldname
      case symbol_kind::S_argAsProjectionPath: // argAsProjectionPath
      case symbol_kind::S_aggExprAsUserFieldname: // aggExprAsUserFieldname
      case symbol_kind::S_expressionFieldname: // expressionFieldname
      case symbol_kind::S_idAsUserFieldname: // idAsUserFieldname
      case symbol_kind::S_elemMatchAsUserFieldname: // elemMatchAsUserFieldname
      case symbol_kind::S_idAsProjectionPath: // idAsProjectionPath
      case symbol_kind::S_sortFieldname: // sortFieldname
      case symbol_kind::S_valueFieldname: // valueFieldname
        value.copy< CNode::Fieldname > (that.value);
        break;

      case symbol_kind::S_DATE_LITERAL: // "Date"
        value.copy< Date_t > (that.value);
        break;

      case symbol_kind::S_DECIMAL_OTHER: // "arbitrary decimal"
        value.copy< Decimal128 > (that.value);
        break;

      case symbol_kind::S_OBJECT_ID: // "ObjectID"
        value.copy< OID > (that.value);
        break;

      case symbol_kind::S_TIMESTAMP: // "Timestamp"
        value.copy< Timestamp > (that.value);
        break;

      case symbol_kind::S_MAX_KEY: // "maxKey"
        value.copy< UserMaxKey > (that.value);
        break;

      case symbol_kind::S_MIN_KEY: // "minKey"
        value.copy< UserMinKey > (that.value);
        break;

      case symbol_kind::S_JSNULL: // "null"
        value.copy< UserNull > (that.value);
        break;

      case symbol_kind::S_UNDEFINED: // "undefined"
        value.copy< UserUndefined > (that.value);
        break;

      case symbol_kind::S_DOUBLE_OTHER: // "arbitrary double"
        value.copy< double > (that.value);
        break;

      case symbol_kind::S_INT_OTHER: // "arbitrary integer"
        value.copy< int > (that.value);
        break;

      case symbol_kind::S_LONG_OTHER: // "arbitrary long"
        value.copy< long long > (that.value);
        break;

      case symbol_kind::S_aggregationProjectField: // aggregationProjectField
      case symbol_kind::S_aggregationProjectionObjectField: // aggregationProjectionObjectField
      case symbol_kind::S_predicate: // predicate
      case symbol_kind::S_fieldPredicate: // fieldPredicate
      case symbol_kind::S_operatorExpression: // operatorExpression
      case symbol_kind::S_existsExpr: // existsExpr
      case symbol_kind::S_typeExpr: // typeExpr
      case symbol_kind::S_commentExpr: // commentExpr
      case symbol_kind::S_notExpr: // notExpr
      case symbol_kind::S_matchMod: // matchMod
      case symbol_kind::S_logicalExpr: // logicalExpr
      case symbol_kind::S_matchExpr: // matchExpr
      case symbol_kind::S_matchText: // matchText
      case symbol_kind::S_matchWhere: // matchWhere
      case symbol_kind::S_expressionField: // expressionField
      case symbol_kind::S_asArg: // asArg
      case symbol_kind::S_formatArg: // formatArg
      case symbol_kind::S_timezoneArg: // timezoneArg
      case symbol_kind::S_hourArg: // hourArg
      case symbol_kind::S_minuteArg: // minuteArg
      case symbol_kind::S_secondArg: // secondArg
      case symbol_kind::S_millisecondArg: // millisecondArg
      case symbol_kind::S_dayArg: // dayArg
      case symbol_kind::S_isoDayOfWeekArg: // isoDayOfWeekArg
      case symbol_kind::S_isoWeekArg: // isoWeekArg
      case symbol_kind::S_iso8601Arg: // iso8601Arg
      case symbol_kind::S_monthArg: // monthArg
      case symbol_kind::S_charsArg: // charsArg
      case symbol_kind::S_optionsArg: // optionsArg
      case symbol_kind::S_sortSpec: // sortSpec
      case symbol_kind::S_findProjectField: // findProjectField
      case symbol_kind::S_findProjectionObjectField: // findProjectionObjectField
      case symbol_kind::S_valueField: // valueField
      case symbol_kind::S_onErrorArg: // onErrorArg
      case symbol_kind::S_onNullArg: // onNullArg
        value.copy< std::pair<CNode::Fieldname, CNode> > (that.value);
        break;

      case symbol_kind::S_FIELDNAME: // "fieldname"
      case symbol_kind::S_DOLLAR_PREF_FIELDNAME: // "$-prefixed fieldname"
      case symbol_kind::S_STRING: // "string"
      case symbol_kind::S_DOLLAR_STRING: // "$-prefixed string"
      case symbol_kind::S_DOLLAR_DOLLAR_STRING: // "$$-prefixed string"
      case symbol_kind::S_arg: // arg
        value.copy< std::string > (that.value);
        break;

      case symbol_kind::S_typeValues: // typeValues
      case symbol_kind::S_expressions: // expressions
      case symbol_kind::S_exprZeroToTwo: // exprZeroToTwo
      case symbol_kind::S_values: // values
        value.copy< std::vector<CNode> > (that.value);
        break;

      case symbol_kind::S_DOTTED_FIELDNAME: // "fieldname containing dotted path"
        value.copy< std::vector<std::string> > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  ParserGen::stack_symbol_type&
  ParserGen::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_BINARY: // "BinData"
        value.move< BSONBinData > (that.value);
        break;

      case symbol_kind::S_JAVASCRIPT: // "Code"
        value.move< BSONCode > (that.value);
        break;

      case symbol_kind::S_JAVASCRIPT_W_SCOPE: // "CodeWScope"
        value.move< BSONCodeWScope > (that.value);
        break;

      case symbol_kind::S_DB_POINTER: // "dbPointer"
        value.move< BSONDBRef > (that.value);
        break;

      case symbol_kind::S_REGEX: // "regex"
        value.move< BSONRegEx > (that.value);
        break;

      case symbol_kind::S_SYMBOL: // "Symbol"
        value.move< BSONSymbol > (that.value);
        break;

      case symbol_kind::S_pipeline: // pipeline
      case symbol_kind::S_stageList: // stageList
      case symbol_kind::S_stage: // stage
      case symbol_kind::S_sample: // sample
      case symbol_kind::S_inhibitOptimization: // inhibitOptimization
      case symbol_kind::S_unionWith: // unionWith
      case symbol_kind::S_num: // num
      case symbol_kind::S_skip: // skip
      case symbol_kind::S_limit: // limit
      case symbol_kind::S_matchStage: // matchStage
      case symbol_kind::S_project: // project
      case symbol_kind::S_aggregationProjectFields: // aggregationProjectFields
      case symbol_kind::S_topLevelAggregationProjection: // topLevelAggregationProjection
      case symbol_kind::S_aggregationProjection: // aggregationProjection
      case symbol_kind::S_projectionCommon: // projectionCommon
      case symbol_kind::S_aggregationProjectionObject: // aggregationProjectionObject
      case symbol_kind::S_aggregationProjectionObjectFields: // aggregationProjectionObjectFields
      case symbol_kind::S_matchExpression: // matchExpression
      case symbol_kind::S_predicates: // predicates
      case symbol_kind::S_predValue: // predValue
      case symbol_kind::S_compoundMatchExprs: // compoundMatchExprs
      case symbol_kind::S_typeArray: // typeArray
      case symbol_kind::S_typeValue: // typeValue
      case symbol_kind::S_additionalExprs: // additionalExprs
      case symbol_kind::S_textArgCaseSensitive: // textArgCaseSensitive
      case symbol_kind::S_textArgDiacriticSensitive: // textArgDiacriticSensitive
      case symbol_kind::S_textArgLanguage: // textArgLanguage
      case symbol_kind::S_textArgSearch: // textArgSearch
      case symbol_kind::S_string: // string
      case symbol_kind::S_aggregationFieldPath: // aggregationFieldPath
      case symbol_kind::S_variable: // variable
      case symbol_kind::S_binary: // binary
      case symbol_kind::S_undefined: // undefined
      case symbol_kind::S_objectId: // objectId
      case symbol_kind::S_date: // date
      case symbol_kind::S_null: // null
      case symbol_kind::S_regex: // regex
      case symbol_kind::S_dbPointer: // dbPointer
      case symbol_kind::S_javascript: // javascript
      case symbol_kind::S_symbol: // symbol
      case symbol_kind::S_javascriptWScope: // javascriptWScope
      case symbol_kind::S_timestamp: // timestamp
      case symbol_kind::S_minKey: // minKey
      case symbol_kind::S_maxKey: // maxKey
      case symbol_kind::S_int: // int
      case symbol_kind::S_long: // long
      case symbol_kind::S_double: // double
      case symbol_kind::S_decimal: // decimal
      case symbol_kind::S_bool: // bool
      case symbol_kind::S_simpleValue: // simpleValue
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_nonArrayExpression: // nonArrayExpression
      case symbol_kind::S_nonArrayNonObjExpression: // nonArrayNonObjExpression
      case symbol_kind::S_nonArrayCompoundExpression: // nonArrayCompoundExpression
      case symbol_kind::S_aggregationOperator: // aggregationOperator
      case symbol_kind::S_aggregationOperatorWithoutSlice: // aggregationOperatorWithoutSlice
      case symbol_kind::S_exprFixedTwoArg: // exprFixedTwoArg
      case symbol_kind::S_exprFixedThreeArg: // exprFixedThreeArg
      case symbol_kind::S_slice: // slice
      case symbol_kind::S_expressionArray: // expressionArray
      case symbol_kind::S_expressionSingletonArray: // expressionSingletonArray
      case symbol_kind::S_singleArgExpression: // singleArgExpression
      case symbol_kind::S_expressionObject: // expressionObject
      case symbol_kind::S_expressionFields: // expressionFields
      case symbol_kind::S_maths: // maths
      case symbol_kind::S_meta: // meta
      case symbol_kind::S_trig: // trig
      case symbol_kind::S_add: // add
      case symbol_kind::S_atan2: // atan2
      case symbol_kind::S_abs: // abs
      case symbol_kind::S_ceil: // ceil
      case symbol_kind::S_divide: // divide
      case symbol_kind::S_exponent: // exponent
      case symbol_kind::S_floor: // floor
      case symbol_kind::S_ln: // ln
      case symbol_kind::S_log: // log
      case symbol_kind::S_logten: // logten
      case symbol_kind::S_mod: // mod
      case symbol_kind::S_multiply: // multiply
      case symbol_kind::S_cosineDistance: // cosineDistance
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_pow: // pow
      case symbol_kind::S_round: // round
      case symbol_kind::S_sqrt: // sqrt
      case symbol_kind::S_subtract: // subtract
      case symbol_kind::S_trunc: // trunc
      case symbol_kind::S_sin: // sin
      case symbol_kind::S_cos: // cos
      case symbol_kind::S_tan: // tan
      case symbol_kind::S_sinh: // sinh
      case symbol_kind::S_cosh: // cosh
      case symbol_kind::S_tanh: // tanh
      case symbol_kind::S_asin: // asin
      case symbol_kind::S_acos: // acos
      case symbol_kind::S_atan: // atan
      case symbol_kind::S_asinh: // asinh
      case symbol_kind::S_acosh: // acosh
      case symbol_kind::S_atanh: // atanh
      case symbol_kind::S_degreesToRadians: // degreesToRadians
      case symbol_kind::S_radiansToDegrees: // radiansToDegrees
      case symbol_kind::S_boolExprs: // boolExprs
      case symbol_kind::S_and: // and
      case symbol_kind::S_or: // or
      case symbol_kind::S_not: // not
      case symbol_kind::S_arrayExps: // arrayExps
      case symbol_kind::S_arrayElemAt: // arrayElemAt
      case symbol_kind::S_arrayToObject: // arrayToObject
      case symbol_kind::S_concatArrays: // concatArrays
      case symbol_kind::S_filter: // filter
      case symbol_kind::S_first: // first
      case symbol_kind::S_in: // in
      case symbol_kind::S_indexOfArray: // indexOfArray
      case symbol_kind::S_isArray: // isArray
      case symbol_kind::S_stringExps: // stringExps
      case symbol_kind::S_concat: // concat
      case symbol_kind::S_dateFromString: // dateFromString
      case symbol_kind::S_dateToString: // dateToString
      case symbol_kind::S_dateExps: // dateExps
      case symbol_kind::S_dateFromParts: // dateFromParts
      case symbol_kind::S_dateToParts: // dateToParts
      case symbol_kind::S_dayOfMonth: // dayOfMonth
      case symbol_kind::S_dayOfWeek: // dayOfWeek
      case symbol_kind::S_isoDayOfWeek: // isoDayOfWeek
      case symbol_kind::S_dayOfYear: // dayOfYear
      case symbol_kind::S_hour: // hour
      case symbol_kind::S_month: // month
      case symbol_kind::S_week: // week
      case symbol_kind::S_isoWeek: // isoWeek
      case symbol_kind::S_isoWeekYear: // isoWeekYear
      case symbol_kind::S_year: // year
      case symbol_kind::S_second: // second
      case symbol_kind::S_millisecond: // millisecond
      case symbol_kind::S_minute: // minute
      case symbol_kind::S_indexOfBytes: // indexOfBytes
      case symbol_kind::S_indexOfCP: // indexOfCP
      case symbol_kind::S_ltrim: // ltrim
      case symbol_kind::S_rtrim: // rtrim
      case symbol_kind::S_trim: // trim
      case symbol_kind::S_regexArgs: // regexArgs
      case symbol_kind::S_regexFind: // regexFind
      case symbol_kind::S_regexFindAll: // regexFindAll
      case symbol_kind::S_regexMatch: // regexMatch
      case symbol_kind::S_replaceOne: // replaceOne
      case symbol_kind::S_replaceAll: // replaceAll
      case symbol_kind::S_split: // split
      case symbol_kind::S_strLenBytes: // strLenBytes
      case symbol_kind::S_strLenCP: // strLenCP
      case symbol_kind::S_strcasecmp: // strcasecmp
      case symbol_kind::S_substr: // substr
      case symbol_kind::S_substrBytes: // substrBytes
      case symbol_kind::S_substrCP: // substrCP
      case symbol_kind::S_toLower: // toLower
      case symbol_kind::S_toUpper: // toUpper
      case symbol_kind::S_metaSortKeyword: // metaSortKeyword
      case symbol_kind::S_metaSort: // metaSort
      case symbol_kind::S_sortSpecs: // sortSpecs
      case symbol_kind::S_specList: // specList
      case symbol_kind::S_oneOrNegOne: // oneOrNegOne
      case symbol_kind::S_findProject: // findProject
      case symbol_kind::S_findProjectFields: // findProjectFields
      case symbol_kind::S_topLevelFindProjection: // topLevelFindProjection
      case symbol_kind::S_findProjection: // findProjection
      case symbol_kind::S_elemMatch: // elemMatch
      case symbol_kind::S_findProjectionSlice: // findProjectionSlice
      case symbol_kind::S_findProjectionObject: // findProjectionObject
      case symbol_kind::S_findProjectionObjectFields: // findProjectionObjectFields
      case symbol_kind::S_setExpression: // setExpression
      case symbol_kind::S_allElementsTrue: // allElementsTrue
      case symbol_kind::S_anyElementTrue: // anyElementTrue
      case symbol_kind::S_setDifference: // setDifference
      case symbol_kind::S_setEquals: // setEquals
      case symbol_kind::S_setIntersection: // setIntersection
      case symbol_kind::S_setIsSubset: // setIsSubset
      case symbol_kind::S_setUnion: // setUnion
      case symbol_kind::S_literalEscapes: // literalEscapes
      case symbol_kind::S_const: // const
      case symbol_kind::S_literal: // literal
      case symbol_kind::S_value: // value
      case symbol_kind::S_compoundValue: // compoundValue
      case symbol_kind::S_valueArray: // valueArray
      case symbol_kind::S_valueObject: // valueObject
      case symbol_kind::S_valueFields: // valueFields
      case symbol_kind::S_compExprs: // compExprs
      case symbol_kind::S_cmp: // cmp
      case symbol_kind::S_eq: // eq
      case symbol_kind::S_gt: // gt
      case symbol_kind::S_gte: // gte
      case symbol_kind::S_lt: // lt
      case symbol_kind::S_lte: // lte
      case symbol_kind::S_ne: // ne
      case symbol_kind::S_typeExpression: // typeExpression
      case symbol_kind::S_convert: // convert
      case symbol_kind::S_toBool: // toBool
      case symbol_kind::S_toDate: // toDate
      case symbol_kind::S_toDecimal: // toDecimal
      case symbol_kind::S_toDouble: // toDouble
      case symbol_kind::S_toInt: // toInt
      case symbol_kind::S_toLong: // toLong
      case symbol_kind::S_toObjectId: // toObjectId
      case symbol_kind::S_toString: // toString
      case symbol_kind::S_type: // type
        value.move< CNode > (that.value);
        break;

      case symbol_kind::S_aggregationProjectionFieldname: // aggregationProjectionFieldname
      case symbol_kind::S_projectionFieldname: // projectionFieldname
      case symbol_kind::S_logicalExprField: // logicalExprField
      case symbol_kind::S_predFieldname: // predFieldname
      case symbol_kind::S_invariableUserFieldname: // invariableUserFieldname
      case symbol_kind::S_stageAsUserFieldname: // stageAsUserFieldname
      case symbol_kind::S_argAsUserFieldname: // argAsUserFieldname
      case symbol_kind::S_argAsProjectionPath: // argAsProjectionPath
      case symbol_kind::S_aggExprAsUserFieldname: // aggExprAsUserFieldname
      case symbol_kind::S_expressionFieldname: // expressionFieldname
      case symbol_kind::S_idAsUserFieldname: // idAsUserFieldname
      case symbol_kind::S_elemMatchAsUserFieldname: // elemMatchAsUserFieldname
      case symbol_kind::S_idAsProjectionPath: // idAsProjectionPath
      case symbol_kind::S_sortFieldname: // sortFieldname
      case symbol_kind::S_valueFieldname: // valueFieldname
        value.move< CNode::Fieldname > (that.value);
        break;

      case symbol_kind::S_DATE_LITERAL: // "Date"
        value.move< Date_t > (that.value);
        break;

      case symbol_kind::S_DECIMAL_OTHER: // "arbitrary decimal"
        value.move< Decimal128 > (that.value);
        break;

      case symbol_kind::S_OBJECT_ID: // "ObjectID"
        value.move< OID > (that.value);
        break;

      case symbol_kind::S_TIMESTAMP: // "Timestamp"
        value.move< Timestamp > (that.value);
        break;

      case symbol_kind::S_MAX_KEY: // "maxKey"
        value.move< UserMaxKey > (that.value);
        break;

      case symbol_kind::S_MIN_KEY: // "minKey"
        value.move< UserMinKey > (that.value);
        break;

      case symbol_kind::S_JSNULL: // "null"
        value.move< UserNull > (that.value);
        break;

      case symbol_kind::S_UNDEFINED: // "undefined"
        value.move< UserUndefined > (that.value);
        break;

      case symbol_kind::S_DOUBLE_OTHER: // "arbitrary double"
        value.move< double > (that.value);
        break;

      case symbol_kind::S_INT_OTHER: // "arbitrary integer"
        value.move< int > (that.value);
        break;

      case symbol_kind::S_LONG_OTHER: // "arbitrary long"
        value.move< long long > (that.value);
        break;

      case symbol_kind::S_aggregationProjectField: // aggregationProjectField
      case symbol_kind::S_aggregationProjectionObjectField: // aggregationProjectionObjectField
      case symbol_kind::S_predicate: // predicate
      case symbol_kind::S_fieldPredicate: // fieldPredicate
      case symbol_kind::S_operatorExpression: // operatorExpression
      case symbol_kind::S_existsExpr: // existsExpr
      case symbol_kind::S_typeExpr: // typeExpr
      case symbol_kind::S_commentExpr: // commentExpr
      case symbol_kind::S_notExpr: // notExpr
      case symbol_kind::S_matchMod: // matchMod
      case symbol_kind::S_logicalExpr: // logicalExpr
      case symbol_kind::S_matchExpr: // matchExpr
      case symbol_kind::S_matchText: // matchText
      case symbol_kind::S_matchWhere: // matchWhere
      case symbol_kind::S_expressionField: // expressionField
      case symbol_kind::S_asArg: // asArg
      case symbol_kind::S_formatArg: // formatArg
      case symbol_kind::S_timezoneArg: // timezoneArg
      case symbol_kind::S_hourArg: // hourArg
      case symbol_kind::S_minuteArg: // minuteArg
      case symbol_kind::S_secondArg: // secondArg
      case symbol_kind::S_millisecondArg: // millisecondArg
      case symbol_kind::S_dayArg: // dayArg
      case symbol_kind::S_isoDayOfWeekArg: // isoDayOfWeekArg
      case symbol_kind::S_isoWeekArg: // isoWeekArg
      case symbol_kind::S_iso8601Arg: // iso8601Arg
      case symbol_kind::S_monthArg: // monthArg
      case symbol_kind::S_charsArg: // charsArg
      case symbol_kind::S_optionsArg: // optionsArg
      case symbol_kind::S_sortSpec: // sortSpec
      case symbol_kind::S_findProjectField: // findProjectField
      case symbol_kind::S_findProjectionObjectField: // findProjectionObjectField
      case symbol_kind::S_valueField: // valueField
      case symbol_kind::S_onErrorArg: // onErrorArg
      case symbol_kind::S_onNullArg: // onNullArg
        value.move< std::pair<CNode::Fieldname, CNode> > (that.value);
        break;

      case symbol_kind::S_FIELDNAME: // "fieldname"
      case symbol_kind::S_DOLLAR_PREF_FIELDNAME: // "$-prefixed fieldname"
      case symbol_kind::S_STRING: // "string"
      case symbol_kind::S_DOLLAR_STRING: // "$-prefixed string"
      case symbol_kind::S_DOLLAR_DOLLAR_STRING: // "$$-prefixed string"
      case symbol_kind::S_arg: // arg
        value.move< std::string > (that.value);
        break;

      case symbol_kind::S_typeValues: // typeValues
      case symbol_kind::S_expressions: // expressions
      case symbol_kind::S_exprZeroToTwo: // exprZeroToTwo
      case symbol_kind::S_values: // values
        value.move< std::vector<CNode> > (that.value);
        break;

      case symbol_kind::S_DOTTED_FIELDNAME: // "fieldname containing dotted path"
        value.move< std::vector<std::string> > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  ParserGen::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  ParserGen::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  ParserGen::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  ParserGen::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  ParserGen::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  ParserGen::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  ParserGen::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  ParserGen::debug_level_type
  ParserGen::debug_level () const
  {
    return yydebug_;
  }

  void
  ParserGen::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  ParserGen::state_type
  ParserGen::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  ParserGen::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  ParserGen::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  ParserGen::operator() ()
  {
    return parse ();
  }

  int
  ParserGen::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            symbol_type yylookahead (yylex (lexer));
            yyla.move (yylookahead);
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_BINARY: // "BinData"
        yylhs.value.emplace< BSONBinData > ();
        break;

      case symbol_kind::S_JAVASCRIPT: // "Code"
        yylhs.value.emplace< BSONCode > ();
        break;

      case symbol_kind::S_JAVASCRIPT_W_SCOPE: // "CodeWScope"
        yylhs.value.emplace< BSONCodeWScope > ();
        break;

      case symbol_kind::S_DB_POINTER: // "dbPointer"
        yylhs.value.emplace< BSONDBRef > ();
        break;

      case symbol_kind::S_REGEX: // "regex"
        yylhs.value.emplace< BSONRegEx > ();
        break;

      case symbol_kind::S_SYMBOL: // "Symbol"
        yylhs.value.emplace< BSONSymbol > ();
        break;

      case symbol_kind::S_pipeline: // pipeline
      case symbol_kind::S_stageList: // stageList
      case symbol_kind::S_stage: // stage
      case symbol_kind::S_sample: // sample
      case symbol_kind::S_inhibitOptimization: // inhibitOptimization
      case symbol_kind::S_unionWith: // unionWith
      case symbol_kind::S_num: // num
      case symbol_kind::S_skip: // skip
      case symbol_kind::S_limit: // limit
      case symbol_kind::S_matchStage: // matchStage
      case symbol_kind::S_project: // project
      case symbol_kind::S_aggregationProjectFields: // aggregationProjectFields
      case symbol_kind::S_topLevelAggregationProjection: // topLevelAggregationProjection
      case symbol_kind::S_aggregationProjection: // aggregationProjection
      case symbol_kind::S_projectionCommon: // projectionCommon
      case symbol_kind::S_aggregationProjectionObject: // aggregationProjectionObject
      case symbol_kind::S_aggregationProjectionObjectFields: // aggregationProjectionObjectFields
      case symbol_kind::S_matchExpression: // matchExpression
      case symbol_kind::S_predicates: // predicates
      case symbol_kind::S_predValue: // predValue
      case symbol_kind::S_compoundMatchExprs: // compoundMatchExprs
      case symbol_kind::S_typeArray: // typeArray
      case symbol_kind::S_typeValue: // typeValue
      case symbol_kind::S_additionalExprs: // additionalExprs
      case symbol_kind::S_textArgCaseSensitive: // textArgCaseSensitive
      case symbol_kind::S_textArgDiacriticSensitive: // textArgDiacriticSensitive
      case symbol_kind::S_textArgLanguage: // textArgLanguage
      case symbol_kind::S_textArgSearch: // textArgSearch
      case symbol_kind::S_string: // string
      case symbol_kind::S_aggregationFieldPath: // aggregationFieldPath
      case symbol_kind::S_variable: // variable
      case symbol_kind::S_binary: // binary
      case symbol_kind::S_undefined: // undefined
      case symbol_kind::S_objectId: // objectId
      case symbol_kind::S_date: // date
      case symbol_kind::S_null: // null
      case symbol_kind::S_regex: // regex
      case symbol_kind::S_dbPointer: // dbPointer
      case symbol_kind::S_javascript: // javascript
      case symbol_kind::S_symbol: // symbol
      case symbol_kind::S_javascriptWScope: // javascriptWScope
      case symbol_kind::S_timestamp: // timestamp
      case symbol_kind::S_minKey: // minKey
      case symbol_kind::S_maxKey: // maxKey
      case symbol_kind::S_int: // int
      case symbol_kind::S_long: // long
      case symbol_kind::S_double: // double
      case symbol_kind::S_decimal: // decimal
      case symbol_kind::S_bool: // bool
      case symbol_kind::S_simpleValue: // simpleValue
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_nonArrayExpression: // nonArrayExpression
      case symbol_kind::S_nonArrayNonObjExpression: // nonArrayNonObjExpression
      case symbol_kind::S_nonArrayCompoundExpression: // nonArrayCompoundExpression
      case symbol_kind::S_aggregationOperator: // aggregationOperator
      case symbol_kind::S_aggregationOperatorWithoutSlice: // aggregationOperatorWithoutSlice
      case symbol_kind::S_exprFixedTwoArg: // exprFixedTwoArg
      case symbol_kind::S_exprFixedThreeArg: // exprFixedThreeArg
      case symbol_kind::S_slice: // slice
      case symbol_kind::S_expressionArray: // expressionArray
      case symbol_kind::S_expressionSingletonArray: // expressionSingletonArray
      case symbol_kind::S_singleArgExpression: // singleArgExpression
      case symbol_kind::S_expressionObject: // expressionObject
      case symbol_kind::S_expressionFields: // expressionFields
      case symbol_kind::S_maths: // maths
      case symbol_kind::S_meta: // meta
      case symbol_kind::S_trig: // trig
      case symbol_kind::S_add: // add
      case symbol_kind::S_atan2: // atan2
      case symbol_kind::S_abs: // abs
      case symbol_kind::S_ceil: // ceil
      case symbol_kind::S_divide: // divide
      case symbol_kind::S_exponent: // exponent
      case symbol_kind::S_floor: // floor
      case symbol_kind::S_ln: // ln
      case symbol_kind::S_log: // log
      case symbol_kind::S_logten: // logten
      case symbol_kind::S_mod: // mod
      case symbol_kind::S_multiply: // multiply
      case symbol_kind::S_cosineDistance: // cosineDistance
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_pow: // pow
      case symbol_kind::S_round: // round
      case symbol_kind::S_sqrt: // sqrt
      case symbol_kind::S_subtract: // subtract
      case symbol_kind::S_trunc: // trunc
      case symbol_kind::S_sin: // sin
      case symbol_kind::S_cos: // cos
      case symbol_kind::S_tan: // tan
      case symbol_kind::S_sinh: // sinh
      case symbol_kind::S_cosh: // cosh
      case symbol_kind::S_tanh: // tanh
      case symbol_kind::S_asin: // asin
      case symbol_kind::S_acos: // acos
      case symbol_kind::S_atan: // atan
      case symbol_kind::S_asinh: // asinh
      case symbol_kind::S_acosh: // acosh
      case symbol_kind::S_atanh: // atanh
      case symbol_kind::S_degreesToRadians: // degreesToRadians
      case symbol_kind::S_radiansToDegrees: // radiansToDegrees
      case symbol_kind::S_boolExprs: // boolExprs
      case symbol_kind::S_and: // and
      case symbol_kind::S_or: // or
      case symbol_kind::S_not: // not
      case symbol_kind::S_arrayExps: // arrayExps
      case symbol_kind::S_arrayElemAt: // arrayElemAt
      case symbol_kind::S_arrayToObject: // arrayToObject
      case symbol_kind::S_concatArrays: // concatArrays
      case symbol_kind::S_filter: // filter
      case symbol_kind::S_first: // first
      case symbol_kind::S_in: // in
      case symbol_kind::S_indexOfArray: // indexOfArray
      case symbol_kind::S_isArray: // isArray
      case symbol_kind::S_stringExps: // stringExps
      case symbol_kind::S_concat: // concat
      case symbol_kind::S_dateFromString: // dateFromString
      case symbol_kind::S_dateToString: // dateToString
      case symbol_kind::S_dateExps: // dateExps
      case symbol_kind::S_dateFromParts: // dateFromParts
      case symbol_kind::S_dateToParts: // dateToParts
      case symbol_kind::S_dayOfMonth: // dayOfMonth
      case symbol_kind::S_dayOfWeek: // dayOfWeek
      case symbol_kind::S_isoDayOfWeek: // isoDayOfWeek
      case symbol_kind::S_dayOfYear: // dayOfYear
      case symbol_kind::S_hour: // hour
      case symbol_kind::S_month: // month
      case symbol_kind::S_week: // week
      case symbol_kind::S_isoWeek: // isoWeek
      case symbol_kind::S_isoWeekYear: // isoWeekYear
      case symbol_kind::S_year: // year
      case symbol_kind::S_second: // second
      case symbol_kind::S_millisecond: // millisecond
      case symbol_kind::S_minute: // minute
      case symbol_kind::S_indexOfBytes: // indexOfBytes
      case symbol_kind::S_indexOfCP: // indexOfCP
      case symbol_kind::S_ltrim: // ltrim
      case symbol_kind::S_rtrim: // rtrim
      case symbol_kind::S_trim: // trim
      case symbol_kind::S_regexArgs: // regexArgs
      case symbol_kind::S_regexFind: // regexFind
      case symbol_kind::S_regexFindAll: // regexFindAll
      case symbol_kind::S_regexMatch: // regexMatch
      case symbol_kind::S_replaceOne: // replaceOne
      case symbol_kind::S_replaceAll: // replaceAll
      case symbol_kind::S_split: // split
      case symbol_kind::S_strLenBytes: // strLenBytes
      case symbol_kind::S_strLenCP: // strLenCP
      case symbol_kind::S_strcasecmp: // strcasecmp
      case symbol_kind::S_substr: // substr
      case symbol_kind::S_substrBytes: // substrBytes
      case symbol_kind::S_substrCP: // substrCP
      case symbol_kind::S_toLower: // toLower
      case symbol_kind::S_toUpper: // toUpper
      case symbol_kind::S_metaSortKeyword: // metaSortKeyword
      case symbol_kind::S_metaSort: // metaSort
      case symbol_kind::S_sortSpecs: // sortSpecs
      case symbol_kind::S_specList: // specList
      case symbol_kind::S_oneOrNegOne: // oneOrNegOne
      case symbol_kind::S_findProject: // findProject
      case symbol_kind::S_findProjectFields: // findProjectFields
      case symbol_kind::S_topLevelFindProjection: // topLevelFindProjection
      case symbol_kind::S_findProjection: // findProjection
      case symbol_kind::S_elemMatch: // elemMatch
      case symbol_kind::S_findProjectionSlice: // findProjectionSlice
      case symbol_kind::S_findProjectionObject: // findProjectionObject
      case symbol_kind::S_findProjectionObjectFields: // findProjectionObjectFields
      case symbol_kind::S_setExpression: // setExpression
      case symbol_kind::S_allElementsTrue: // allElementsTrue
      case symbol_kind::S_anyElementTrue: // anyElementTrue
      case symbol_kind::S_setDifference: // setDifference
      case symbol_kind::S_setEquals: // setEquals
      case symbol_kind::S_setIntersection: // setIntersection
      case symbol_kind::S_setIsSubset: // setIsSubset
      case symbol_kind::S_setUnion: // setUnion
      case symbol_kind::S_literalEscapes: // literalEscapes
      case symbol_kind::S_const: // const
      case symbol_kind::S_literal: // literal
      case symbol_kind::S_value: // value
      case symbol_kind::S_compoundValue: // compoundValue
      case symbol_kind::S_valueArray: // valueArray
      case symbol_kind::S_valueObject: // valueObject
      case symbol_kind::S_valueFields: // valueFields
      case symbol_kind::S_compExprs: // compExprs
      case symbol_kind::S_cmp: // cmp
      case symbol_kind::S_eq: // eq
      case symbol_kind::S_gt: // gt
      case symbol_kind::S_gte: // gte
      case symbol_kind::S_lt: // lt
      case symbol_kind::S_lte: // lte
      case symbol_kind::S_ne: // ne
      case symbol_kind::S_typeExpression: // typeExpression
      case symbol_kind::S_convert: // convert
      case symbol_kind::S_toBool: // toBool
      case symbol_kind::S_toDate: // toDate
      case symbol_kind::S_toDecimal: // toDecimal
      case symbol_kind::S_toDouble: // toDouble
      case symbol_kind::S_toInt: // toInt
      case symbol_kind::S_toLong: // toLong
      case symbol_kind::S_toObjectId: // toObjectId
      case symbol_kind::S_toString: // toString
      case symbol_kind::S_type: // type
        yylhs.value.emplace< CNode > ();
        break;

      case symbol_kind::S_aggregationProjectionFieldname: // aggregationProjectionFieldname
      case symbol_kind::S_projectionFieldname: // projectionFieldname
      case symbol_kind::S_logicalExprField: // logicalExprField
      case symbol_kind::S_predFieldname: // predFieldname
      case symbol_kind::S_invariableUserFieldname: // invariableUserFieldname
      case symbol_kind::S_stageAsUserFieldname: // stageAsUserFieldname
      case symbol_kind::S_argAsUserFieldname: // argAsUserFieldname
      case symbol_kind::S_argAsProjectionPath: // argAsProjectionPath
      case symbol_kind::S_aggExprAsUserFieldname: // aggExprAsUserFieldname
      case symbol_kind::S_expressionFieldname: // expressionFieldname
      case symbol_kind::S_idAsUserFieldname: // idAsUserFieldname
      case symbol_kind::S_elemMatchAsUserFieldname: // elemMatchAsUserFieldname
      case symbol_kind::S_idAsProjectionPath: // idAsProjectionPath
      case symbol_kind::S_sortFieldname: // sortFieldname
      case symbol_kind::S_valueFieldname: // valueFieldname
        yylhs.value.emplace< CNode::Fieldname > ();
        break;

      case symbol_kind::S_DATE_LITERAL: // "Date"
        yylhs.value.emplace< Date_t > ();
        break;

      case symbol_kind::S_DECIMAL_OTHER: // "arbitrary decimal"
        yylhs.value.emplace< Decimal128 > ();
        break;

      case symbol_kind::S_OBJECT_ID: // "ObjectID"
        yylhs.value.emplace< OID > ();
        break;

      case symbol_kind::S_TIMESTAMP: // "Timestamp"
        yylhs.value.emplace< Timestamp > ();
        break;

      case symbol_kind::S_MAX_KEY: // "maxKey"
        yylhs.value.emplace< UserMaxKey > ();
        break;

      case symbol_kind::S_MIN_KEY: // "minKey"
        yylhs.value.emplace< UserMinKey > ();
        break;

      case symbol_kind::S_JSNULL: // "null"
        yylhs.value.emplace< UserNull > ();
        break;

      case symbol_kind::S_UNDEFINED: // "undefined"
        yylhs.value.emplace< UserUndefined > ();
        break;

      case symbol_kind::S_DOUBLE_OTHER: // "arbitrary double"
        yylhs.value.emplace< double > ();
        break;

      case symbol_kind::S_INT_OTHER: // "arbitrary integer"
        yylhs.value.emplace< int > ();
        break;

      case symbol_kind::S_LONG_OTHER: // "arbitrary long"
        yylhs.value.emplace< long long > ();
        break;

      case symbol_kind::S_aggregationProjectField: // aggregationProjectField
      case symbol_kind::S_aggregationProjectionObjectField: // aggregationProjectionObjectField
      case symbol_kind::S_predicate: // predicate
      case symbol_kind::S_fieldPredicate: // fieldPredicate
      case symbol_kind::S_operatorExpression: // operatorExpression
      case symbol_kind::S_existsExpr: // existsExpr
      case symbol_kind::S_typeExpr: // typeExpr
      case symbol_kind::S_commentExpr: // commentExpr
      case symbol_kind::S_notExpr: // notExpr
      case symbol_kind::S_matchMod: // matchMod
      case symbol_kind::S_logicalExpr: // logicalExpr
      case symbol_kind::S_matchExpr: // matchExpr
      case symbol_kind::S_matchText: // matchText
      case symbol_kind::S_matchWhere: // matchWhere
      case symbol_kind::S_expressionField: // expressionField
      case symbol_kind::S_asArg: // asArg
      case symbol_kind::S_formatArg: // formatArg
      case symbol_kind::S_timezoneArg: // timezoneArg
      case symbol_kind::S_hourArg: // hourArg
      case symbol_kind::S_minuteArg: // minuteArg
      case symbol_kind::S_secondArg: // secondArg
      case symbol_kind::S_millisecondArg: // millisecondArg
      case symbol_kind::S_dayArg: // dayArg
      case symbol_kind::S_isoDayOfWeekArg: // isoDayOfWeekArg
      case symbol_kind::S_isoWeekArg: // isoWeekArg
      case symbol_kind::S_iso8601Arg: // iso8601Arg
      case symbol_kind::S_monthArg: // monthArg
      case symbol_kind::S_charsArg: // charsArg
      case symbol_kind::S_optionsArg: // optionsArg
      case symbol_kind::S_sortSpec: // sortSpec
      case symbol_kind::S_findProjectField: // findProjectField
      case symbol_kind::S_findProjectionObjectField: // findProjectionObjectField
      case symbol_kind::S_valueField: // valueField
      case symbol_kind::S_onErrorArg: // onErrorArg
      case symbol_kind::S_onNullArg: // onNullArg
        yylhs.value.emplace< std::pair<CNode::Fieldname, CNode> > ();
        break;

      case symbol_kind::S_FIELDNAME: // "fieldname"
      case symbol_kind::S_DOLLAR_PREF_FIELDNAME: // "$-prefixed fieldname"
      case symbol_kind::S_STRING: // "string"
      case symbol_kind::S_DOLLAR_STRING: // "$-prefixed string"
      case symbol_kind::S_DOLLAR_DOLLAR_STRING: // "$$-prefixed string"
      case symbol_kind::S_arg: // arg
        yylhs.value.emplace< std::string > ();
        break;

      case symbol_kind::S_typeValues: // typeValues
      case symbol_kind::S_expressions: // expressions
      case symbol_kind::S_exprZeroToTwo: // exprZeroToTwo
      case symbol_kind::S_values: // values
        yylhs.value.emplace< std::vector<CNode> > ();
        break;

      case symbol_kind::S_DOTTED_FIELDNAME: // "fieldname containing dotted path"
        yylhs.value.emplace< std::vector<std::string> > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 2: // start: START_PIPELINE pipeline
#line 420 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2308 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 423 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2316 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 426 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2324 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 429 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2332 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 436 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2340 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 442 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 2346 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 443 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2354 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 451 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2360 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2372 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2378 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2384 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 15: // stage: project
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2396 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2402 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2414 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 467 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2422 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 473 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 20: // num: int
#line 483 "/opt/dds/src/mongo/db/cst/grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2441 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 21: // num: long
#line 483 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 22: // num: double
#line 483 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2453 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 483 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2459 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 487 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 492 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2475 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 497 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2483 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 503 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        auto&& fields = YY_MOVE (yystack_[1].value.as < CNode > ());
        if (auto status = c_node_validation::validateNoConflictingPathsInProjectFields(fields);
            !status.isOK())
            error(yystack_[3].location, status.reason());
        if (auto inclusion = c_node_validation::validateProjectionAsInclusionOrExclusion(fields);
            inclusion.isOK())
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{inclusion.getValue() ==
                                                       c_node_validation::IsInclusion::yes ?
                                                       KeyFieldname::projectInclusion :
                                                       KeyFieldname::projectExclusion,
                                                       std::move(fields)}}};
        else
            // Pass the location of the $project token to the error reporting function.
            error(yystack_[3].location, inclusion.getStatus().reason());
    }
#line 2504 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 522 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2512 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 525 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2521 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 532 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2529 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 535 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2537 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 541 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        auto projection = YY_MOVE (yystack_[0].value.as < CNode > ());
        yylhs.value.as < CNode > () = stdx::holds_alternative<CNode::ObjectChildren>(projection.payload) &&
            stdx::holds_alternative<FieldnamePath>(projection.objectChildren()[0].first) ?
            c_node_disambiguation::disambiguateCompoundProjection(std::move(projection)) :
            std::move(projection);
        if (stdx::holds_alternative<CompoundInconsistentKey>(yylhs.value.as < CNode > ().payload))
            // TODO SERVER-50498: error() instead of uasserting
            uasserted(ErrorCodes::FailedToParse, "object project field cannot contain both "
                                                 "inclusion and exclusion indicators");
    }
#line 2553 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 555 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2559 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 556 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 557 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 561 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2577 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 562 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 563 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2589 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 564 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2595 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 565 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2601 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 566 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2607 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 567 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2613 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 568 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 569 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2625 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 570 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 571 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2637 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 572 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2645 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 575 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2653 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 578 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2661 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 581 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 584 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 587 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2685 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 593 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2701 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 596 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2709 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 599 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2717 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 602 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2725 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 605 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2733 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 608 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 611 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2749 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 614 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2757 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 617 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2765 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 620 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2773 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 623 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2781 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2787 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2793 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2799 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2805 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 634 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 643 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        auto components = makeVector<std::string>(YY_MOVE (yystack_[0].value.as < std::string > ()));
        if (auto positional =
            c_node_validation::validateProjectionPathAsNormalOrPositional(components);
            positional.isOK()) {
            yylhs.value.as < CNode::Fieldname > () = c_node_disambiguation::disambiguateProjectionPathType(std::move(components),
                                                                       positional.getValue());
        } else {
            error(yystack_[0].location, positional.getStatus().reason());
        }
    }
#line 2831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 654 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2837 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto positional =
            c_node_validation::validateProjectionPathAsNormalOrPositional(components);
            positional.isOK()) {
            yylhs.value.as < CNode::Fieldname > () = c_node_disambiguation::disambiguateProjectionPathType(std::move(components),
                                                                       positional.getValue());
        } else {
            error(yystack_[0].location, positional.getStatus().reason());
        }
    }
#line 2853 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 670 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2861 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 677 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 681 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 689 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 692 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 698 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 704 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2920 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 714 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 715 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2932 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 718 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2938 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 719 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2944 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 720 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2950 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 721 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2956 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 724 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2964 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 733 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2970 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 734 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2978 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 740 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2986 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 743 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2995 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 751 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3001 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 751 "/opt/dds/src/mongo/db/cst/grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3007 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 751 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3013 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 751 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 755 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3027 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3035 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 767 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 3041 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 768 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3050 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 775 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3056 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 775 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3062 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 779 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3076 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 788 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3088 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 798 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3096 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 804 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3104 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3115 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 818 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 828 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3136 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 836 "/opt/dds/src/mongo/db/cst/grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3142 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 837 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3148 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 838 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3154 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 841 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3162 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 844 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3171 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 851 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3177 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 851 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3183 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 851 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 854 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 860 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3205 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 872 "/opt/dds/src/mongo/db/cst/grammar.yy"
    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {
            KeyFieldname::text,
            CNode{CNode::ObjectChildren{
                {KeyFieldname::caseSensitive, YY_MOVE (yystack_[4].value.as < CNode > ())},
                {KeyFieldname::diacriticSensitive, YY_MOVE (yystack_[3].value.as < CNode > ())},
                {KeyFieldname::language, YY_MOVE (yystack_[2].value.as < CNode > ())},
                {KeyFieldname::search, YY_MOVE (yystack_[1].value.as < CNode > ())},
            }
        }};
    }
#line 3221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 885 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3229 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 888 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3237 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 893 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 896 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3253 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 901 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3261 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 904 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3269 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 909 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3283 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 916 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3289 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 922 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3297 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3305 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 928 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3313 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 931 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3321 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 934 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3329 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 937 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3337 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 940 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3345 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 946 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3353 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 952 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        auto components = makeVector<std::string>(YY_MOVE (yystack_[0].value.as < std::string > ()));
        if (auto positional =
            c_node_validation::validateProjectionPathAsNormalOrPositional(components);
            positional.isOK())
            yylhs.value.as < CNode::Fieldname > () = c_node_disambiguation::disambiguateProjectionPathType(std::move(components),
                                                                       positional.getValue());
        else
            error(yystack_[0].location, positional.getStatus().reason());
    }
#line 3368 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 968 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3376 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 971 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3384 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 974 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3392 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 977 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3400 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 980 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3408 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 983 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3416 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 986 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3424 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 989 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3432 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 992 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3440 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 995 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3448 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 998 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3456 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 1001 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3464 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1004 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3480 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1010 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3488 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1013 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3496 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1016 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3504 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1019 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3512 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1022 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3520 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1025 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3528 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1028 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3536 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1031 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1034 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1037 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3560 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1040 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3568 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1043 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3576 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3584 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1049 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1052 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3600 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1055 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3608 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1058 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3616 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1061 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3624 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1064 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3632 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1072 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1075 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1078 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3656 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1081 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3664 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1084 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3672 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1087 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3680 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1090 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3688 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1093 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1096 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3704 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1099 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1102 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3720 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1105 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1108 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1111 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3744 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1114 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1117 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1120 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1126 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3784 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1129 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3792 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1132 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1135 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1138 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1141 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3824 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1144 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3832 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1147 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3840 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1150 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3848 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1153 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3856 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1156 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3864 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1159 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3872 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1162 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3880 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1165 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3888 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1168 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3896 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1171 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3904 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1174 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3912 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1177 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3920 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1180 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3928 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1183 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3936 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1186 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3944 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1189 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3952 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1192 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3960 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1195 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3968 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1198 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 3976 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1201 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 3984 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1204 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 3992 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1207 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 4000 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1210 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 4008 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1213 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4016 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1216 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4024 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1219 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4032 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1222 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1225 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4048 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1228 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4056 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1231 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4064 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1234 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4072 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1237 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4080 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1240 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4088 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1243 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4096 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1246 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4104 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1249 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4112 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1252 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4120 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1255 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4128 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1258 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4136 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1261 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4144 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1264 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4152 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1267 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4160 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1270 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4168 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1273 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4176 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1276 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4184 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1279 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4192 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1282 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4200 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1285 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4208 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1288 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4216 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1291 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4224 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1294 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4232 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1297 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4240 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1300 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4248 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1303 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4256 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1306 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4264 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1309 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4272 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1312 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1315 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4288 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1318 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4296 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1321 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1324 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4312 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1327 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4320 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1330 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4328 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1333 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4336 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1336 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4344 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1339 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4352 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1342 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4360 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1345 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4368 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1348 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4376 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1351 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4384 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1354 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4392 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1357 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4400 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1360 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4408 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1363 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4416 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1366 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4424 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1369 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4432 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1372 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4440 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1375 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4448 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1378 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4456 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1381 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4464 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1384 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1387 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4480 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1390 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4488 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1393 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4496 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 279: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE
#line 1396 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistance"};
    }
#line 4504 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 280: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE
#line 1399 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistance"};
    }
#line 4512 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 281: // string: "string"
#line 1406 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4520 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 282: // string: "geoNearDistance"
#line 1411 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4528 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 283: // string: "geoNearPoint"
#line 1414 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4536 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 284: // string: "indexKey"
#line 1417 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 285: // string: "randVal"
#line 1420 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 286: // string: "recordId"
#line 1423 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4560 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 287: // string: "searchHighlights"
#line 1426 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4568 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 288: // string: "searchScore"
#line 1429 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4576 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 289: // string: "sortKey"
#line 1432 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4584 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 290: // string: "textScore"
#line 1435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 291: // aggregationFieldPath: "$-prefixed string"
#line 1441 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        auto str = YY_MOVE (yystack_[0].value.as < std::string > ());
        auto components = std::vector<std::string>{};
        auto withoutDollar = std::pair{std::next(str.begin()), str.end()};
        boost::split(components,
                     withoutDollar,
                     [](auto&& c) { return c == '.'; });
        if (auto status = c_node_validation::validateAggregationPath(components); !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode > () = CNode{AggregationPath{std::move(components)}};
    }
#line 4608 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 292: // variable: "$$-prefixed string"
#line 1455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto str = YY_MOVE (yystack_[0].value.as < std::string > ());
        auto components = std::vector<std::string>{};
        auto withoutDollars = std::pair{std::next(std::next(str.begin())), str.end()};
        boost::split(components,
                     withoutDollars,
                     [](auto&& c) { return c == '.'; });
        if (auto status = c_node_validation::validateVariableNameAndPathSuffix(components); !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode > () = CNode{AggregationVariablePath{std::move(components)}};
    }
#line 4624 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 293: // binary: "BinData"
#line 1469 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4632 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 294: // undefined: "undefined"
#line 1475 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 295: // objectId: "ObjectID"
#line 1481 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 296: // date: "Date"
#line 1487 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4656 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 297: // null: "null"
#line 1493 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4664 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 298: // regex: "regex"
#line 1499 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4672 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 299: // dbPointer: "dbPointer"
#line 1505 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4680 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 300: // javascript: "Code"
#line 1511 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4688 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 301: // symbol: "Symbol"
#line 1517 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 302: // javascriptWScope: "CodeWScope"
#line 1523 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4704 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 303: // timestamp: "Timestamp"
#line 1529 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 304: // minKey: "minKey"
#line 1535 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4720 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 305: // maxKey: "maxKey"
#line 1541 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 306: // int: "arbitrary integer"
#line 1547 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 307: // int: "zero (int)"
#line 1550 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4744 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 308: // int: "1 (int)"
#line 1553 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 309: // int: "-1 (int)"
#line 1556 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 310: // long: "arbitrary long"
#line 1562 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 311: // long: "zero (long)"
#line 1565 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 312: // long: "1 (long)"
#line 1568 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4784 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 313: // long: "-1 (long)"
#line 1571 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4792 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 314: // double: "arbitrary double"
#line 1577 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 315: // double: "zero (double)"
#line 1580 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 316: // double: "1 (double)"
#line 1583 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 317: // double: "-1 (double)"
#line 1586 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4824 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 318: // decimal: "arbitrary decimal"
#line 1592 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4832 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 319: // decimal: "zero (decimal)"
#line 1595 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4840 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 320: // decimal: "1 (decimal)"
#line 1598 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4848 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 321: // decimal: "-1 (decimal)"
#line 1601 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4856 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 322: // bool: "true"
#line 1607 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4864 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 323: // bool: "false"
#line 1610 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4872 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 324: // simpleValue: string
#line 1616 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4878 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 325: // simpleValue: aggregationFieldPath
#line 1617 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4884 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 326: // simpleValue: variable
#line 1618 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4890 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 327: // simpleValue: binary
#line 1619 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4896 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 328: // simpleValue: undefined
#line 1620 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4902 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 329: // simpleValue: objectId
#line 1621 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4908 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 330: // simpleValue: date
#line 1622 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4914 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 331: // simpleValue: null
#line 1623 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4920 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 332: // simpleValue: regex
#line 1624 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 333: // simpleValue: dbPointer
#line 1625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4932 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 334: // simpleValue: javascript
#line 1626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4938 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 335: // simpleValue: symbol
#line 1627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4944 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 336: // simpleValue: javascriptWScope
#line 1628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4950 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 337: // simpleValue: int
#line 1629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4956 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 338: // simpleValue: long
#line 1630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4962 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 339: // simpleValue: double
#line 1631 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4968 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 340: // simpleValue: decimal
#line 1632 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4974 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 341: // simpleValue: bool
#line 1633 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4980 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 342: // simpleValue: timestamp
#line 1634 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4986 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 343: // simpleValue: minKey
#line 1635 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4992 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 344: // simpleValue: maxKey
#line 1636 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4998 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 345: // expressions: %empty
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 5004 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 346: // expressions: expressions expression
#line 1644 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 5013 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 347: // expression: simpleValue
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 348: // expression: expressionObject
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5025 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 349: // expression: expressionArray
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 350: // expression: aggregationOperator
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 351: // nonArrayExpression: simpleValue
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5043 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 352: // nonArrayExpression: nonArrayCompoundExpression
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5049 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 353: // nonArrayNonObjExpression: simpleValue
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 354: // nonArrayNonObjExpression: aggregationOperator
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5061 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 355: // nonArrayCompoundExpression: expressionObject
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5067 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 356: // nonArrayCompoundExpression: aggregationOperator
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5073 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 357: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5079 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 358: // aggregationOperator: slice
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5085 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 359: // aggregationOperatorWithoutSlice: maths
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5091 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 360: // aggregationOperatorWithoutSlice: boolExprs
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5097 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 361: // aggregationOperatorWithoutSlice: literalEscapes
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5103 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 362: // aggregationOperatorWithoutSlice: compExprs
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5109 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 363: // aggregationOperatorWithoutSlice: typeExpression
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5115 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: stringExps
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5121 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: setExpression
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5127 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: trig
#line 1672 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5133 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: meta
#line 1672 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5139 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 368: // aggregationOperatorWithoutSlice: dateExps
#line 1672 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5145 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 369: // aggregationOperatorWithoutSlice: arrayExps
#line 1672 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5151 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 370: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1677 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5159 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 371: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1684 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 372: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1690 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5176 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 373: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1694 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5185 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 374: // expressionArray: "array" expressions "end of array"
#line 1703 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5193 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 375: // expressionSingletonArray: "array" expression "end of array"
#line 1710 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5201 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 376: // singleArgExpression: nonArrayExpression
#line 1715 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5207 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 377: // singleArgExpression: expressionSingletonArray
#line 1715 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5213 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 378: // expressionObject: "object" expressionFields "end of object"
#line 1720 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 379: // expressionFields: %empty
#line 1726 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5229 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 380: // expressionFields: expressionFields expressionField
#line 1729 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5238 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 381: // expressionField: expressionFieldname expression
#line 1736 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5246 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 382: // expressionFieldname: invariableUserFieldname
#line 1743 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5252 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 383: // expressionFieldname: argAsUserFieldname
#line 1743 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5258 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 384: // expressionFieldname: idAsUserFieldname
#line 1743 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5264 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 385: // idAsUserFieldname: ID
#line 1747 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5272 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 386: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1753 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 387: // idAsProjectionPath: ID
#line 1759 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5288 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 388: // maths: add
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5294 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 389: // maths: abs
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5300 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 390: // maths: ceil
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5306 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 391: // maths: divide
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5312 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 392: // maths: exponent
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5318 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 393: // maths: floor
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5324 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 394: // maths: ln
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5330 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 395: // maths: log
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5336 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 396: // maths: logten
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 397: // maths: mod
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5348 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 398: // maths: multiply
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5354 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 399: // maths: pow
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5360 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 400: // maths: round
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 401: // maths: sqrt
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5372 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 402: // maths: subtract
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5378 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 403: // maths: trunc
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5384 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 404: // maths: cosineDistance
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 405: // maths: innerProductDistance
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5396 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 406: // maths: euclideanDistance
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5402 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 407: // meta: "object" META "geoNearDistance" "end of object"
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5410 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 408: // meta: "object" META "geoNearPoint" "end of object"
#line 1773 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5418 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 409: // meta: "object" META "indexKey" "end of object"
#line 1776 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5426 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 410: // meta: "object" META "randVal" "end of object"
#line 1779 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5434 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 411: // meta: "object" META "recordId" "end of object"
#line 1782 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5442 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 412: // meta: "object" META "searchHighlights" "end of object"
#line 1785 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5450 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 413: // meta: "object" META "searchScore" "end of object"
#line 1788 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5458 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 414: // meta: "object" META "sortKey" "end of object"
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5466 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 415: // meta: "object" META "textScore" "end of object"
#line 1794 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5474 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 416: // trig: sin
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5480 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 417: // trig: cos
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5486 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 418: // trig: tan
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5492 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 419: // trig: sinh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5498 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 420: // trig: cosh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5504 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 421: // trig: tanh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5510 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 422: // trig: asin
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5516 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 423: // trig: acos
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5522 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 424: // trig: atan
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5528 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 425: // trig: atan2
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5534 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 426: // trig: asinh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5540 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 427: // trig: acosh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5546 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 428: // trig: atanh
#line 1799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 429: // trig: degreesToRadians
#line 1800 "/opt/dds/src/mongo/db/cst/grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5558 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 430: // trig: radiansToDegrees
#line 1800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5564 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 431: // add: "object" ADD expressionArray "end of object"
#line 1804 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5573 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 432: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 433: // abs: "object" ABS singleArgExpression "end of object"
#line 1817 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5590 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 434: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1822 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 435: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1827 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5607 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 436: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1833 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 437: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1838 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5623 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 438: // ln: "object" LN singleArgExpression "end of object"
#line 1843 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 439: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1848 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 440: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1854 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 441: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1859 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5657 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 442: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1865 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 443: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1874 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5678 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 444: // innerProductDistance: "object" INNERPRODUCT_DISTANCE "array" expression expression "end of array" "end of object"
#line 1880 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5687 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 445: // euclideanDistance: "object" EUCLIDEAN_DISTANCE "array" expression expression "end of array" "end of object"
#line 1886 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 446: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1892 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5705 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 447: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1898 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5714 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 448: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1904 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5722 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 449: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1909 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 450: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5740 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 451: // sin: "object" SIN singleArgExpression "end of object"
#line 1921 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5748 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 452: // cos: "object" COS singleArgExpression "end of object"
#line 1926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5756 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 453: // tan: "object" TAN singleArgExpression "end of object"
#line 1931 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 454: // sinh: "object" SINH singleArgExpression "end of object"
#line 1936 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5772 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 455: // cosh: "object" COSH singleArgExpression "end of object"
#line 1941 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 456: // tanh: "object" TANH singleArgExpression "end of object"
#line 1946 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 457: // asin: "object" ASIN singleArgExpression "end of object"
#line 1951 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5796 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 458: // acos: "object" ACOS singleArgExpression "end of object"
#line 1956 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5804 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 459: // atan: "object" ATAN singleArgExpression "end of object"
#line 1961 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5812 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 460: // asinh: "object" ASINH singleArgExpression "end of object"
#line 1966 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5820 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 461: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 1971 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5828 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 462: // atanh: "object" ATANH singleArgExpression "end of object"
#line 1976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5836 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 463: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 1981 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5844 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 464: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 1986 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5852 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 465: // boolExprs: and
#line 1992 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5858 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 466: // boolExprs: or
#line 1992 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5864 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 467: // boolExprs: not
#line 1992 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 468: // and: "object" AND expressionArray "end of object"
#line 1996 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 469: // or: "object" OR expressionArray "end of object"
#line 2003 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5888 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 470: // not: "object" NOT "array" expression "end of array" "end of object"
#line 2010 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5897 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 471: // arrayExps: arrayElemAt
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 472: // arrayExps: arrayToObject
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5909 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 473: // arrayExps: concatArrays
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 474: // arrayExps: filter
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5921 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 475: // arrayExps: first
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 476: // arrayExps: in
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 477: // arrayExps: indexOfArray
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5939 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 478: // arrayExps: isArray
#line 2017 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5945 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 479: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2021 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 480: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2028 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5962 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 481: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2034 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 5971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 482: // asArg: %empty
#line 2041 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 5979 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 483: // asArg: "as argument" string
#line 2044 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5987 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 484: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 5996 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 485: // first: "object" FIRST expression "end of object"
#line 2057 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 6004 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 486: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2063 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6013 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 487: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2071 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 488: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2075 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 489: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2079 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 490: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2086 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6048 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 491: // stringExps: concat
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6054 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 492: // stringExps: dateFromString
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6060 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 493: // stringExps: dateToString
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6066 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 494: // stringExps: indexOfBytes
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6072 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 495: // stringExps: indexOfCP
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6078 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 496: // stringExps: ltrim
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6084 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 497: // stringExps: regexFind
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6090 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 498: // stringExps: regexFindAll
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6096 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 499: // stringExps: regexMatch
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6102 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 500: // stringExps: replaceOne
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6108 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 501: // stringExps: replaceAll
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6114 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 502: // stringExps: rtrim
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6120 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 503: // stringExps: split
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 504: // stringExps: strLenBytes
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6132 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 505: // stringExps: strLenCP
#line 2093 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 506: // stringExps: strcasecmp
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6144 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 507: // stringExps: substr
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6150 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 508: // stringExps: substrBytes
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6156 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 509: // stringExps: substrCP
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6162 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 510: // stringExps: toLower
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6168 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 511: // stringExps: trim
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6174 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 512: // stringExps: toUpper
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6180 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 513: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2098 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 514: // formatArg: %empty
#line 2105 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 515: // formatArg: "format argument" expression
#line 2108 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6205 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 516: // timezoneArg: %empty
#line 2114 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6213 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 517: // timezoneArg: "timezone argument" expression
#line 2117 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 518: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2125 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6231 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 519: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2134 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6241 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 520: // dateExps: dateFromParts
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6247 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 521: // dateExps: dateToParts
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6253 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 522: // dateExps: dayOfMonth
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 523: // dateExps: dayOfWeek
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6265 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 524: // dateExps: dayOfYear
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6271 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 525: // dateExps: hour
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 526: // dateExps: isoDayOfWeek
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6283 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 527: // dateExps: isoWeek
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6289 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 528: // dateExps: isoWeekYear
#line 2142 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6295 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 529: // dateExps: millisecond
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6301 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 530: // dateExps: minute
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6307 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 531: // dateExps: month
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6313 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 532: // dateExps: second
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 533: // dateExps: week
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6325 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 534: // dateExps: year
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6331 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 535: // hourArg: %empty
#line 2147 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6339 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 536: // hourArg: "hour argument" expression
#line 2150 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 537: // minuteArg: %empty
#line 2156 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 538: // minuteArg: "minute argument" expression
#line 2159 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 539: // secondArg: %empty
#line 2165 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 540: // secondArg: "second argument" expression
#line 2168 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 541: // millisecondArg: %empty
#line 2174 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 542: // millisecondArg: "millisecond argument" expression
#line 2177 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 543: // dayArg: %empty
#line 2183 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 544: // dayArg: "day argument" expression
#line 2186 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 545: // isoDayOfWeekArg: %empty
#line 2192 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 546: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2195 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6427 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 547: // isoWeekArg: %empty
#line 2201 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 548: // isoWeekArg: "ISO week argument" expression
#line 2204 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6443 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 549: // iso8601Arg: %empty
#line 2210 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6451 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 550: // iso8601Arg: "ISO 8601 argument" bool
#line 2213 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6459 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 551: // monthArg: %empty
#line 2219 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 552: // monthArg: "month argument" expression
#line 2222 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6475 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 553: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2229 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 554: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2235 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6495 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 555: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2243 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6505 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 556: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2251 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6513 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 557: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2254 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6522 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 558: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2258 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6530 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 559: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2264 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6539 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 560: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2268 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6548 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 561: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2272 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6556 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 562: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2278 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 563: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2282 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6574 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 564: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2286 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 565: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2292 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 566: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2296 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6600 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 567: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2300 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6608 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 568: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2306 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6617 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 569: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2310 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6626 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 570: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2314 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6634 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 571: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2320 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6643 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 572: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2324 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6652 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 573: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2328 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6660 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 574: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2334 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 575: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2338 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6678 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 576: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2342 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6686 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 577: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2348 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6695 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 578: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2352 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6704 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 579: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2356 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 580: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2362 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6721 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 581: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2366 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6730 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 582: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2370 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6738 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 583: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2376 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6747 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 584: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2380 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6756 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 585: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2384 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 586: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2390 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6773 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 587: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2394 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 588: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2398 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6790 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 589: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2404 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6799 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 590: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2408 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 591: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2412 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 592: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2418 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6825 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 593: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2422 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6834 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 594: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2426 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6842 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 595: // exprZeroToTwo: %empty
#line 2432 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6850 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 596: // exprZeroToTwo: expression
#line 2435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6858 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 597: // exprZeroToTwo: expression expression
#line 2438 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6866 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 598: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2445 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6878 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 599: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2456 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6890 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 600: // charsArg: %empty
#line 2466 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 6898 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 601: // charsArg: "chars argument" expression
#line 2469 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 602: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2475 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6916 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 603: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2483 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 604: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2491 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6936 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 605: // optionsArg: %empty
#line 2499 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 6944 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 606: // optionsArg: "options argument" expression
#line 2502 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6952 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 607: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2507 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 6964 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 608: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2516 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6972 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 609: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2522 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6980 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 610: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2528 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6988 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 611: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2535 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 6999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 612: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2545 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7010 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 613: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2554 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 614: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2561 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7028 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 615: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2568 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 616: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2576 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 617: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2584 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 618: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2592 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7064 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 619: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2600 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7073 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 620: // toLower: "object" TO_LOWER expression "end of object"
#line 2607 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7081 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 621: // toUpper: "object" TO_UPPER expression "end of object"
#line 2613 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7089 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 622: // metaSortKeyword: "randVal"
#line 2619 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7097 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 623: // metaSortKeyword: "textScore"
#line 2622 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7105 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 624: // metaSort: "object" META metaSortKeyword "end of object"
#line 2628 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7113 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 625: // sortSpecs: "object" specList "end of object"
#line 2634 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7121 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 626: // specList: %empty
#line 2639 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7129 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 627: // specList: specList sortSpec
#line 2642 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 628: // oneOrNegOne: "1 (int)"
#line 2649 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7146 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 629: // oneOrNegOne: "-1 (int)"
#line 2652 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7154 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 630: // oneOrNegOne: "1 (long)"
#line 2655 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7162 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 631: // oneOrNegOne: "-1 (long)"
#line 2658 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7170 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 632: // oneOrNegOne: "1 (double)"
#line 2661 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7178 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 633: // oneOrNegOne: "-1 (double)"
#line 2664 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7186 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 634: // oneOrNegOne: "1 (decimal)"
#line 2667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7194 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 635: // oneOrNegOne: "-1 (decimal)"
#line 2670 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7202 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 636: // sortFieldname: valueFieldname
#line 2675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7210 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 637: // sortFieldname: "fieldname containing dotted path"
#line 2677 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7222 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 638: // sortSpec: sortFieldname metaSort
#line 2687 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7230 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 639: // sortSpec: sortFieldname oneOrNegOne
#line 2689 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7238 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 640: // findProject: "object" findProjectFields "end of object"
#line 2695 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        auto&& fields = YY_MOVE (yystack_[1].value.as < CNode > ());
        if (auto status = c_node_validation::validateNoConflictingPathsInProjectFields(fields);
            !status.isOK())
            error(yystack_[2].location, status.reason());
        if (auto inclusion = c_node_validation::validateProjectionAsInclusionOrExclusion(fields);
            inclusion.isOK())
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{inclusion.getValue() ==
                                                       c_node_validation::IsInclusion::yes ?
                                                       KeyFieldname::projectInclusion :
                                                       KeyFieldname::projectExclusion,
                                                       std::move(fields)}}};
        else
            // Pass the location of the project token to the error reporting function.
            error(yystack_[2].location, inclusion.getStatus().reason());
    }
#line 7259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 641: // findProjectFields: %empty
#line 2714 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7267 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 642: // findProjectFields: findProjectFields findProjectField
#line 2717 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7276 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 643: // findProjectField: ID topLevelFindProjection
#line 2724 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7284 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 644: // findProjectField: projectionFieldname topLevelFindProjection
#line 2727 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 645: // topLevelFindProjection: findProjection
#line 2733 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto projection = YY_MOVE (yystack_[0].value.as < CNode > ());
        yylhs.value.as < CNode > () = stdx::holds_alternative<CNode::ObjectChildren>(projection.payload) &&
            stdx::holds_alternative<FieldnamePath>(projection.objectChildren()[0].first) ?
            c_node_disambiguation::disambiguateCompoundProjection(std::move(projection)) :
            std::move(projection);
        if (stdx::holds_alternative<CompoundInconsistentKey>(yylhs.value.as < CNode > ().payload))
            // TODO SERVER-50498: error() instead of uasserting
            uasserted(ErrorCodes::FailedToParse, "object project field cannot contain both "
                                                 "inclusion and exclusion indicators");
    }
#line 7308 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 646: // findProjection: projectionCommon
#line 2747 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7314 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 647: // findProjection: findProjectionObject
#line 2748 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7320 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 648: // findProjection: aggregationOperatorWithoutSlice
#line 2749 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7326 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 649: // findProjection: findProjectionSlice
#line 2750 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7332 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 650: // findProjection: elemMatch
#line 2751 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7338 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 651: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2755 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7346 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 652: // findProjectionSlice: "object" "slice" num "end of object"
#line 2761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7354 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 653: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2764 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 654: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2772 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 655: // findProjectionObjectFields: findProjectionObjectField
#line 2779 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7380 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 656: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2783 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7389 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 657: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 658: // findProjectionObjectField: projectionFieldname findProjection
#line 2794 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7405 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 659: // setExpression: allElementsTrue
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 660: // setExpression: anyElementTrue
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7417 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 661: // setExpression: setDifference
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 662: // setExpression: setEquals
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 663: // setExpression: setIntersection
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 664: // setExpression: setIsSubset
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7441 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 665: // setExpression: setUnion
#line 2801 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 666: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2805 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7455 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 667: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7463 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 668: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2817 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 669: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2825 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7484 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 670: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2836 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7496 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 671: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2846 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7505 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 672: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2854 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7517 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 673: // literalEscapes: const
#line 2864 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 674: // literalEscapes: literal
#line 2864 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7529 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 675: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2868 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7538 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 676: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2875 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7547 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 677: // value: simpleValue
#line 2882 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7553 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 678: // value: compoundValue
#line 2882 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7559 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 679: // compoundValue: valueArray
#line 2886 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 680: // compoundValue: valueObject
#line 2886 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 681: // valueArray: "array" values "end of array"
#line 2890 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 682: // values: %empty
#line 2896 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 7585 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 683: // values: values value
#line 2897 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7594 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 684: // valueObject: "object" valueFields "end of object"
#line 2904 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7602 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 685: // valueFields: %empty
#line 2910 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7610 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 686: // valueFields: valueFields valueField
#line 2913 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 687: // valueField: valueFieldname value
#line 2920 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7627 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 688: // valueFieldname: invariableUserFieldname
#line 2927 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7633 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 689: // valueFieldname: stageAsUserFieldname
#line 2928 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7639 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 690: // valueFieldname: argAsUserFieldname
#line 2929 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7645 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 691: // valueFieldname: aggExprAsUserFieldname
#line 2930 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7651 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 692: // valueFieldname: idAsUserFieldname
#line 2931 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7657 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 693: // valueFieldname: elemMatchAsUserFieldname
#line 2932 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7663 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 694: // compExprs: cmp
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 695: // compExprs: eq
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7675 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 696: // compExprs: gt
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7681 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 697: // compExprs: gte
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7687 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 698: // compExprs: lt
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 699: // compExprs: lte
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7699 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 700: // compExprs: ne
#line 2935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7705 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 701: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2937 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7714 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 702: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2942 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7723 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 703: // gt: "object" GT exprFixedTwoArg "end of object"
#line 2947 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7732 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 704: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 2952 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 705: // lt: "object" LT exprFixedTwoArg "end of object"
#line 2957 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7750 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 706: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 2962 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7759 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 707: // ne: "object" NE exprFixedTwoArg "end of object"
#line 2967 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 708: // typeExpression: convert
#line 2973 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7774 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 709: // typeExpression: toBool
#line 2974 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 710: // typeExpression: toDate
#line 2975 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7786 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 711: // typeExpression: toDecimal
#line 2976 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7792 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 712: // typeExpression: toDouble
#line 2977 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7798 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 713: // typeExpression: toInt
#line 2978 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7804 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 714: // typeExpression: toLong
#line 2979 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7810 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 715: // typeExpression: toObjectId
#line 2980 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 716: // typeExpression: toString
#line 2981 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7822 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 717: // typeExpression: type
#line 2982 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7828 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 718: // onErrorArg: %empty
#line 2987 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7836 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 719: // onErrorArg: "onError argument" expression
#line 2990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7844 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 720: // onNullArg: %empty
#line 2997 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7852 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 721: // onNullArg: "onNull argument" expression
#line 3000 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7860 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 722: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 3007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 723: // toBool: "object" TO_BOOL expression "end of object"
#line 3016 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 724: // toDate: "object" TO_DATE expression "end of object"
#line 3021 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 725: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 726: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3031 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 727: // toInt: "object" TO_INT expression "end of object"
#line 3036 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 728: // toLong: "object" TO_LONG expression "end of object"
#line 3041 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 729: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 730: // toString: "object" TO_STRING expression "end of object"
#line 3051 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 731: // type: "object" TYPE expression "end of object"
#line 3056 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;


#line 7947 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        std::string msg = yysyntax_error_ (yyctx);
        error (yyla.location, YY_MOVE (msg));
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  ParserGen::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  /* Return YYSTR after stripping away unnecessary quotes and
     backslashes, so that it's suitable for yyerror.  The heuristic is
     that double-quoting is unnecessary unless the string contains an
     apostrophe, a comma, or backslash (other than backslash-backslash).
     YYSTR is taken from yytname.  */
  std::string
  ParserGen::yytnamerr_ (const char *yystr)
  {
    if (*yystr == '"')
      {
        std::string yyr;
        char const *yyp = yystr;

        for (;;)
          switch (*++yyp)
            {
            case '\'':
            case ',':
              goto do_not_strip_quotes;

            case '\\':
              if (*++yyp != '\\')
                goto do_not_strip_quotes;
              else
                goto append;

            append:
            default:
              yyr += *yyp;
              break;

            case '"':
              return yyr;
            }
      do_not_strip_quotes: ;
      }

    return yystr;
  }

  std::string
  ParserGen::symbol_name (symbol_kind_type yysymbol)
  {
    return yytnamerr_ (yytname_[yysymbol]);
  }



  // ParserGen::context.
  ParserGen::context::context (const ParserGen& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  ParserGen::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

    const int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        const int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        const int yychecklim = yylast_ - yyn + 1;
        const int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
        for (int yyx = yyxbegin; yyx < yyxend; ++yyx)
          if (yycheck_[yyx + yyn] == yyx && yyx != symbol_kind::S_YYerror
              && !yy_table_value_is_error_ (yytable_[yyx + yyn]))
            {
              if (!yyarg)
                ++yycount;
              else if (yycount == yyargn)
                return 0;
              else
                yyarg[yycount++] = YY_CAST (symbol_kind_type, yyx);
            }
      }

    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }






  int
  ParserGen::yy_syntax_error_arguments_ (const context& yyctx,
                                                 symbol_kind_type yyarg[], int yyargn) const
  {
    /* There are many possibilities here to consider:
       - If this state is a consistent state with a default action, then
         the only way this function was invoked is if the default action
         is an error action.  In that case, don't check for expected
         tokens because there are none.
       - The only way there can be no lookahead present (in yyla) is
         if this state is a consistent state with a default action.
         Thus, detecting the absence of a lookahead is sufficient to
         determine that there is no unexpected or expected token to
         report.  In that case, just report a simple "syntax error".
       - Don't assume there isn't a lookahead just because this state is
         a consistent state with a default action.  There might have
         been a previous inconsistent state, consistent state with a
         non-default action, or user semantic action that manipulated
         yyla.  (However, yyla is currently not documented for users.)
       - Of course, the expected token list depends on states to have
         correct lookahead information, and it depends on the parser not
         to perform extra reductions after fetching a lookahead from the
         scanner and before detecting a syntax error.  Thus, state merging
         (from LALR or IELR) and default reductions corrupt the expected
         token list.  However, the list is correct for canonical LR with
         one exception: it will still contain any token that will not be
         accepted due to an error action in a later state.
    */

    if (!yyctx.lookahead ().empty ())
      {
        if (yyarg)
          yyarg[0] = yyctx.token ();
        int yyn = yyctx.expected_tokens (yyarg ? yyarg + 1 : yyarg, yyargn - 1);
        return yyn + 1;
      }
    return 0;
  }

  // Generate an error message.
  std::string
  ParserGen::yysyntax_error_ (const context& yyctx) const
  {
    // Its maximum.
    enum { YYARGS_MAX = 5 };
    // Arguments of yyformat.
    symbol_kind_type yyarg[YYARGS_MAX];
    int yycount = yy_syntax_error_arguments_ (yyctx, yyarg, YYARGS_MAX);

    char const* yyformat = YY_NULLPTR;
    switch (yycount)
      {
#define YYCASE_(N, S)                         \
        case N:                               \
          yyformat = S;                       \
        break
      default: // Avoid compiler warnings.
        YYCASE_ (0, YY_("syntax error"));
        YYCASE_ (1, YY_("syntax error, unexpected %s"));
        YYCASE_ (2, YY_("syntax error, unexpected %s, expecting %s"));
        YYCASE_ (3, YY_("syntax error, unexpected %s, expecting %s or %s"));
        YYCASE_ (4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
        YYCASE_ (5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
      }

    std::string yyres;
    // Argument number.
    std::ptrdiff_t yyi = 0;
    for (char const* yyp = yyformat; *yyp; ++yyp)
      if (yyp[0] == '%' && yyp[1] == 's' && yyi < yycount)
        {
          yyres += symbol_name (yyarg[yyi++]);
          ++yyp;
        }
      else
        yyres += *yyp;
    return yyres;
  }


  const short ParserGen::yypact_ninf_ = -1151;

  const short ParserGen::yytable_ninf_ = -546;

  const short
  ParserGen::yypact_[] =
  {
    -112,  -130,  -116,  -109,  -105,    59,   -94, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151,   189,    -3,  2339,   341,  1409,
     -88,   225,  -116,   -80,   -68,   225,   -66,    10, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
    4304, -1151,  4465, -1151, -1151, -1151,   -66,   139, -1151, -1151,
   -1151, -1151, -1151,   -64,  4948, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151,  5109, -1151, -1151,  5109, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151,   191, -1151, -1151,    26,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151,    66, -1151, -1151,    98,   -94, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151,  2160, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151,   108, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151,  1597, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,     1, -1151,
   -1151, -1151,  2412,   225,   307, -1151,  2694,  1973,  2855,  4626,
    4626,  4626,   -37,   -36,   -37,   -34,   -33,  4465,  4626,  4626,
    4626,   -33,  4626,  4626,   -33,   -27,   -25,   -24,   -66,  4626,
    4626,   -23,   -66,   -66,   -66,   -66,  4787,  4787,  4787,  4626,
     -15,   -33,   -13,  4626,   -66,  4465,  4626,   -33,   -33,  4787,
     -33,   -11,    -9,    -4,    -1,  4626,  4787,  4787,  4787,     4,
    4626,     5,  4626,   -33,   -33,   -66,   324,  4787,  4787,     6,
    4787,    12,   -33,    13,   -37,    14,  4626,   -66,   -66,   -66,
     -66,   -66,    18,   -66,  4787,   -33,    24,    27,   -33,    28,
    4626,  4626,    29,    33,  4626,    36,  4465,  4465,    42,    45,
      48,    61,  4626,  4626,  4465,  4465,  4465,  4465,  4465,  4465,
    4465,  4465,  4465,  4465,   -66,    62,  4465,  4787,  4787,  2695,
      11,   124,  -116,   -60,  -116, -1151,     8,  5109,  5109,  2517,
   -1151,  -103, -1151,  5251, -1151,  5251, -1151,    68,   115, -1151,
   -1151, -1151, -1151,  4304, -1151, -1151,  4465, -1151, -1151, -1151,
   -1151, -1151,    77, -1151,    82,    90,    91,  4465,    97,  4465,
    4465,   100,   106,   127,   143,   145,   151,   152,   153,   154,
   -1151, -1151,  4304,   144,   160,   162,  4465,   176,   163,   227,
     228,  2160,   229, -1151,   167, -1151,   170,   235,   173,   174,
     238,   178,   179,   180,  4465,   183,  4465,   184,   243,   188,
     193,   194,   196,   260,   200,   201,   202,  4465,   205,   206,
    4465,  4465,  4465,   207,   271,   210,   211,   277,   226,   230,
     288,   232,   233,  4304,   237,  4465,   239,   241,   244,   293,
     245,   249,   250,   252,   253,   254,   255,   256,   269,   291,
     273,   282,   292,   308,   309,  4465,   298,   310,   311,  4465,
     312,  4465,   313,  4465,   314,   315,   320,   321,   325,   296,
     301,  4465,   293,   370,   326,   330,   331,  4465,  4465,   332,
    4465,   335,   336,  4465,   337,   338,  4465,   339,  4465,   342,
     343,  4465,  4465,  4465,  4465,   344,   345,   346,   347,   348,
     354,   356,   359,   360,   361,   362,   363,   293,  4465,   364,
     378,   369,   371,   387,   373,   376, -1151, -1151, -1151, -1151,
    4465, -1151, -1151,    11,   428,   380, -1151,  4304,   300,  -118,
    5393, -1151, -1151, -1151, -1151, -1151,   381,   225,   382, -1151,
   -1151, -1151, -1151, -1151, -1151,   385,  1785, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151,   -40, -1151,   388, -1151, -1151, -1151,
   -1151,   389, -1151,   390,  4465, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151,  3016,  3177,   391,  4465, -1151, -1151,
    4465,  4465,   442,  4465,  4465,  4465,  4465, -1151, -1151,  4465,
   -1151, -1151,  4465, -1151, -1151, -1151,  4465, -1151,  4465, -1151,
     307,   455, -1151, -1151, -1151, -1151,  4465, -1151, -1151, -1151,
    4465, -1151, -1151,  4465,  4465,  4465, -1151,  4465, -1151, -1151,
    4465, -1151, -1151,  4465, -1151, -1151,   393, -1151,  4465, -1151,
   -1151, -1151,  4465,   450, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151,  4465, -1151, -1151,  4465, -1151, -1151,  4465,
    4465, -1151, -1151,  4465, -1151,   397, -1151,  4465, -1151,  4465,
   -1151, -1151, -1151,  4465,  4465,  4465,   452,  4465, -1151, -1151,
   -1151,  4465,  4465, -1151,  4465, -1151, -1151,  4465, -1151, -1151,
    4465, -1151,  4465, -1151, -1151,  4465,  4465,  4465,  4465, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151,   453,  4465, -1151,  4465, -1151, -1151,  4465, -1151, -1151,
   -1151, -1151,   307,   440, -1151, -1151,   225, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151,   225, -1151, -1151,  5251,  2590,
   -1151,  5251,   401, -1151,   402,   403,   405,   406,   407,   408,
     451,   410, -1151,  4465,    20,   467,   466,   467,   457,   457,
     457,   414,   415, -1151,  4465,   457,  3338,  4465,  4465,   419,
     457,   457,   457,   421,   423, -1151,  4465,   457,   457,   424,
     457, -1151,   425,   429,   468,   482,   484,   431,  4465,   457,
   -1151, -1151, -1151,  3338,   432,   434,  4465,  4465,  4465,   435,
    4465,   436,   457,   457, -1151,   307,   437,   225,   -51,  5438,
     439, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151,  4465,   481,   441, -1151,  4465,  4465,   487,   494,
    4465,   457,    11,   457,   457,  4465,   443,   446,   447,   449,
     463,   520,   469,  3499,  4465,   471,   472,   474,   475,   479,
     483, -1151,   488,   489,   490,   492,   497,   498,  3660, -1151,
     499,  4465,   510,  4465,  4465,   500,   502,   504,  3821,  3982,
    4143,   507,   511,   512,   514,   515,   517,   518,   521,   522,
     526,   531, -1151, -1151,   538,   539, -1151, -1151,   540, -1151,
    4465,   523, -1151, -1151, -1151,  4465,   528,  4465,   594, -1151,
     451, -1151,   547,   481, -1151,   550,   552,   554, -1151, -1151,
    4465,   556, -1151,   558, -1151,   561,   562, -1151,   564,   565,
     566, -1151,   567,   570,   572, -1151,   575,   577, -1151, -1151,
    4465,   619,   620, -1151,   580,   581,   584,   586,   587, -1151,
   -1151,   589,   591,   592, -1151,   596, -1151,   598,   603, -1151,
   -1151, -1151, -1151,  4465, -1151,  4465,   645, -1151,  4465,   481,
     607,   608, -1151, -1151, -1151,   611, -1151,   613, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,   614,  4465,
    4465, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151,   617, -1151,  4465,   457,   669,   623, -1151,   625,
     627, -1151, -1151,   628,   633,   634, -1151,   670,   487,   638,
   -1151, -1151,   639,   640, -1151,  4465,   528, -1151, -1151, -1151,
     641,   645,   643,   457, -1151,   647,   650, -1151
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     641,     4,   626,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   385,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   640,     0,    70,    72,     0,    71,   137,   642,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   212,   227,   213,   228,   214,   215,   216,
     268,   197,   386,   625,   179,   280,   198,   273,   274,   199,
     180,   181,   217,   275,   276,   229,   230,   279,   277,   218,
     219,   220,   175,   200,   201,   202,   182,   183,   231,   232,
     221,   222,   203,   223,   204,   184,   177,   176,   205,   269,
     233,   234,   235,   237,   236,   206,   238,   224,   251,   252,
     253,   254,   255,   256,   259,   207,   239,   208,   129,   132,
     133,   134,   135,   131,   130,   242,   240,   241,   243,   244,
     245,   209,   258,   261,   186,   187,   188,   189,   190,   191,
     246,   192,   193,   248,   247,   210,   194,   225,   226,   637,
     688,   689,   690,   691,   692,   693,     0,   627,   636,     0,
     321,   320,   319,   317,   316,   315,   309,   308,   307,   313,
     312,   311,   306,   310,   314,   318,    25,    20,    21,    22,
      23,    26,    28,     0,    24,     9,     0,     7,   323,   322,
     282,   283,   284,   285,   286,   287,   288,   289,   682,   685,
     290,   281,   291,   292,   293,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   305,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     342,   343,   344,   337,   338,   339,   340,   341,   677,   104,
     678,   679,   680,   345,   379,   347,   118,   350,   357,   358,
     349,   348,   359,   367,   366,   388,   425,   389,   390,   391,
     392,   393,   394,   395,   396,   397,   398,   404,   405,   406,
     399,   400,   401,   402,   403,   416,   417,   418,   419,   420,
     421,   422,   423,   424,   426,   427,   428,   429,   430,   360,
     465,   466,   467,   369,   471,   472,   473,   474,   475,   476,
     477,   478,   364,   491,   492,   493,   368,   520,   521,   522,
     523,   526,   524,   525,   531,   533,   527,   528,   534,   532,
     529,   530,   494,   495,   496,   502,   511,   497,   498,   499,
     500,   501,   503,   504,   505,   506,   507,   508,   509,   510,
     512,   365,   659,   660,   661,   662,   663,   664,   665,   361,
     673,   674,   362,   694,   695,   696,   697,   698,   699,   700,
     363,   708,   709,   710,   711,   712,   713,   714,   715,   716,
     717,   120,   127,   128,   112,    90,    87,    88,    64,    63,
      60,    59,    62,    56,    55,    58,    48,    47,    50,    52,
      51,    54,     0,    49,    53,    57,    61,   646,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    65,
      66,    67,   648,    68,   643,   645,   650,   649,   647,   644,
     635,   634,   633,   632,   629,   628,   631,   630,     0,   638,
     639,    18,     0,     0,     0,     8,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   122,     0,     0,     0,   387,     0,     0,     0,     0,
     655,     0,    27,     0,    29,     0,    69,     0,     0,   681,
     683,   684,   686,     0,   374,   346,     0,   351,   376,   352,
     356,   377,     0,   355,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     345,   345,     0,     0,     0,     0,     0,   543,     0,     0,
       0,     9,     0,   353,     0,   354,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   482,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   600,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   600,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   600,     0,     0,
       0,     0,     0,     0,     0,     0,   378,   382,   383,   380,
       0,   384,   121,     0,   124,   113,    89,     0,     0,     0,
       0,    91,    93,    94,    92,    95,     0,     0,     0,   658,
     657,   654,   656,   622,   623,     0,     0,    30,    32,    33,
      34,    35,    31,    17,     0,   687,     0,   433,   458,   461,
     431,     0,   468,     0,     0,   479,   480,   457,   460,   459,
     432,   462,   434,   701,     0,     0,     0,     0,   452,   455,
       0,     0,   535,     0,     0,     0,     0,   556,   558,     0,
     559,   561,     0,   565,   567,   463,     0,   702,     0,   436,
       0,     0,   485,   437,   703,   704,     0,   568,   570,   486,
       0,   488,   489,     0,     0,     0,   490,     0,   562,   564,
       0,   577,   579,     0,   580,   582,     0,   438,     0,   440,
     705,   706,     0,     0,   407,   408,   409,   410,   411,   412,
     413,   414,   415,     0,   589,   591,     0,   592,   594,     0,
       0,   571,   573,     0,   707,     0,   469,     0,   464,     0,
     608,   609,   610,     0,     0,     0,     0,     0,   586,   588,
     668,     0,     0,   671,     0,   451,   454,     0,   372,   373,
       0,   448,     0,   614,   615,     0,     0,     0,     0,   453,
     456,   723,   724,   725,   726,   727,   728,   620,   729,   730,
     621,     0,     0,   731,     0,   574,   576,     0,   583,   585,
     381,   123,     0,     0,   108,    96,     0,    90,   105,    98,
     100,   103,   102,   101,   651,     0,   652,   624,     0,     0,
      74,     0,     0,   375,     0,     0,     0,     0,     0,     0,
     718,     0,   544,     0,   541,   514,   549,   514,   516,   516,
     516,     0,     0,   483,     0,   516,     0,   595,   595,     0,
     516,   516,   516,     0,     0,   601,     0,   516,   516,     0,
     516,   345,     0,     0,   605,     0,     0,     0,     0,   516,
     345,   345,   345,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   516,   516,   125,     0,     0,     0,     0,     0,
       0,    77,    73,    75,    76,    19,   666,   667,   370,   513,
     481,   675,     0,   720,     0,   536,     0,     0,   537,   547,
       0,   516,     0,   516,   516,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   596,     0,     0,     0,     0,     0,
       0,   676,     0,     0,     0,     0,     0,     0,     0,   470,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   126,   119,     0,    91,    97,    99,     0,   719,
       0,     0,   443,   546,   542,     0,   551,     0,     0,   515,
     718,   550,     0,   720,   517,     0,     0,     0,   435,   445,
       0,     0,   371,     0,   597,     0,     0,   444,     0,     0,
       0,   439,     0,     0,     0,   441,     0,     0,   446,   606,
       0,     0,     0,   447,     0,     0,     0,     0,     0,   613,
     616,     0,     0,     0,   449,     0,   450,     0,     0,   107,
     106,   653,   721,     0,   538,     0,   539,   548,     0,   720,
       0,     0,   557,   560,   566,     0,   569,     0,   598,   599,
     563,   578,   581,   602,   590,   593,   572,   442,     0,     0,
       0,   603,   587,   669,   670,   672,   617,   618,   619,   604,
     575,   584,     0,   552,     0,   516,   541,     0,   555,     0,
       0,   487,   607,     0,     0,     0,   540,     0,   537,     0,
     519,   484,     0,     0,   722,     0,   551,   518,   612,   611,
       0,   539,     0,   516,   553,     0,     0,   554
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1151, -1151, -1151,   476,   783, -1151, -1151, -1151, -1151,    39,
   -1151, -1151, -1151, -1151, -1151, -1151,    96,  -964,  -619,   223,
     -14, -1151, -1151,  -287,   -12, -1151, -1151, -1151, -1151,  -272,
    -351, -1151, -1151, -1151,  -350, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151,    -6, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151,     2, -1151,   -16, -1151,   -75, -1151, -1151,   -38,
     -28,   -19,    -2,    21,   -52,    35,   -71,    47,    57,    89,
     101,   113,     3,    17,    -8,    25,  -615,   688,  -663,   -72,
   -1151,   222, -1151,  -319,   -81,  -409,   150, -1151,   -62,   374,
     610,  5073, -1151, -1151, -1151,     9, -1151,  -807, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151,  -294,  -953, -1151, -1151, -1151, -1151,  -544,  -554,  -527,
   -1151, -1151, -1151, -1151,  -546, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
    -297, -1151, -1151,  -709, -1151, -1151, -1151, -1151,  -539, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151, -1151, -1151,   656,  -556, -1151, -1151, -1151, -1151,   125,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,
   -1151,  -497, -1151, -1151, -1151, -1151, -1151, -1151,   246, -1151,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151,  -425, -1150,
   -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151, -1151
  };

  const short
  ParserGen::yydefgoto_[] =
  {
       0,     5,     7,    16,   755,    27,    28,    29,    30,  1010,
      31,    32,    33,    34,   502,   634,   837,   838,   467,  1018,
     636,   840,  1019,  1020,     9,    17,    79,    80,   446,   623,
     821,   822,  1011,  1089,  1012,   823,    81,   824,   825,    82,
      83,   622,    84,   220,    86,    87,   621,   814,  1003,  1086,
      88,   221,   222,    97,    98,   223,   287,   288,   289,   290,
     291,   292,   293,   294,   295,   296,   297,   298,   299,   300,
     301,   302,   303,   304,   305,   306,   307,   315,   508,   645,
     648,   684,   649,   317,   318,   661,   709,   319,   320,   651,
     652,   321,   619,   809,   810,   224,   225,   628,   322,   323,
     324,   325,   326,   327,   328,   329,   330,   331,   332,   333,
     334,   335,   336,   337,   338,   339,   340,   341,   342,   343,
     344,   345,   346,   347,   348,   349,   350,   351,   352,   353,
     354,   355,   356,   357,   358,   359,   360,   361,   362,   363,
     364,   365,   366,   891,   367,   368,   369,   370,   371,   372,
     373,  1111,  1116,   374,   375,   376,  1034,  1176,  1275,  1108,
     872,  1109,  1178,  1113,  1236,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,   388,   389,   390,   391,
    1125,   392,   393,   923,   394,   395,   396,  1142,   756,   397,
     398,   399,   400,   401,   402,   403,   404,   405,   406,   407,
     408,   409,   410,   835,   499,    13,    19,   500,   226,   227,
      11,    18,    99,   484,   485,   486,   487,   488,   629,   630,
     411,   412,   413,   414,   415,   416,   417,   418,   419,   420,
     421,   309,   310,   311,   506,   312,   507,   642,   228,   422,
     423,   424,   425,   426,   427,   428,   429,   430,  1103,  1171,
     431,   432,   433,   434,   435,   436,   437,   438,   439,   440
  };

  const short
  ParserGen::yytable_[] =
  {
     316,    90,   442,    90,    96,   812,   443,   864,   865,   640,
     251,    85,   482,   249,   839,   482,   839,   249,   468,    89,
     816,   468,   476,   817,   247,   476,    91,   833,   247,  1021,
       6,   483,   817,  1241,   483,   233,   234,   235,   248,   757,
     758,   474,   248,  1007,   474,     8,   250,  1106,  -545,  -545,
     250,  1107,    10,   956,  1091,   469,    12,  1094,   469,    14,
     246,   818,   258,   259,   254,   470,   819,    15,   470,   834,
     818,   829,   830,   229,   471,   819,    35,   471,   230,   231,
     232,   252,   279,   233,   234,   235,  1117,  1118,   991,  1277,
     257,   472,  1122,   253,   472,   255,   444,  1128,  1129,  1130,
       1,     2,     3,     4,  1134,  1135,   501,  1137,   503,   236,
     237,   238,   666,   504,   473,   669,  1147,   473,   620,   631,
     239,   240,   241,   313,   657,   820,   659,   660,   475,  1160,
    1161,   475,   695,   670,   820,   671,   672,   676,   701,   702,
     477,   706,   708,   477,   813,   694,   845,   696,   843,   707,
     478,   710,   844,   478,   727,   728,   711,   847,  1180,   712,
    1182,  1183,   848,   750,   723,   725,   745,   244,   827,   867,
     849,   850,   749,   751,   753,   866,   766,   852,   761,   769,
     855,   873,   479,   774,   767,   479,   856,   768,   770,   773,
     650,   650,   650,   776,   480,   871,   778,   480,  1001,   650,
     650,   650,   781,   650,   650,   782,   481,   857,   783,   481,
     650,   650,  1021,   242,   243,   244,   245,   685,   685,   685,
     650,   784,   798,   858,   650,   859,   916,   650,   260,   261,
     685,   860,   861,   862,   863,   262,   650,   685,   685,   685,
     868,   650,   869,   650,   874,   875,   876,   877,   685,   685,
     878,   685,   879,   880,   881,   882,   890,   650,   883,   884,
     885,   490,   491,   887,   889,   685,   492,   493,   892,   263,
     264,   650,   650,   893,   894,   650,   895,   896,   265,   266,
     897,   898,   899,   650,   650,   901,   902,   906,   907,   267,
     908,   909,   494,   495,   910,   230,   231,   232,   685,   685,
     233,   234,   235,   496,   497,   913,   911,   922,   933,   936,
     912,   270,   914,   915,   841,   940,   841,   917,   953,   919,
    1005,   920,  1287,   954,   921,   924,   236,   237,   238,   925,
     926,   271,   927,   928,   929,   930,   931,   239,   240,   241,
     949,   281,    20,    21,    22,    23,    24,    25,    26,   932,
    1305,    37,   498,   934,    38,    39,    40,    41,    42,    43,
      44,    45,   935,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,   957,   937,   938,
     941,   942,   944,   946,   948,   994,   260,   261,  1138,   839,
     950,   951,   839,   262,   997,   952,   958,  1148,  1149,  1150,
     959,   960,   963,   730,   731,   965,   966,   968,   969,   971,
     732,    92,   973,   974,   979,   980,   981,   982,   983,   638,
     242,   243,   244,   245,   984,    93,   985,   263,   264,   986,
     987,   988,   989,   990,   993,   662,   265,   266,   627,   995,
     656,   996,   658,   998,   733,   734,   999,   267,  1002,  1004,
    1006,  1014,  1016,   735,   736,  1017,  1033,  1023,  1024,  1025,
    1029,  1044,  1053,   699,   737,  1056,  1062,  1068,  1080,   270,
    1085,  1095,  1096,  1097,  1098,  1102,  1099,  1100,  1101,  1104,
    1110,    90,  1112,  1119,  1120,   249,   738,  1181,  1127,   271,
    1115,  1131,  1132,  1136,  1141,  1139,   247,  1143,  1140,  1144,
    1145,  1152,   752,  1153,  1157,  1159,  1170,  1163,  1168,  1175,
     248,  1172,  1177,  1185,   779,   780,  1186,  1187,   250,  1188,
      94,    95,   787,   788,   789,   790,   791,   792,   793,   794,
     795,   796,   637,  1189,   799,  1190,   482,   482,  1210,  1191,
    1195,  1196,   468,   468,  1197,  1198,   476,   476,   468,  1199,
     468,  1235,   476,  1200,   476,   483,   483,  1233,  1201,  1202,
    1203,   483,  1204,   483,   846,   474,   474,  1205,  1206,  1208,
    1213,   474,  1214,   474,  1215,   851,  1192,   853,   854,   469,
     469,  1219,  1220,  1221,  1222,   469,  1223,   469,  1224,   470,
     470,  1225,  1226,    90,   870,   470,  1227,   470,   471,   471,
     815,  1228,   826,   807,   471,   627,   471,  1229,   249,  1230,
    1231,   808,   886,  1238,   888,   472,   472,  1240,   811,   247,
    1242,   472,  1243,   472,  1244,   900,  1246,  1247,   903,   904,
     905,  1248,  1249,   248,  1250,  1251,  1252,  1253,   473,   473,
    1254,   250,  1255,   918,   473,  1256,   473,  1257,  1259,  1260,
    1261,  1262,   475,   475,  1263,   828,  1264,  1265,   475,  1266,
     475,  1267,  1268,   939,   477,   477,  1269,   943,  1270,   945,
     477,   947,   477,  1271,   478,   478,  1274,  1278,  1279,   955,
     478,  1280,   478,  1281,  1282,   961,   962,  1285,   964,   841,
    1107,   967,   841,  1289,   970,  1290,   972,  1291,  1292,   975,
     976,   977,   978,  1293,  1294,  1295,   479,   479,  1297,  1298,
    1299,  1302,   479,  1304,   479,   635,   992,  1306,   480,   480,
    1307,   842,  1093,   505,   480,  1088,   480,  1165,  1000,  1167,
     481,   481,   775,  1114,  1296,  1013,   481,  1303,   481,  1288,
    1301,  1126,   489,   643,   832,  1239,     0,     0,   308,   688,
     691,     0,     0,     0,     0,     0,     0,  1008,     0,     0,
       0,   704,   447,     0,     0,     0,     0,     0,   715,   718,
     721,     0,  1026,     0,     0,     0,     0,     0,     0,   740,
     743,     0,   747,     0,     0,  1030,     0,     0,  1031,  1032,
       0,  1035,  1036,  1037,  1038,     0,   764,  1039,     0,   256,
    1040,     0,   249,     0,  1041,  1043,  1042,     0,     0,   249,
       0,     0,     0,   247,  1045,     0,     0,     0,  1046,     0,
     247,  1047,  1048,  1049,     0,  1050,  1022,   248,  1051,   801,
     804,  1052,     0,     0,   248,   250,  1054,     0,     0,     0,
    1055,     0,   250,     0,     0,     0,     0,     0,     0,   441,
       0,  1057,     0,     0,  1058,     0,  1015,  1059,  1060,     0,
       0,  1061,     0,     0,     0,  1063,     0,  1064,     0,     0,
       0,  1065,  1066,  1067,     0,  1069,     0,     0,     0,  1070,
    1071,     0,  1072,     0,     0,  1073,     0,     0,  1074,     0,
    1075,     0,     0,  1076,  1077,  1078,  1079,     0,     0,     0,
     686,   689,   692,     0,     0,     0,     0,     0,     0,     0,
    1081,     0,  1082,   705,     0,  1083,     0,  1084,     0,     0,
     716,   719,   722,     0,     0,     0,     0,     0,     0,     0,
       0,   741,   744,   468,   748,     0,   468,   476,     0,     0,
     476,     0,     0,     0,     0,     0,   483,     0,   765,   483,
       0,  1105,     0,     0,     0,     0,   474,     0,     0,   474,
       0,     0,  1121,     0,  1123,  1124,  1124,     0,     0,     0,
     469,     0,     0,   469,  1133,     0,     0,     0,     0,     0,
     470,   802,   805,   470,     0,     0,  1146,     0,   249,   471,
       0,  1151,   471,     0,  1154,  1155,  1156,   249,  1158,   247,
    1162,     0,     0,     0,  1013,     0,   472,     0,   247,   472,
       0,     0,     0,   248,     0,     0,     0,     0,     0,     0,
    1169,   250,   248,     0,  1173,  1174,     0,     0,  1179,   473,
     250,     0,   473,  1184,     0,  1087,     0,     0,     0,     0,
       0,  1193,  1194,   475,  1090,     0,   475,     0,     0,     0,
       0,     0,     0,     0,     0,   477,     0,     0,   477,  1209,
       0,  1211,  1212,     0,     0,   478,     0,     0,   478,   249,
       0,   249,     0,     0,     0,     0,     0,     0,     0,     0,
     247,     0,   247,     0,     0,     0,     0,     0,  1232,     0,
       0,     0,     0,  1234,   248,  1237,   248,   479,     0,     0,
     479,     0,   250,     0,   250,     0,     0,     0,  1245,   480,
     654,   655,   480,     0,     0,     0,  1164,     0,   663,   664,
     665,   481,   667,   668,   481,     0,     0,     0,  1258,   674,
     675,     0,     0,     0,     0,     0,     0,     0,     0,   693,
       0,     0,     0,   697,     0,     0,   700,     0,     0,     0,
       0,  1272,     0,  1273,     0,   713,  1276,     0,     0,     0,
     724,     0,   726,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   754,  1283,  1284,     0,
       0,     0,     0,     0,   308,     0,     0,   647,   647,   647,
     771,   772,  1286,     0,   777,     0,   647,   647,   647,     0,
     647,   647,   785,   786,     0,     0,     0,   647,   647,     0,
       0,     0,     0,  1300,   683,   683,   683,   647,     0,     0,
       0,   647,     0,     0,   647,     0,     0,   683,     0,     0,
       0,     0,     0,   647,   683,   683,   683,     0,   647,     0,
     647,     0,     0,     0,     0,   683,   683,     0,   683,     0,
       0,     0,     0,     0,   647,     0,     0,     0,     0,     0,
       0,     0,   683,     0,     0,     0,     0,     0,   647,   647,
       0,     0,   647,     0,     0,     0,     0,     0,     0,     0,
     647,   647,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   683,   683,     0,     0,     0,
       0,   673,     0,     0,     0,   677,   678,   679,   680,   682,
     687,   690,     0,     0,     0,     0,     0,   698,     0,     0,
       0,   308,   703,     0,     0,     0,     0,     0,     0,   714,
     717,   720,     0,     0,     0,     0,     0,     0,   729,     0,
     739,   742,     0,   746,     0,     0,     0,     0,     0,     0,
     308,     0,     0,   759,   760,     0,   762,   763,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   797,     0,     0,
     800,   803,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   308,   100,   101,   102,   103,   104,   105,   106,    37,
     107,   108,    38,    39,    40,    41,    42,    43,    44,    45,
       0,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,   109,   110,   111,   112,   113,
       0,     0,   114,   115,     0,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,     0,
       0,     0,   130,   131,     0,     0,     0,   132,     0,   133,
     134,   135,     0,   136,     0,   137,   138,   139,     0,     0,
     140,   141,   142,    73,   143,   308,   144,   145,   146,   147,
       0,     0,     0,   148,   149,   150,   151,   152,   153,   154,
     155,     0,     0,     0,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,     0,   166,   167,   168,   169,     0,
       0,   170,   171,   172,   173,   174,   175,   176,     0,     0,
     177,   178,   179,   180,   181,   182,   183,   184,   185,     0,
     186,   187,   188,   189,   190,   191,   192,   193,   194,     0,
       0,   195,   196,   197,   198,   199,   200,   201,   202,   203,
       0,     0,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,     0,   218,    78,   219,
     509,   510,   511,   512,   513,   514,   515,    37,   516,   517,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,   518,   519,   520,   521,   522,     0,     0,
     523,   524,     0,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
     539,   540,     0,     0,     0,   624,     0,     0,   541,   542,
       0,   543,     0,   544,   545,   546,     0,     0,   547,   548,
     549,   625,   550,     0,   551,   552,   553,   554,     0,     0,
       0,   555,   556,   557,   558,   559,   560,   561,   562,     0,
       0,     0,   563,   564,   565,   566,   567,   568,   569,   570,
     571,   572,     0,   573,   574,   575,   576,     0,     0,   577,
     578,   579,   580,   581,   582,   583,     0,     0,   584,   585,
     586,   587,   588,   589,   590,   591,   626,     0,   593,   594,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   595,
     596,   597,   598,   599,   600,   601,   602,   603,     0,     0,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   616,   617,     0,   618,    94,    95,   509,   510,
     511,   512,   513,   514,   515,    37,   516,   517,    38,    39,
      40,    41,    42,    43,    44,    45,     0,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,   518,   519,   520,   521,   522,     0,     0,   523,   524,
       0,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538,     0,     0,     0,   539,   540,
       0,     0,     0,     0,     0,     0,   541,   542,     0,   543,
       0,   544,   545,   546,     0,     0,   547,   548,   549,   625,
     550,     0,   551,   552,   553,   554,     0,     0,     0,   555,
     556,   557,   558,   559,   560,   561,   562,     0,     0,     0,
     563,   564,   565,   566,   567,   568,   569,   570,   571,   572,
       0,   573,   574,   575,   576,     0,     0,   577,   578,   579,
     580,   581,   582,   583,     0,     0,   584,   585,   586,   587,
     588,   589,   590,   591,   592,     0,   593,   594,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   595,   596,   597,
     598,   599,   600,   601,   602,   603,     0,     0,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     616,   617,     0,   618,    94,    95,   100,   101,   102,   103,
     104,   105,   106,    37,   107,   108,    38,    39,    40,    41,
      42,    43,    44,    45,     0,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,   109,
     110,   111,   112,   113,     0,     0,   114,   115,     0,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,     0,     0,     0,   130,   131,     0,     0,
       0,   132,     0,   641,   134,   135,     0,   136,     0,   137,
     138,   139,     0,     0,   140,   141,   142,    73,   143,     0,
     144,   145,   146,   147,     0,     0,     0,   148,   149,   150,
     151,   152,   153,   154,   155,     0,     0,     0,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,     0,   166,
     167,   168,   169,     0,     0,   170,   171,   172,   173,   174,
     175,   176,     0,     0,   177,   178,   179,   180,   181,   182,
     183,   184,   185,     0,   186,   187,   188,   189,   190,   191,
     192,   193,   194,     0,     0,   195,   196,   197,   198,   199,
     200,   201,   202,   203,     0,     0,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   217,
       0,   218,    78,   509,   510,   511,   512,   513,   514,   515,
       0,   516,   517,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   518,   519,   520,   521,
     522,     0,     0,   523,   524,     0,   525,   526,   527,   528,
     529,   530,   531,   532,   533,   534,   535,   536,   537,   538,
       0,     0,     0,   539,   540,     0,     0,     0,     0,     0,
       0,   541,   542,     0,   543,     0,   544,   545,   546,     0,
       0,   547,   548,   549,     0,   550,     0,   551,   552,   553,
     554,     0,     0,     0,   555,   556,   557,   558,   559,   560,
     561,   562,     0,     0,     0,   563,   564,   565,   566,   567,
     568,   569,   570,   571,   572,     0,   573,   574,   575,   576,
       0,     0,   577,   578,   579,   580,   581,   582,   583,     0,
       0,   584,   585,   586,   587,   588,   589,   590,   591,   592,
       0,   593,   594,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   595,   596,   597,   598,   599,   600,   601,   602,
     603,     0,     0,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   616,   617,    36,   618,    37,
       0,     0,    38,    39,    40,    41,    42,    43,    44,    45,
       0,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    70,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    71,
       0,     0,    37,     0,    72,    38,    39,    40,    41,    42,
      43,    44,    45,    73,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,     0,     0,
       0,     0,     0,     0,    74,     0,    75,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   633,     0,     0,     0,
      76,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    77,    37,    78,     0,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   831,     0,     0,
      37,    94,    95,    38,    39,    40,    41,    42,    43,    44,
      45,   625,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1092,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   625,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,    94,    95,    38,    39,
      40,    41,    42,    43,    44,    45,     0,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,     0,     0,     0,     0,   258,   259,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   230,   231,   232,     0,     0,   233,
     234,   235,     0,   639,     0,   806,     0,     0,     0,    94,
      95,     0,     0,   260,   261,     0,     0,     0,     0,    73,
     262,     0,     0,     0,     0,   236,   237,   238,     0,     0,
       0,     0,     0,     0,     0,     0,   239,   240,   241,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,     0,     0,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    78,     0,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   242,
     243,   244,   245,   284,   285,   286,   258,   259,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   230,   231,   232,     0,     0,
     233,   234,   235,     0,   644,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   260,   261,     0,     0,     0,     0,
       0,   262,     0,     0,     0,     0,   236,   237,   238,     0,
       0,     0,     0,     0,     0,     0,     0,   239,   240,   241,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   263,   264,     0,     0,     0,
       0,     0,     0,     0,   265,   266,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   313,   314,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   270,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     242,   243,   244,   245,   284,   285,   286,   258,   259,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   230,   231,   232,     0,
       0,   233,   234,   235,     0,  1027,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   260,   261,     0,     0,     0,
       0,     0,   262,     0,     0,     0,     0,   236,   237,   238,
       0,     0,     0,     0,     0,     0,     0,     0,   239,   240,
     241,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,     0,     0,   265,   266,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   267,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   313,   314,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   271,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   242,   243,   244,   245,   284,   285,   286,   258,   259,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   230,   231,   232,
       0,     0,   233,   234,   235,     0,  1028,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   260,   261,     0,     0,
       0,     0,     0,   262,     0,     0,     0,     0,   236,   237,
     238,     0,     0,     0,     0,     0,     0,     0,     0,   239,
     240,   241,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   263,   264,     0,
       0,     0,     0,     0,     0,     0,   265,   266,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   313,   314,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   270,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   242,   243,   244,   245,   284,   285,   286,   258,
     259,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   230,   231,
     232,     0,     0,   233,   234,   235,     0,  1098,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   260,   261,     0,
       0,     0,     0,     0,   262,     0,     0,     0,     0,   236,
     237,   238,     0,     0,     0,     0,     0,     0,     0,     0,
     239,   240,   241,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,     0,     0,   265,   266,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   267,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   313,   314,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     271,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   242,   243,   244,   245,   284,   285,   286,
     258,   259,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   230,
     231,   232,     0,     0,   233,   234,   235,     0,  1192,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   260,   261,
       0,     0,     0,     0,     0,   262,     0,     0,     0,     0,
     236,   237,   238,     0,     0,     0,     0,     0,     0,     0,
       0,   239,   240,   241,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   263,
     264,     0,     0,     0,     0,     0,     0,     0,   265,   266,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   313,
     314,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   270,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   242,   243,   244,   245,   284,   285,
     286,   258,   259,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     230,   231,   232,     0,     0,   233,   234,   235,     0,  1207,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   260,
     261,     0,     0,     0,     0,     0,   262,     0,     0,     0,
       0,   236,   237,   238,     0,     0,     0,     0,     0,     0,
       0,     0,   239,   240,   241,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,     0,     0,   265,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     267,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     313,   314,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   271,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   242,   243,   244,   245,   284,
     285,   286,   258,   259,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   230,   231,   232,     0,     0,   233,   234,   235,     0,
    1216,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     260,   261,     0,     0,     0,     0,     0,   262,     0,     0,
       0,     0,   236,   237,   238,     0,     0,     0,     0,     0,
       0,     0,     0,   239,   240,   241,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,     0,     0,     0,     0,     0,     0,     0,
     265,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   267,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   313,   314,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   270,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   242,   243,   244,   245,
     284,   285,   286,   258,   259,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   230,   231,   232,     0,     0,   233,   234,   235,
       0,  1217,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   260,   261,     0,     0,     0,     0,     0,   262,     0,
       0,     0,     0,   236,   237,   238,     0,     0,     0,     0,
       0,     0,     0,     0,   239,   240,   241,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,     0,
       0,   265,   266,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   267,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   313,   314,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   270,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   271,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   242,   243,   244,
     245,   284,   285,   286,   258,   259,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   230,   231,   232,     0,     0,   233,   234,
     235,     0,  1218,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   260,   261,     0,     0,     0,     0,     0,   262,
       0,     0,     0,     0,   236,   237,   238,     0,     0,     0,
       0,     0,     0,     0,     0,   239,   240,   241,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,     0,     0,     0,     0,     0,
       0,     0,   265,   266,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   267,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   313,   314,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   270,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   242,   243,
     244,   245,   284,   285,   286,   258,   259,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   230,   231,   232,     0,     0,   233,
     234,   235,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   260,   261,     0,     0,     0,     0,     0,
     262,     0,     0,     0,     0,   236,   237,   238,     0,     0,
       0,     0,     0,     0,     0,     0,   239,   240,   241,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,     0,     0,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   242,
     243,   244,   245,   284,   285,   286,   258,   259,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   230,   231,   232,     0,     0,
     233,   234,   235,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   260,   261,     0,     0,     0,     0,
       0,   262,     0,     0,     0,     0,   236,   237,   238,     0,
       0,     0,     0,     0,     0,     0,     0,   239,   240,   241,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   263,   264,     0,     0,     0,
       0,     0,     0,     0,   265,   266,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   313,   314,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   270,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     242,   243,   244,   245,   284,   285,   286,   258,   259,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   230,   231,   232,     0,
       0,   233,   234,   235,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   260,   261,     0,     0,     0,
       0,     0,   262,     0,     0,     0,     0,   236,   237,   238,
       0,     0,     0,     0,     0,     0,     0,     0,   239,   240,
     241,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,     0,     0,   265,   266,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   267,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   646,   314,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   271,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   242,   243,   244,   245,   284,   285,   286,   258,   259,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   230,   231,   232,
       0,     0,   233,   234,   235,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   260,   261,     0,     0,
       0,     0,     0,   262,     0,     0,     0,     0,   236,   237,
     238,     0,     0,     0,     0,     0,     0,     0,     0,   239,
     240,   241,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   263,   264,     0,
       0,     0,     0,     0,     0,     0,   265,   266,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   646,   681,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   270,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   242,   243,   244,   245,   284,   285,   286,   258,
     259,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   230,   231,
     232,     0,     0,   233,   234,   235,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   260,   261,     0,
       0,     0,     0,     0,   262,     0,     0,     0,     0,   236,
     237,   238,     0,     0,     0,     0,     0,     0,     0,     0,
     239,   240,   241,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,     0,     0,   265,   266,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   267,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   445,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     271,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   242,   243,   244,   245,   284,   285,   286,
     448,   449,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   450,
     451,   452,     0,     0,   453,   454,   455,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   260,   261,
       0,     0,     0,     0,     0,   262,     0,     0,     0,     0,
     456,   457,   458,     0,     0,     0,     0,     0,     0,     0,
       0,   459,   460,   461,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   263,
     264,     0,     0,     0,     0,     0,     0,     0,   265,   266,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   313,
     462,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   270,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   271,   448,   449,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   463,   464,   465,   466,   284,   285,
     286,   450,   451,   452,     0,     0,   453,   454,   455,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     260,   261,     0,     0,     0,     0,     0,   262,     0,     0,
       0,     0,   456,   457,   458,     0,     0,     0,     0,     0,
       0,     0,     0,   459,   460,   461,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,     0,     0,     0,     0,     0,     0,     0,
     265,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   267,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   313,   836,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   270,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   271,     0,     0,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   463,   464,   465,   466,
     284,   285,   286,   230,   231,   232,     0,     0,   233,   234,
     235,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   260,   261,     0,     0,     0,     0,     0,   262,
       0,     0,     0,     0,   236,   237,   238,     0,     0,     0,
       0,     0,     0,     0,     0,   239,   240,   241,   230,   231,
     232,     0,     0,   233,   234,   235,     0,  1166,     0,     0,
       0,     0,     0,   263,   264,     0,     0,   260,   261,     0,
       0,     0,   265,   266,   262,     0,     0,     0,     0,   236,
     237,   238,     0,   267,     0,     0,     0,     0,     0,     0,
     239,   240,   241,  1009,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   270,     0,     0,   263,   264,
       0,     0,     0,     0,     0,     0,     0,   265,   266,     0,
       0,     0,   653,   653,   653,   271,     0,     0,   267,     0,
       0,   653,   653,   653,     0,   653,   653,     0,   242,   243,
     244,   245,   653,   653,     0,     0,     0,     0,     0,     0,
     270,     0,   653,     0,     0,     0,   653,     0,     0,   653,
       0,     0,     0,     0,     0,     0,     0,     0,   653,     0,
     271,     0,     0,   653,     0,   653,     0,     0,     0,     0,
       0,     0,     0,   242,   243,   244,   245,     0,     0,   653,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   653,   653,     0,     0,   653,     0,     0,
       0,     0,     0,     0,     0,   653,   653
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,    17,    77,    19,    18,   620,    77,   670,   671,   506,
      22,    17,    93,    21,   633,    96,   635,    25,    93,    17,
      80,    96,    93,    83,    21,    96,    17,   130,    25,   836,
     160,    93,    83,  1183,    96,    75,    76,    77,    21,   578,
     579,    93,    25,   161,    96,   161,    21,    27,    28,    29,
      25,    31,   161,   762,  1018,    93,   161,  1021,    96,     0,
      21,   121,    51,    52,    25,    93,   126,   161,    96,   172,
     121,   627,   628,   161,    93,   126,    79,    96,    70,    71,
      72,   161,   200,    75,    76,    77,  1039,  1040,   797,  1239,
      80,    93,  1045,   161,    96,   161,   160,  1050,  1051,  1052,
     212,   213,   214,   215,  1057,  1058,    80,  1060,    42,   101,
     102,   103,   521,    15,    93,   524,  1069,    96,    10,   118,
     112,   113,   114,   160,   160,   185,   160,   160,    93,  1082,
    1083,    96,   541,   160,   185,   160,   160,   160,   547,   548,
      93,   550,   551,    96,    20,   160,   643,   160,    80,   160,
      93,   160,    37,    96,   563,   564,   160,    80,  1111,   160,
    1113,  1114,    80,   572,   160,   160,   160,   207,   160,    25,
      80,    80,   160,   160,   160,   672,   585,    80,   160,   588,
      80,    18,    93,   592,   160,    96,    80,   160,   160,   160,
     509,   510,   511,   160,    93,    19,   160,    96,   813,   518,
     519,   520,   160,   522,   523,   160,    93,    80,   160,    96,
     529,   530,  1019,   205,   206,   207,   208,   536,   537,   538,
     539,   160,   160,    80,   543,    80,   723,   546,    89,    90,
     549,    80,    80,    80,    80,    96,   555,   556,   557,   558,
      80,   560,    80,   562,    17,    17,    17,    80,   567,   568,
      80,   570,    17,    80,    80,    17,    13,   576,    80,    80,
      80,    70,    71,    80,    80,   584,    75,    76,    80,   130,
     131,   590,   591,    80,    80,   594,    80,    17,   139,   140,
      80,    80,    80,   602,   603,    80,    80,    80,    17,   150,
      80,    80,   101,   102,    17,    70,    71,    72,   617,   618,
      75,    76,    77,   112,   113,    17,    80,    14,    17,    17,
      80,   172,    80,    80,   633,    17,   635,    80,    22,    80,
     817,    80,  1275,    22,    80,    80,   101,   102,   103,    80,
      80,   192,    80,    80,    80,    80,    80,   112,   113,   114,
      25,   202,   153,   154,   155,   156,   157,   158,   159,    80,
    1303,    10,   161,    80,    13,    14,    15,    16,    17,    18,
      19,    20,    80,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    17,    80,    80,
      80,    80,    80,    80,    80,    17,    89,    90,  1061,  1018,
      80,    80,  1021,    96,    17,    80,    80,  1070,  1071,  1072,
      80,    80,    80,    89,    90,    80,    80,    80,    80,    80,
      96,    80,    80,    80,    80,    80,    80,    80,    80,   504,
     205,   206,   207,   208,    80,    94,    80,   130,   131,    80,
      80,    80,    80,    80,    80,   517,   139,   140,   462,    80,
     512,    80,   514,    80,   130,   131,    80,   150,    30,    79,
     160,    80,    80,   139,   140,    80,    24,    79,    79,    79,
      79,    16,    79,   545,   150,    25,    79,    25,    25,   172,
      40,    80,    80,    80,    79,    34,    80,    80,    80,    79,
      23,   507,    26,    79,    79,   503,   172,  1112,    79,   192,
      43,    80,    79,    79,    36,    80,   503,    25,    79,    25,
      79,    79,   574,    79,    79,    79,    35,    80,    79,    32,
     503,    80,    28,    80,   596,   597,    80,    80,   503,    80,
     189,   190,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   503,    80,   616,    25,   627,   628,    38,    80,
      79,    79,   627,   628,    80,    80,   627,   628,   633,    80,
     635,    33,   633,    80,   635,   627,   628,    44,    80,    80,
      80,   633,    80,   635,   646,   627,   628,    80,    80,    80,
      80,   633,    80,   635,    80,   657,    79,   659,   660,   627,
     628,    80,    80,    79,    79,   633,    79,   635,    80,   627,
     628,    80,    80,   619,   676,   633,    80,   635,   627,   628,
     622,    80,   624,   619,   633,   629,   635,    79,   626,    80,
      80,   619,   694,    29,   696,   627,   628,    80,   619,   626,
      80,   633,    80,   635,    80,   707,    80,    79,   710,   711,
     712,    80,    80,   626,    80,    80,    80,    80,   627,   628,
      80,   626,    80,   725,   633,    80,   635,    80,    39,    39,
      80,    80,   627,   628,    80,   626,    80,    80,   633,    80,
     635,    80,    80,   745,   627,   628,    80,   749,    80,   751,
     633,   753,   635,    80,   627,   628,    41,    80,    80,   761,
     633,    80,   635,    80,    80,   767,   768,    80,   770,  1018,
      31,   773,  1021,    80,   776,    80,   778,    80,    80,   781,
     782,   783,   784,    80,    80,    45,   627,   628,    80,    80,
      80,    80,   633,    80,   635,   502,   798,    80,   627,   628,
      80,   635,  1019,   257,   633,  1007,   635,  1088,   810,  1089,
     627,   628,   592,  1037,  1288,   820,   633,  1301,   635,  1276,
    1296,  1048,    96,   507,   629,  1180,    -1,    -1,    70,   537,
     538,    -1,    -1,    -1,    -1,    -1,    -1,   819,    -1,    -1,
      -1,   549,    84,    -1,    -1,    -1,    -1,    -1,   556,   557,
     558,    -1,   854,    -1,    -1,    -1,    -1,    -1,    -1,   567,
     568,    -1,   570,    -1,    -1,   867,    -1,    -1,   870,   871,
      -1,   873,   874,   875,   876,    -1,   584,   879,    -1,    26,
     882,    -1,   820,    -1,   886,   890,   888,    -1,    -1,   827,
      -1,    -1,    -1,   820,   896,    -1,    -1,    -1,   900,    -1,
     827,   903,   904,   905,    -1,   907,   844,   820,   910,   617,
     618,   913,    -1,    -1,   827,   820,   918,    -1,    -1,    -1,
     922,    -1,   827,    -1,    -1,    -1,    -1,    -1,    -1,    76,
      -1,   933,    -1,    -1,   936,    -1,   827,   939,   940,    -1,
      -1,   943,    -1,    -1,    -1,   947,    -1,   949,    -1,    -1,
      -1,   953,   954,   955,    -1,   957,    -1,    -1,    -1,   961,
     962,    -1,   964,    -1,    -1,   967,    -1,    -1,   970,    -1,
     972,    -1,    -1,   975,   976,   977,   978,    -1,    -1,    -1,
     536,   537,   538,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     992,    -1,   994,   549,    -1,   997,    -1,  1002,    -1,    -1,
     556,   557,   558,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   567,   568,  1018,   570,    -1,  1021,  1018,    -1,    -1,
    1021,    -1,    -1,    -1,    -1,    -1,  1018,    -1,   584,  1021,
      -1,  1033,    -1,    -1,    -1,    -1,  1018,    -1,    -1,  1021,
      -1,    -1,  1044,    -1,  1046,  1047,  1048,    -1,    -1,    -1,
    1018,    -1,    -1,  1021,  1056,    -1,    -1,    -1,    -1,    -1,
    1018,   617,   618,  1021,    -1,    -1,  1068,    -1,  1006,  1018,
      -1,  1073,  1021,    -1,  1076,  1077,  1078,  1015,  1080,  1006,
    1085,    -1,    -1,    -1,  1089,    -1,  1018,    -1,  1015,  1021,
      -1,    -1,    -1,  1006,    -1,    -1,    -1,    -1,    -1,    -1,
    1102,  1006,  1015,    -1,  1106,  1107,    -1,    -1,  1110,  1018,
    1015,    -1,  1021,  1115,    -1,  1006,    -1,    -1,    -1,    -1,
      -1,  1123,  1124,  1018,  1015,    -1,  1021,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1018,    -1,    -1,  1021,  1141,
      -1,  1143,  1144,    -1,    -1,  1018,    -1,    -1,  1021,  1087,
      -1,  1089,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1087,    -1,  1089,    -1,    -1,    -1,    -1,    -1,  1170,    -1,
      -1,    -1,    -1,  1175,  1087,  1177,  1089,  1018,    -1,    -1,
    1021,    -1,  1087,    -1,  1089,    -1,    -1,    -1,  1190,  1018,
     510,   511,  1021,    -1,    -1,    -1,  1087,    -1,   518,   519,
     520,  1018,   522,   523,  1021,    -1,    -1,    -1,  1210,   529,
     530,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   539,
      -1,    -1,    -1,   543,    -1,    -1,   546,    -1,    -1,    -1,
      -1,  1233,    -1,  1235,    -1,   555,  1238,    -1,    -1,    -1,
     560,    -1,   562,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   576,  1259,  1260,    -1,
      -1,    -1,    -1,    -1,   506,    -1,    -1,   509,   510,   511,
     590,   591,  1274,    -1,   594,    -1,   518,   519,   520,    -1,
     522,   523,   602,   603,    -1,    -1,    -1,   529,   530,    -1,
      -1,    -1,    -1,  1295,   536,   537,   538,   539,    -1,    -1,
      -1,   543,    -1,    -1,   546,    -1,    -1,   549,    -1,    -1,
      -1,    -1,    -1,   555,   556,   557,   558,    -1,   560,    -1,
     562,    -1,    -1,    -1,    -1,   567,   568,    -1,   570,    -1,
      -1,    -1,    -1,    -1,   576,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   584,    -1,    -1,    -1,    -1,    -1,   590,   591,
      -1,    -1,   594,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     602,   603,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   617,   618,    -1,    -1,    -1,
      -1,   528,    -1,    -1,    -1,   532,   533,   534,   535,   536,
     537,   538,    -1,    -1,    -1,    -1,    -1,   544,    -1,    -1,
      -1,   643,   549,    -1,    -1,    -1,    -1,    -1,    -1,   556,
     557,   558,    -1,    -1,    -1,    -1,    -1,    -1,   565,    -1,
     567,   568,    -1,   570,    -1,    -1,    -1,    -1,    -1,    -1,
     672,    -1,    -1,   580,   581,    -1,   583,   584,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   614,    -1,    -1,
     617,   618,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   723,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    53,    54,    -1,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    73,    74,    -1,    -1,    -1,    78,    -1,    80,
      81,    82,    -1,    84,    -1,    86,    87,    88,    -1,    -1,
      91,    92,    93,    94,    95,   817,    97,    98,    99,   100,
      -1,    -1,    -1,   104,   105,   106,   107,   108,   109,   110,
     111,    -1,    -1,    -1,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,    -1,   126,   127,   128,   129,    -1,
      -1,   132,   133,   134,   135,   136,   137,   138,    -1,    -1,
     141,   142,   143,   144,   145,   146,   147,   148,   149,    -1,
     151,   152,   153,   154,   155,   156,   157,   158,   159,    -1,
      -1,   162,   163,   164,   165,   166,   167,   168,   169,   170,
      -1,    -1,   173,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   186,    -1,   188,   189,   190,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    -1,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      73,    74,    -1,    -1,    -1,    78,    -1,    -1,    81,    82,
      -1,    84,    -1,    86,    87,    88,    -1,    -1,    91,    92,
      93,    94,    95,    -1,    97,    98,    99,   100,    -1,    -1,
      -1,   104,   105,   106,   107,   108,   109,   110,   111,    -1,
      -1,    -1,   115,   116,   117,   118,   119,   120,   121,   122,
     123,   124,    -1,   126,   127,   128,   129,    -1,    -1,   132,
     133,   134,   135,   136,   137,   138,    -1,    -1,   141,   142,
     143,   144,   145,   146,   147,   148,   149,    -1,   151,   152,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   162,
     163,   164,   165,   166,   167,   168,   169,   170,    -1,    -1,
     173,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,   186,    -1,   188,   189,   190,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    -1,    -1,    -1,    73,    74,
      -1,    -1,    -1,    -1,    -1,    -1,    81,    82,    -1,    84,
      -1,    86,    87,    88,    -1,    -1,    91,    92,    93,    94,
      95,    -1,    97,    98,    99,   100,    -1,    -1,    -1,   104,
     105,   106,   107,   108,   109,   110,   111,    -1,    -1,    -1,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
      -1,   126,   127,   128,   129,    -1,    -1,   132,   133,   134,
     135,   136,   137,   138,    -1,    -1,   141,   142,   143,   144,
     145,   146,   147,   148,   149,    -1,   151,   152,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   162,   163,   164,
     165,   166,   167,   168,   169,   170,    -1,    -1,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,    -1,   188,   189,   190,     3,     4,     5,     6,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    -1,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    -1,    -1,    -1,    73,    74,    -1,    -1,
      -1,    78,    -1,    80,    81,    82,    -1,    84,    -1,    86,
      87,    88,    -1,    -1,    91,    92,    93,    94,    95,    -1,
      97,    98,    99,   100,    -1,    -1,    -1,   104,   105,   106,
     107,   108,   109,   110,   111,    -1,    -1,    -1,   115,   116,
     117,   118,   119,   120,   121,   122,   123,   124,    -1,   126,
     127,   128,   129,    -1,    -1,   132,   133,   134,   135,   136,
     137,   138,    -1,    -1,   141,   142,   143,   144,   145,   146,
     147,   148,   149,    -1,   151,   152,   153,   154,   155,   156,
     157,   158,   159,    -1,    -1,   162,   163,   164,   165,   166,
     167,   168,   169,   170,    -1,    -1,   173,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
      -1,   188,   189,     3,     4,     5,     6,     7,     8,     9,
      -1,    11,    12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    46,    47,    48,    49,
      50,    -1,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    81,    82,    -1,    84,    -1,    86,    87,    88,    -1,
      -1,    91,    92,    93,    -1,    95,    -1,    97,    98,    99,
     100,    -1,    -1,    -1,   104,   105,   106,   107,   108,   109,
     110,   111,    -1,    -1,    -1,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   124,    -1,   126,   127,   128,   129,
      -1,    -1,   132,   133,   134,   135,   136,   137,   138,    -1,
      -1,   141,   142,   143,   144,   145,   146,   147,   148,   149,
      -1,   151,   152,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   162,   163,   164,   165,   166,   167,   168,   169,
     170,    -1,    -1,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   185,   186,     8,   188,    10,
      -1,    -1,    13,    14,    15,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    55,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,
      -1,    -1,    10,    -1,    85,    13,    14,    15,    16,    17,
      18,    19,    20,    94,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      -1,    -1,    -1,    -1,   125,    -1,   127,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    94,    -1,    -1,    -1,
     171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   187,    10,   189,    -1,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,    -1,
      10,   189,   190,    13,    14,    15,    16,    17,    18,    19,
      20,    94,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    94,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    10,   189,   190,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    -1,    -1,    -1,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    79,    -1,    80,    -1,    -1,    -1,   189,
     190,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    94,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   139,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   160,   161,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   189,    -1,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,
      75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,
      -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   139,   140,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   160,   161,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
     114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   139,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   160,   161,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,
      -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,
      -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,
     103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,
     113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   139,   140,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   160,   161,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   160,   161,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,
      71,    72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,
      -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,
     101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,
     131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   160,
     161,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   192,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    79,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,
      -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     130,   131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     160,   161,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,
      -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   130,   131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     139,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   160,   161,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   172,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,    51,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,
      -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   130,   131,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   139,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   160,   161,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   172,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,
      -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   130,   131,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   139,   140,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   150,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   160,   161,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   139,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   160,   161,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,
      75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,
      -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   139,   140,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   160,   161,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
     114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   139,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   160,   161,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,
      -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,
      -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,
     103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,
     113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   139,   140,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   160,   161,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   172,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,   131,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,
      71,    72,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,
      -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,
     101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   130,
     131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   150,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   160,
     161,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   192,    51,    52,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,
      -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   130,   131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     139,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   160,   161,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   172,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   192,    -1,    -1,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,
      -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   112,   113,   114,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,
      -1,    -1,    -1,   130,   131,    -1,    -1,    89,    90,    -1,
      -1,    -1,   139,   140,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,   150,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,   160,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   172,    -1,    -1,   130,   131,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,    -1,
      -1,    -1,   509,   510,   511,   192,    -1,    -1,   150,    -1,
      -1,   518,   519,   520,    -1,   522,   523,    -1,   205,   206,
     207,   208,   529,   530,    -1,    -1,    -1,    -1,    -1,    -1,
     172,    -1,   539,    -1,    -1,    -1,   543,    -1,    -1,   546,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   555,    -1,
     192,    -1,    -1,   560,    -1,   562,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   205,   206,   207,   208,    -1,    -1,   576,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   590,   591,    -1,    -1,   594,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   602,   603
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   212,   213,   214,   215,   217,   160,   218,   161,   240,
     161,   426,   161,   421,     0,   161,   219,   241,   427,   422,
     153,   154,   155,   156,   157,   158,   159,   221,   222,   223,
     224,   226,   227,   228,   229,    79,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    80,    85,    94,   125,   127,   171,   187,   189,   242,
     243,   252,   255,   256,   258,   259,   260,   261,   266,   268,
     270,   311,    80,    94,   189,   190,   236,   269,   270,   428,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      73,    74,    78,    80,    81,    82,    84,    86,    87,    88,
      91,    92,    93,    95,    97,    98,    99,   100,   104,   105,
     106,   107,   108,   109,   110,   111,   115,   116,   117,   118,
     119,   120,   121,   122,   123,   124,   126,   127,   128,   129,
     132,   133,   134,   135,   136,   137,   138,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   188,   190,
     259,   267,   268,   271,   311,   312,   424,   425,   454,   161,
      70,    71,    72,    75,    76,    77,   101,   102,   103,   112,
     113,   114,   205,   206,   207,   208,   225,   288,   289,   290,
     291,   240,   161,   161,   225,   161,   220,    80,    51,    52,
      89,    90,    96,   130,   131,   139,   140,   150,   160,   161,
     172,   192,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   209,   210,   211,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   447,
     448,   449,   451,   160,   161,   293,   295,   299,   300,   303,
     304,   307,   314,   315,   316,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   360,   361,   362,
     363,   364,   365,   366,   369,   370,   371,   381,   382,   383,
     384,   385,   386,   387,   388,   389,   390,   391,   392,   393,
     394,   395,   397,   398,   400,   401,   402,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   417,
     418,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   455,   456,   457,   458,   459,   460,   461,   462,
     463,   466,   467,   468,   469,   470,   471,   472,   473,   474,
     475,   220,   272,   282,   160,   161,   244,   293,    51,    52,
      70,    71,    72,    75,    76,    77,   101,   102,   103,   112,
     113,   114,   161,   205,   206,   207,   208,   234,   272,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   300,   304,   429,   430,   431,   432,   433,   429,
      70,    71,    75,    76,   101,   102,   112,   113,   161,   420,
     423,    80,   230,    42,    15,   219,   450,   452,   294,     3,
       4,     5,     6,     7,     8,     9,    11,    12,    46,    47,
      48,    49,    50,    53,    54,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    73,
      74,    81,    82,    84,    86,    87,    88,    91,    92,    93,
      95,    97,    98,    99,   100,   104,   105,   106,   107,   108,
     109,   110,   111,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,   126,   127,   128,   129,   132,   133,   134,
     135,   136,   137,   138,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   151,   152,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   188,   308,
      10,   262,   257,   245,    78,    94,   149,   236,   313,   434,
     435,   118,    80,    94,   231,   235,   236,   225,   272,    79,
     447,    80,   453,   454,    79,   295,   160,   293,   296,   298,
     299,   305,   306,   307,   306,   306,   304,   160,   304,   160,
     160,   301,   295,   306,   306,   306,   301,   306,   306,   301,
     160,   160,   160,   220,   306,   306,   160,   220,   220,   220,
     220,   161,   220,   293,   297,   299,   305,   220,   297,   305,
     220,   297,   305,   306,   160,   301,   160,   306,   220,   295,
     306,   301,   301,   220,   297,   305,   301,   160,   301,   302,
     160,   160,   160,   306,   220,   297,   305,   220,   297,   305,
     220,   297,   305,   160,   306,   160,   306,   301,   301,   220,
      89,    90,    96,   130,   131,   139,   140,   150,   172,   220,
     297,   305,   220,   297,   305,   160,   220,   297,   305,   160,
     301,   160,   304,   160,   306,   220,   404,   404,   404,   220,
     220,   160,   220,   220,   297,   305,   301,   160,   160,   301,
     160,   306,   306,   160,   301,   302,   160,   306,   160,   295,
     295,   160,   160,   160,   160,   306,   306,   295,   295,   295,
     295,   295,   295,   295,   295,   295,   295,   220,   160,   295,
     220,   297,   305,   220,   297,   305,    80,   259,   268,   309,
     310,   311,   292,    20,   263,   240,    80,    83,   121,   126,
     185,   246,   247,   251,   253,   254,   240,   160,   225,   430,
     430,    80,   435,   130,   172,   419,   161,   232,   233,   234,
     237,   299,   232,    80,    37,   447,   295,    80,    80,    80,
      80,   295,    80,   295,   295,    80,    80,    80,    80,    80,
      80,    80,    80,    80,   294,   294,   447,    25,    80,    80,
     295,    19,   376,    18,    17,    17,    17,    80,    80,    17,
      80,    80,    17,    80,    80,    80,   295,    80,   295,    80,
      13,   359,    80,    80,    80,    80,    17,    80,    80,    80,
     295,    80,    80,   295,   295,   295,    80,    17,    80,    80,
      17,    80,    80,    17,    80,    80,   447,    80,   295,    80,
      80,    80,    14,   399,    80,    80,    80,    80,    80,    80,
      80,    80,    80,    17,    80,    80,    17,    80,    80,   295,
      17,    80,    80,   295,    80,   295,    80,   295,    80,    25,
      80,    80,    80,    22,    22,   295,   399,    17,    80,    80,
      80,   295,   295,    80,   295,    80,    80,   295,    80,    80,
     295,    80,   295,    80,    80,   295,   295,   295,   295,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    80,    80,
      80,   399,   295,    80,    17,    80,    80,    17,    80,    80,
     295,   292,    30,   264,    79,   447,   160,   161,   280,   160,
     225,   248,   250,   272,    80,   225,    80,    80,   235,   238,
     239,   313,   290,    79,    79,    79,   295,    79,    79,    79,
     295,   295,   295,    24,   372,   295,   295,   295,   295,   295,
     295,   295,   295,   272,    16,   295,   295,   295,   295,   295,
     295,   295,   295,    79,   295,   295,    25,   295,   295,   295,
     295,   295,    79,   295,   295,   295,   295,   295,    25,   295,
     295,   295,   295,   295,   295,   295,   295,   295,   295,   295,
      25,   295,   295,   295,   272,    40,   265,   225,   245,   249,
     225,   233,    80,   239,   233,    80,    80,    80,    79,    80,
      80,    80,    34,   464,    79,   295,    27,    31,   375,   377,
      23,   367,    26,   379,   367,    43,   368,   368,   368,    79,
      79,   295,   368,   295,   295,   396,   396,    79,   368,   368,
     368,    80,    79,   295,   368,   368,    79,   368,   294,    80,
      79,    36,   403,    25,    25,    79,   295,   368,   294,   294,
     294,   295,    79,    79,   295,   295,   295,    79,   295,    79,
     368,   368,   272,    80,   225,   246,    79,   250,    79,   295,
      35,   465,    80,   295,   295,    32,   373,    28,   378,   295,
     368,   292,   368,   368,   295,    80,    80,    80,    80,    80,
      25,    80,    79,   295,   295,    79,    79,    80,    80,    80,
      80,    80,    80,    80,    80,    80,    80,    79,    80,   295,
      38,   295,   295,    80,    80,    80,    79,    79,    79,    80,
      80,    79,    79,    79,    80,    80,    80,    80,    80,    79,
      80,    80,   295,    44,   295,    33,   380,   295,    29,   464,
      80,   465,    80,    80,    80,   295,    80,    79,    80,    80,
      80,    80,    80,    80,    80,    80,    80,    80,   295,    39,
      39,    80,    80,    80,    80,    80,    80,    80,    80,    80,
      80,    80,   295,   295,    41,   374,   295,   465,    80,    80,
      80,    80,    80,   295,   295,    80,   295,   368,   375,    80,
      80,    80,    80,    80,    80,    45,   373,    80,    80,    80,
     295,   380,    80,   374,    80,   368,    80,    80
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   216,   217,   217,   217,   217,   218,   219,   219,   220,
     221,   221,   221,   221,   221,   221,   221,   222,   223,   224,
     225,   225,   225,   225,   226,   227,   228,   229,   230,   230,
     231,   231,   232,   233,   233,   233,   234,   234,   234,   234,
     234,   234,   234,   234,   234,   234,   234,   234,   234,   234,
     234,   234,   234,   234,   234,   234,   234,   234,   234,   234,
     234,   234,   234,   234,   234,   234,   234,   234,   234,   235,
     236,   236,   236,   237,   238,   238,   239,   239,   240,   241,
     241,   242,   242,   242,   242,   242,   242,   243,   244,   244,
     245,   245,   246,   246,   246,   246,   247,   248,   249,   249,
     250,   250,   251,   251,   252,   253,   253,   254,   255,   256,
     256,   256,   257,   257,   258,   258,   258,   259,   260,   261,
     262,   262,   263,   263,   264,   264,   265,   266,   266,   267,
     267,   267,   267,   267,   267,   267,   268,   269,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   288,   288,   288,
     289,   289,   289,   289,   290,   290,   290,   290,   291,   291,
     291,   291,   292,   292,   293,   293,   293,   293,   293,   293,
     293,   293,   293,   293,   293,   293,   293,   293,   293,   293,
     293,   293,   293,   293,   293,   294,   294,   295,   295,   295,
     295,   296,   296,   297,   297,   298,   298,   299,   299,   300,
     300,   300,   300,   300,   300,   300,   300,   300,   300,   300,
     301,   302,   303,   303,   304,   305,   306,   306,   307,   308,
     308,   309,   310,   310,   310,   311,   312,   313,   314,   314,
     314,   314,   314,   314,   314,   314,   314,   314,   314,   314,
     314,   314,   314,   314,   314,   314,   314,   315,   315,   315,
     315,   315,   315,   315,   315,   315,   316,   316,   316,   316,
     316,   316,   316,   316,   316,   316,   316,   316,   316,   316,
     316,   317,   318,   319,   320,   321,   322,   323,   324,   325,
     326,   327,   328,   329,   330,   331,   332,   333,   334,   335,
     336,   337,   338,   339,   340,   341,   342,   343,   344,   345,
     346,   347,   348,   349,   350,   351,   351,   351,   352,   353,
     354,   355,   355,   355,   355,   355,   355,   355,   355,   356,
     357,   358,   359,   359,   360,   361,   362,   363,   363,   363,
     364,   365,   365,   365,   365,   365,   365,   365,   365,   365,
     365,   365,   365,   365,   365,   365,   365,   365,   365,   365,
     365,   365,   365,   366,   367,   367,   368,   368,   369,   370,
     371,   371,   371,   371,   371,   371,   371,   371,   371,   371,
     371,   371,   371,   371,   371,   372,   372,   373,   373,   374,
     374,   375,   375,   376,   376,   377,   377,   378,   378,   379,
     379,   380,   380,   381,   381,   382,   383,   383,   383,   384,
     384,   384,   385,   385,   385,   386,   386,   386,   387,   387,
     387,   388,   388,   388,   389,   389,   389,   390,   390,   390,
     391,   391,   391,   392,   392,   392,   393,   393,   393,   394,
     394,   394,   395,   395,   395,   396,   396,   396,   397,   398,
     399,   399,   400,   401,   402,   403,   403,   404,   405,   406,
     407,   408,   409,   410,   411,   412,   413,   414,   415,   416,
     417,   418,   419,   419,   420,   421,   422,   422,   423,   423,
     423,   423,   423,   423,   423,   423,   424,   424,   425,   425,
     426,   427,   427,   428,   428,   429,   430,   430,   430,   430,
     430,   431,   432,   432,   433,   434,   434,   435,   435,   436,
     436,   436,   436,   436,   436,   436,   437,   438,   439,   440,
     441,   442,   443,   444,   444,   445,   446,   447,   447,   448,
     448,   449,   450,   450,   451,   452,   452,   453,   454,   454,
     454,   454,   454,   454,   455,   455,   455,   455,   455,   455,
     455,   456,   457,   458,   459,   460,   461,   462,   463,   463,
     463,   463,   463,   463,   463,   463,   463,   463,   464,   464,
     465,   465,   466,   467,   468,   469,   470,   471,   472,   473,
     474,   475
  };

  const signed char
  ParserGen::yyr2_[] =
  {
       0,     2,     2,     2,     2,     2,     3,     0,     4,     1,
       1,     1,     1,     1,     1,     1,     1,     5,     3,     7,
       1,     1,     1,     1,     2,     2,     2,     4,     0,     2,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     1,     2,     2,     2,     3,     0,
       2,     1,     1,     1,     1,     1,     1,     2,     1,     3,
       0,     2,     1,     1,     1,     1,     2,     3,     0,     2,
       1,     1,     2,     2,     2,     2,     5,     5,     5,     1,
       1,     1,     0,     2,     1,     1,     1,     1,     2,     7,
       0,     2,     0,     2,     0,     2,     2,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     0,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       4,     5,     4,     4,     3,     3,     1,     1,     3,     0,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     4,     4,     4,     7,     4,     4,     4,     7,
       4,     7,     8,     7,     7,     7,     7,     7,     4,     7,
       7,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     4,     1,     1,     1,     4,     4,
       6,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       4,     6,     0,     2,    10,     4,     4,     9,     4,     4,
       4,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     6,     0,     2,     0,     2,    11,    10,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     0,     2,     0,     2,     0,
       2,     0,     2,     0,     2,     0,     2,     0,     2,     0,
       2,     0,     2,    14,    16,     9,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     0,     1,     2,     8,     8,
       0,     2,     8,     8,     8,     0,     2,     7,     4,     4,
       4,    11,    11,     7,     4,     4,     7,     8,     8,     8,
       4,     4,     1,     1,     4,     3,     0,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       3,     0,     2,     2,     2,     1,     1,     1,     1,     1,
       1,     4,     4,     7,     3,     1,     2,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     6,     6,     4,     8,
       8,     4,     8,     1,     1,     6,     6,     1,     1,     1,
       1,     3,     0,     2,     3,     0,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     4,     4,     4,     4,     4,     4,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     2,
       0,     2,    11,     4,     4,     4,     4,     4,     4,     4,
       4,     4
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const ParserGen::yytname_[] =
  {
  "\"EOF\"", "error", "\"invalid token\"", "ABS", "ACOS", "ACOSH", "ADD",
  "\"allElementsTrue\"", "AND", "\"anyElementTrue\"",
  "\"$caseSensitive argument\"", "ARRAY_ELEM_AT", "ARRAY_TO_OBJECT",
  "\"as argument\"", "\"chars argument\"", "\"coll argument\"",
  "\"cond argument\"", "\"date argument\"", "\"dateString argument\"",
  "\"day argument\"", "\"$diacriticSensitive argument\"", "\"filter\"",
  "\"find argument\"", "\"format argument\"", "\"hour argument\"",
  "\"input argument\"", "\"ISO 8601 argument\"",
  "\"ISO day of week argument\"", "\"ISO week argument\"",
  "\"ISO week year argument\"", "\"$language argument\"",
  "\"millisecond argument\"", "\"minute argument\"", "\"month argument\"",
  "\"onError argument\"", "\"onNull argument\"", "\"options argument\"",
  "\"pipeline argument\"", "\"regex argument\"",
  "\"replacement argument\"", "\"$search argument\"",
  "\"second argument\"", "\"size argument\"", "\"timezone argument\"",
  "\"to argument\"", "\"year argument\"", "ASIN", "ASINH", "ATAN", "ATAN2",
  "ATANH", "\"false\"", "\"true\"", "CEIL", "CMP", "COMMENT", "CONCAT",
  "CONCAT_ARRAYS", "CONST_EXPR", "CONVERT", "COS", "COSH",
  "COSINE_DISTANCE", "DATE_FROM_PARTS", "DATE_FROM_STRING",
  "DATE_TO_PARTS", "DATE_TO_STRING", "DAY_OF_MONTH", "DAY_OF_WEEK",
  "DAY_OF_YEAR", "\"-1 (decimal)\"", "\"1 (decimal)\"",
  "\"zero (decimal)\"", "DEGREES_TO_RADIANS", "DIVIDE", "\"-1 (double)\"",
  "\"1 (double)\"", "\"zero (double)\"", "\"elemMatch operator\"",
  "\"end of array\"", "\"end of object\"", "EQ", "EUCLIDEAN_DISTANCE",
  "EXISTS", "EXPONENT", "EXPR", "FILTER", "FIRST", "FLOOR",
  "\"geoNearDistance\"", "\"geoNearPoint\"", "GT", "GTE", "HOUR", "ID",
  "IN_", "\"indexKey\"", "INDEX_OF_ARRAY", "INDEX_OF_BYTES", "INDEX_OF_CP",
  "INNERPRODUCT_DISTANCE", "\"-1 (int)\"", "\"1 (int)\"", "\"zero (int)\"",
  "IS_ARRAY", "ISO_DAY_OF_WEEK", "ISO_WEEK", "ISO_WEEK_YEAR", "LITERAL",
  "LN", "LOG", "LOGTEN", "\"-1 (long)\"", "\"1 (long)\"",
  "\"zero (long)\"", "LT", "LTE", "LTRIM", "META", "MILLISECOND", "MINUTE",
  "MOD", "MONTH", "MULTIPLY", "NE", "NOR", "NOT", "OR", "POW",
  "RADIANS_TO_DEGREES", "\"randVal\"", "\"recordId\"", "REGEX_FIND",
  "REGEX_FIND_ALL", "REGEX_MATCH", "REPLACE_ALL", "REPLACE_ONE", "ROUND",
  "RTRIM", "\"searchHighlights\"", "\"searchScore\"", "SECOND",
  "\"setDifference\"", "\"setEquals\"", "\"setIntersection\"",
  "\"setIsSubset\"", "\"setUnion\"", "SIN", "SINH", "\"slice\"",
  "\"sortKey\"", "SPLIT", "SQRT", "STAGE_INHIBIT_OPTIMIZATION",
  "STAGE_LIMIT", "STAGE_MATCH", "STAGE_PROJECT", "STAGE_SAMPLE",
  "STAGE_SKIP", "STAGE_UNION_WITH", "\"array\"", "\"object\"",
  "STR_CASE_CMP", "STR_LEN_BYTES", "STR_LEN_CP", "SUBSTR", "SUBSTR_BYTES",
  "SUBSTR_CP", "SUBTRACT", "TAN", "TANH", "TEXT", "\"textScore\"",
  "TO_BOOL", "TO_DATE", "TO_DECIMAL", "TO_DOUBLE", "TO_INT", "TO_LONG",
  "TO_LOWER", "TO_OBJECT_ID", "TO_STRING", "TO_UPPER", "TRIM", "TRUNC",
  "TYPE", "WEEK", "WHERE", "YEAR", "\"fieldname\"",
  "\"fieldname containing dotted path\"", "\"$-prefixed fieldname\"",
  "\"string\"", "\"$-prefixed string\"", "\"$$-prefixed string\"",
  "\"BinData\"", "\"undefined\"", "\"ObjectID\"", "\"Date\"", "\"null\"",
  "\"regex\"", "\"dbPointer\"", "\"Code\"", "\"Symbol\"", "\"CodeWScope\"",
  "\"arbitrary integer\"", "\"arbitrary long\"", "\"arbitrary double\"",
  "\"arbitrary decimal\"", "\"Timestamp\"", "\"minKey\"", "\"maxKey\"",
  "START_PIPELINE", "START_MATCH", "START_PROJECT", "START_SORT",
  "$accept", "start", "pipeline", "stageList", "START_ORDERED_OBJECT",
  "stage", "sample", "inhibitOptimization", "unionWith", "num", "skip",
  "limit", "matchStage", "project", "aggregationProjectFields",
  "aggregationProjectField", "topLevelAggregationProjection",
  "aggregationProjection", "projectionCommon",
  "aggregationProjectionFieldname", "projectionFieldname",
  "aggregationProjectionObject", "aggregationProjectionObjectFields",
  "aggregationProjectionObjectField", "matchExpression", "predicates",
  "predicate", "fieldPredicate", "predValue", "compoundMatchExprs",
  "operatorExpression", "existsExpr", "typeArray", "typeValues",
  "typeValue", "typeExpr", "commentExpr", "notExpr", "matchMod",
  "logicalExpr", "logicalExprField", "additionalExprs", "predFieldname",
  "invariableUserFieldname", "matchExpr", "matchText",
  "textArgCaseSensitive", "textArgDiacriticSensitive", "textArgLanguage",
  "textArgSearch", "matchWhere", "stageAsUserFieldname",
  "argAsUserFieldname", "argAsProjectionPath", "arg",
  "aggExprAsUserFieldname", "string", "aggregationFieldPath", "variable",
  "binary", "undefined", "objectId", "date", "null", "regex", "dbPointer",
  "javascript", "symbol", "javascriptWScope", "timestamp", "minKey",
  "maxKey", "int", "long", "double", "decimal", "bool", "simpleValue",
  "expressions", "expression", "nonArrayExpression",
  "nonArrayNonObjExpression", "nonArrayCompoundExpression",
  "aggregationOperator", "aggregationOperatorWithoutSlice",
  "exprFixedTwoArg", "exprFixedThreeArg", "slice", "expressionArray",
  "expressionSingletonArray", "singleArgExpression", "expressionObject",
  "expressionFields", "expressionField", "expressionFieldname",
  "idAsUserFieldname", "elemMatchAsUserFieldname", "idAsProjectionPath",
  "maths", "meta", "trig", "add", "atan2", "abs", "ceil", "divide",
  "exponent", "floor", "ln", "log", "logten", "mod", "multiply",
  "cosineDistance", "innerProductDistance", "euclideanDistance", "pow",
  "round", "sqrt", "subtract", "trunc", "sin", "cos", "tan", "sinh",
  "cosh", "tanh", "asin", "acos", "atan", "asinh", "acosh", "atanh",
  "degreesToRadians", "radiansToDegrees", "boolExprs", "and", "or", "not",
  "arrayExps", "arrayElemAt", "arrayToObject", "concatArrays", "asArg",
  "filter", "first", "in", "indexOfArray", "isArray", "stringExps",
  "concat", "formatArg", "timezoneArg", "dateFromString", "dateToString",
  "dateExps", "hourArg", "minuteArg", "secondArg", "millisecondArg",
  "dayArg", "isoDayOfWeekArg", "isoWeekArg", "iso8601Arg", "monthArg",
  "dateFromParts", "dateToParts", "dayOfMonth", "dayOfWeek",
  "isoDayOfWeek", "dayOfYear", "hour", "month", "week", "isoWeek",
  "isoWeekYear", "year", "second", "millisecond", "minute",
  "exprZeroToTwo", "indexOfBytes", "indexOfCP", "charsArg", "ltrim",
  "rtrim", "trim", "optionsArg", "regexArgs", "regexFind", "regexFindAll",
  "regexMatch", "replaceOne", "replaceAll", "split", "strLenBytes",
  "strLenCP", "strcasecmp", "substr", "substrBytes", "substrCP", "toLower",
  "toUpper", "metaSortKeyword", "metaSort", "sortSpecs", "specList",
  "oneOrNegOne", "sortFieldname", "sortSpec", "findProject",
  "findProjectFields", "findProjectField", "topLevelFindProjection",
  "findProjection", "elemMatch", "findProjectionSlice",
  "findProjectionObject", "findProjectionObjectFields",
  "findProjectionObjectField", "setExpression", "allElementsTrue",
  "anyElementTrue", "setDifference", "setEquals", "setIntersection",
  "setIsSubset", "setUnion", "literalEscapes", "const", "literal", "value",
  "compoundValue", "valueArray", "values", "valueObject", "valueFields",
  "valueField", "valueFieldname", "compExprs", "cmp", "eq", "gt", "gte",
  "lt", "lte", "ne", "typeExpression", "onErrorArg", "onNullArg",
  "convert", "toBool", "toDate", "toDecimal", "toDouble", "toInt",
  "toLong", "toObjectId", "toString", "type", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  ParserGen::yyrline_[] =
  {
       0,   420,   420,   423,   426,   429,   436,   442,   443,   451,
     454,   454,   454,   454,   454,   454,   454,   457,   467,   473,
     483,   483,   483,   483,   487,   492,   497,   503,   522,   525,
     532,   535,   541,   555,   556,   557,   561,   562,   563,   564,
     565,   566,   567,   568,   569,   570,   571,   572,   575,   578,
     581,   584,   587,   590,   593,   596,   599,   602,   605,   608,
     611,   614,   617,   620,   623,   626,   627,   628,   629,   634,
     643,   654,   655,   670,   677,   681,   689,   692,   698,   704,
     707,   714,   715,   718,   719,   720,   721,   724,   733,   734,
     740,   743,   751,   751,   751,   751,   755,   761,   767,   768,
     775,   775,   779,   788,   798,   804,   809,   818,   828,   836,
     837,   838,   841,   844,   851,   851,   851,   854,   860,   866,
     885,   888,   893,   896,   901,   904,   909,   915,   916,   922,
     925,   928,   931,   934,   937,   940,   946,   952,   968,   971,
     974,   977,   980,   983,   986,   989,   992,   995,   998,  1001,
    1004,  1007,  1010,  1013,  1016,  1019,  1022,  1025,  1028,  1031,
    1034,  1037,  1040,  1043,  1046,  1049,  1052,  1055,  1058,  1061,
    1064,  1072,  1075,  1078,  1081,  1084,  1087,  1090,  1093,  1096,
    1099,  1102,  1105,  1108,  1111,  1114,  1117,  1120,  1123,  1126,
    1129,  1132,  1135,  1138,  1141,  1144,  1147,  1150,  1153,  1156,
    1159,  1162,  1165,  1168,  1171,  1174,  1177,  1180,  1183,  1186,
    1189,  1192,  1195,  1198,  1201,  1204,  1207,  1210,  1213,  1216,
    1219,  1222,  1225,  1228,  1231,  1234,  1237,  1240,  1243,  1246,
    1249,  1252,  1255,  1258,  1261,  1264,  1267,  1270,  1273,  1276,
    1279,  1282,  1285,  1288,  1291,  1294,  1297,  1300,  1303,  1306,
    1309,  1312,  1315,  1318,  1321,  1324,  1327,  1330,  1333,  1336,
    1339,  1342,  1345,  1348,  1351,  1354,  1357,  1360,  1363,  1366,
    1369,  1372,  1375,  1378,  1381,  1384,  1387,  1390,  1393,  1396,
    1399,  1406,  1411,  1414,  1417,  1420,  1423,  1426,  1429,  1432,
    1435,  1441,  1455,  1469,  1475,  1481,  1487,  1493,  1499,  1505,
    1511,  1517,  1523,  1529,  1535,  1541,  1547,  1550,  1553,  1556,
    1562,  1565,  1568,  1571,  1577,  1580,  1583,  1586,  1592,  1595,
    1598,  1601,  1607,  1610,  1616,  1617,  1618,  1619,  1620,  1621,
    1622,  1623,  1624,  1625,  1626,  1627,  1628,  1629,  1630,  1631,
    1632,  1633,  1634,  1635,  1636,  1643,  1644,  1651,  1651,  1651,
    1651,  1655,  1655,  1659,  1659,  1663,  1663,  1667,  1667,  1671,
    1671,  1671,  1671,  1671,  1671,  1671,  1672,  1672,  1672,  1672,
    1677,  1684,  1690,  1694,  1703,  1710,  1715,  1715,  1720,  1726,
    1729,  1736,  1743,  1743,  1743,  1747,  1753,  1759,  1765,  1765,
    1765,  1765,  1765,  1765,  1765,  1765,  1765,  1765,  1765,  1765,
    1765,  1766,  1766,  1766,  1766,  1766,  1766,  1770,  1773,  1776,
    1779,  1782,  1785,  1788,  1791,  1794,  1799,  1799,  1799,  1799,
    1799,  1799,  1799,  1799,  1799,  1799,  1799,  1799,  1799,  1800,
    1800,  1804,  1811,  1817,  1822,  1827,  1833,  1838,  1843,  1848,
    1854,  1859,  1865,  1874,  1880,  1886,  1892,  1898,  1904,  1909,
    1915,  1921,  1926,  1931,  1936,  1941,  1946,  1951,  1956,  1961,
    1966,  1971,  1976,  1981,  1986,  1992,  1992,  1992,  1996,  2003,
    2010,  2017,  2017,  2017,  2017,  2017,  2017,  2017,  2017,  2021,
    2028,  2034,  2041,  2044,  2050,  2057,  2063,  2070,  2075,  2079,
    2086,  2092,  2092,  2092,  2092,  2092,  2092,  2092,  2093,  2093,
    2093,  2093,  2093,  2093,  2093,  2093,  2094,  2094,  2094,  2094,
    2094,  2094,  2094,  2098,  2105,  2108,  2114,  2117,  2124,  2133,
    2142,  2142,  2142,  2142,  2142,  2142,  2142,  2142,  2142,  2143,
    2143,  2143,  2143,  2143,  2143,  2147,  2150,  2156,  2159,  2165,
    2168,  2174,  2177,  2183,  2186,  2192,  2195,  2201,  2204,  2210,
    2213,  2219,  2222,  2228,  2234,  2243,  2251,  2254,  2258,  2264,
    2268,  2272,  2278,  2282,  2286,  2292,  2296,  2300,  2306,  2310,
    2314,  2320,  2324,  2328,  2334,  2338,  2342,  2348,  2352,  2356,
    2362,  2366,  2370,  2376,  2380,  2384,  2390,  2394,  2398,  2404,
    2408,  2412,  2418,  2422,  2426,  2432,  2435,  2438,  2444,  2455,
    2466,  2469,  2475,  2483,  2491,  2499,  2502,  2507,  2516,  2522,
    2528,  2534,  2544,  2554,  2561,  2568,  2575,  2583,  2591,  2599,
    2607,  2613,  2619,  2622,  2628,  2634,  2639,  2642,  2649,  2652,
    2655,  2658,  2661,  2664,  2667,  2670,  2675,  2677,  2687,  2689,
    2695,  2714,  2717,  2724,  2727,  2733,  2747,  2748,  2749,  2750,
    2751,  2755,  2761,  2764,  2772,  2779,  2783,  2791,  2794,  2800,
    2800,  2800,  2800,  2800,  2800,  2801,  2805,  2811,  2817,  2824,
    2835,  2846,  2853,  2864,  2864,  2868,  2875,  2882,  2882,  2886,
    2886,  2890,  2896,  2897,  2904,  2910,  2913,  2920,  2927,  2928,
    2929,  2930,  2931,  2932,  2935,  2935,  2935,  2935,  2935,  2935,
    2935,  2937,  2942,  2947,  2952,  2957,  2962,  2967,  2973,  2974,
    2975,  2976,  2977,  2978,  2979,  2980,  2981,  2982,  2987,  2990,
    2997,  3000,  3006,  3016,  3021,  3026,  3031,  3036,  3041,  3046,
    3051,  3056
  };

  void
  ParserGen::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  ParserGen::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG


#line 57 "/opt/dds/src/mongo/db/cst/grammar.yy"
} // mongo
#line 10308 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

#line 3060 "/opt/dds/src/mongo/db/cst/grammar.yy"

