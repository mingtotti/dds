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
      case symbol_kind::S_normalizeVector: // normalizeVector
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
      case symbol_kind::S_normalizeVector: // normalizeVector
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
      case symbol_kind::S_normalizeVector: // normalizeVector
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
      case symbol_kind::S_normalizeVector: // normalizeVector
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
      case symbol_kind::S_normalizeVector: // normalizeVector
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
#line 421 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2313 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 424 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2321 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2329 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 430 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2337 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 437 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2345 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 443 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 2351 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 444 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2365 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2377 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2389 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 15: // stage: project
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2401 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 458 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 468 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2427 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 474 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2440 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 20: // num: int
#line 484 "/opt/dds/src/mongo/db/cst/grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 21: // num: long
#line 484 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2452 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 22: // num: double
#line 484 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2458 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 484 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2464 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 488 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 493 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2480 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 498 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2488 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 504 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 523 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2517 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 526 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 533 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2534 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 536 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2542 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 542 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2558 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 556 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2564 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 557 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2570 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 558 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2576 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 562 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 563 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2588 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 564 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2594 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 565 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2600 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 566 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 567 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2612 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 568 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2618 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 569 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2624 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 570 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 571 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2636 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 572 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2642 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 573 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2650 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 576 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2658 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 579 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2666 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 582 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2674 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 585 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2682 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 588 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2690 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 591 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2698 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 594 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2706 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 597 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2714 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 600 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2722 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 603 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2730 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 606 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2738 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 609 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2746 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 612 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2754 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 615 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2762 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 618 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2770 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 621 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2778 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 624 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2786 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2792 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2798 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2804 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2810 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 635 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2820 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 644 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2836 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 655 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2842 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 656 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2858 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2866 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 678 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2875 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 682 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2884 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 690 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2892 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 693 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2900 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 699 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2908 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 705 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2916 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 708 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2925 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 715 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2931 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 716 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2937 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 719 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 720 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2949 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 721 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2955 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 722 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2961 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 725 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2969 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 734 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2975 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 735 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2983 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 741 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 744 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 3000 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 752 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3006 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 752 "/opt/dds/src/mongo/db/cst/grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3012 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 752 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3018 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 752 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3024 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 756 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3032 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 768 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 3046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 776 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3061 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 776 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3067 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3081 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 789 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3093 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 799 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3101 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 805 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3109 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 810 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3120 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 819 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3131 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 837 "/opt/dds/src/mongo/db/cst/grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3147 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 838 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3153 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 839 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3159 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 842 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 845 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3176 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 852 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3182 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 852 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3188 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 852 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3194 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 855 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3202 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 861 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3210 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 873 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3226 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 886 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3234 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 889 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3242 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 894 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3250 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 897 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3258 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 902 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3266 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 905 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3274 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 910 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3282 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 916 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3288 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 917 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3294 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 923 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3302 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3310 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 929 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3318 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 932 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3326 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3334 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 938 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 941 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3350 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 947 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3358 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 953 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 969 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3381 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 972 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3389 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 975 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 978 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3405 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 981 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3413 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 984 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3421 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 987 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 993 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3445 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 996 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3453 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 999 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3461 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 1002 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3469 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1005 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3477 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1008 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1011 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3493 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1014 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3501 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1017 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1020 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3517 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1023 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3525 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3533 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1029 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3541 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1032 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3549 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1035 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3557 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1038 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1041 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3573 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1044 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3581 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1047 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3589 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3597 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1053 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3605 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1056 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3613 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1059 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1062 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3629 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1065 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3637 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1073 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3645 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1076 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3653 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1079 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3661 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1085 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1088 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3685 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1091 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1094 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3701 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1097 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3709 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1100 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3717 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1103 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3725 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1106 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3733 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1109 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1112 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3749 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1115 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3757 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1118 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3765 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1121 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3773 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1124 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3781 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1127 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3789 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1130 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3797 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1133 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3805 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1136 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3813 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1139 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3821 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1142 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3829 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1145 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3837 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1148 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3845 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1151 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3853 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1154 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3861 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1157 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1160 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1163 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1166 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3893 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1169 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3901 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1172 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3909 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1175 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3917 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1178 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3925 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1181 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1184 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3941 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1187 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3949 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1190 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3957 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1193 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3965 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1196 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3973 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1199 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 3981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1202 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 3989 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1205 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 3997 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1208 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 4005 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1211 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 4013 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1214 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4021 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1217 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4029 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1220 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1223 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4045 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1226 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4053 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1229 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4061 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1232 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4069 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1235 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4077 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1238 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4085 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1241 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4093 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1244 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4101 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1247 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4109 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1250 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4117 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1253 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4125 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1256 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4133 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1259 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1262 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4149 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1265 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4157 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1268 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4165 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1271 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4173 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1274 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4181 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1277 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1280 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1283 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4205 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1286 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4213 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1289 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1292 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4229 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1295 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4237 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1298 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1301 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4253 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1304 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4261 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1307 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4269 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1310 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1313 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4285 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1316 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4293 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1319 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4301 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1322 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4309 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1325 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4317 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1328 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4325 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1331 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4333 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1334 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4341 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1337 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4349 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1340 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4357 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1343 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4365 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1346 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1349 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4381 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1352 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4389 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1355 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1358 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4405 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1361 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4413 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1364 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4421 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1367 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1370 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1373 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4445 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1376 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4453 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1379 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4461 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1382 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4469 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1385 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4477 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1388 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1391 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4493 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1394 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4501 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 279: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE
#line 1397 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistance"};
    }
#line 4509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 280: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE
#line 1400 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistance"};
    }
#line 4517 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 281: // aggExprAsUserFieldname: NORMALIZE_VECTOR
#line 1403 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$normalizeVector"};
    }
#line 4525 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 282: // string: "string"
#line 1410 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4533 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 283: // string: "geoNearDistance"
#line 1415 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4541 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 284: // string: "geoNearPoint"
#line 1418 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4549 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 285: // string: "indexKey"
#line 1421 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4557 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 286: // string: "randVal"
#line 1424 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 287: // string: "recordId"
#line 1427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4573 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 288: // string: "searchHighlights"
#line 1430 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4581 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 289: // string: "searchScore"
#line 1433 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4589 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 290: // string: "sortKey"
#line 1436 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4597 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 291: // string: "textScore"
#line 1439 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4605 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 292: // aggregationFieldPath: "$-prefixed string"
#line 1445 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 293: // variable: "$$-prefixed string"
#line 1459 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4637 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 294: // binary: "BinData"
#line 1473 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4645 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 295: // undefined: "undefined"
#line 1479 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4653 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 296: // objectId: "ObjectID"
#line 1485 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4661 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 297: // date: "Date"
#line 1491 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4669 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 298: // null: "null"
#line 1497 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 299: // regex: "regex"
#line 1503 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4685 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 300: // dbPointer: "dbPointer"
#line 1509 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 301: // javascript: "Code"
#line 1515 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4701 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 302: // symbol: "Symbol"
#line 1521 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4709 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 303: // javascriptWScope: "CodeWScope"
#line 1527 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4717 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 304: // timestamp: "Timestamp"
#line 1533 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4725 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 305: // minKey: "minKey"
#line 1539 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4733 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 306: // maxKey: "maxKey"
#line 1545 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 307: // int: "arbitrary integer"
#line 1551 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4749 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 308: // int: "zero (int)"
#line 1554 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4757 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 309: // int: "1 (int)"
#line 1557 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4765 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 310: // int: "-1 (int)"
#line 1560 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4773 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 311: // long: "arbitrary long"
#line 1566 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4781 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 312: // long: "zero (long)"
#line 1569 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4789 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 313: // long: "1 (long)"
#line 1572 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4797 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 314: // long: "-1 (long)"
#line 1575 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4805 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 315: // double: "arbitrary double"
#line 1581 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4813 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 316: // double: "zero (double)"
#line 1584 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4821 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 317: // double: "1 (double)"
#line 1587 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4829 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 318: // double: "-1 (double)"
#line 1590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4837 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 319: // decimal: "arbitrary decimal"
#line 1596 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4845 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 320: // decimal: "zero (decimal)"
#line 1599 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4853 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 321: // decimal: "1 (decimal)"
#line 1602 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4861 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 322: // decimal: "-1 (decimal)"
#line 1605 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 323: // bool: "true"
#line 1611 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 324: // bool: "false"
#line 1614 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 325: // simpleValue: string
#line 1620 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 326: // simpleValue: aggregationFieldPath
#line 1621 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4897 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 327: // simpleValue: variable
#line 1622 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 328: // simpleValue: binary
#line 1623 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4909 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 329: // simpleValue: undefined
#line 1624 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 330: // simpleValue: objectId
#line 1625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4921 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 331: // simpleValue: date
#line 1626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 332: // simpleValue: null
#line 1627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 333: // simpleValue: regex
#line 1628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4939 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 334: // simpleValue: dbPointer
#line 1629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4945 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 335: // simpleValue: javascript
#line 1630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4951 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 336: // simpleValue: symbol
#line 1631 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4957 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 337: // simpleValue: javascriptWScope
#line 1632 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4963 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 338: // simpleValue: int
#line 1633 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4969 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 339: // simpleValue: long
#line 1634 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4975 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 340: // simpleValue: double
#line 1635 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 341: // simpleValue: decimal
#line 1636 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4987 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 342: // simpleValue: bool
#line 1637 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4993 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 343: // simpleValue: timestamp
#line 1638 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 344: // simpleValue: minKey
#line 1639 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5005 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 345: // simpleValue: maxKey
#line 1640 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5011 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 346: // expressions: %empty
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 5017 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 347: // expressions: expressions expression
#line 1648 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 5026 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 348: // expression: simpleValue
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5032 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 349: // expression: expressionObject
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5038 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 350: // expression: expressionArray
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5044 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 351: // expression: aggregationOperator
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5050 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 352: // nonArrayExpression: simpleValue
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5056 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 353: // nonArrayExpression: nonArrayCompoundExpression
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5062 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 354: // nonArrayNonObjExpression: simpleValue
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5068 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 355: // nonArrayNonObjExpression: aggregationOperator
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5074 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 356: // nonArrayCompoundExpression: expressionObject
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5080 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 357: // nonArrayCompoundExpression: aggregationOperator
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5086 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 358: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5092 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 359: // aggregationOperator: slice
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5098 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 360: // aggregationOperatorWithoutSlice: maths
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5104 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 361: // aggregationOperatorWithoutSlice: boolExprs
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5110 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 362: // aggregationOperatorWithoutSlice: literalEscapes
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5116 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 363: // aggregationOperatorWithoutSlice: compExprs
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5122 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: typeExpression
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5128 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: stringExps
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5134 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: setExpression
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5140 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: trig
#line 1676 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5146 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 368: // aggregationOperatorWithoutSlice: meta
#line 1676 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5152 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 369: // aggregationOperatorWithoutSlice: dateExps
#line 1676 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5158 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 370: // aggregationOperatorWithoutSlice: arrayExps
#line 1676 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5164 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 371: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1681 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5172 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 372: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1688 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5180 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 373: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1694 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 374: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1698 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5198 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 375: // expressionArray: "array" expressions "end of array"
#line 1707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5206 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 376: // expressionSingletonArray: "array" expression "end of array"
#line 1714 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5214 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 377: // singleArgExpression: nonArrayExpression
#line 1719 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5220 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 378: // singleArgExpression: expressionSingletonArray
#line 1719 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5226 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 379: // expressionObject: "object" expressionFields "end of object"
#line 1724 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5234 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 380: // expressionFields: %empty
#line 1730 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5242 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 381: // expressionFields: expressionFields expressionField
#line 1733 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 382: // expressionField: expressionFieldname expression
#line 1740 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 383: // expressionFieldname: invariableUserFieldname
#line 1747 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5265 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 384: // expressionFieldname: argAsUserFieldname
#line 1747 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5271 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 385: // expressionFieldname: idAsUserFieldname
#line 1747 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 386: // idAsUserFieldname: ID
#line 1751 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5285 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 387: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5293 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 388: // idAsProjectionPath: ID
#line 1763 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5301 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 389: // maths: add
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5307 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 390: // maths: abs
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5313 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 391: // maths: ceil
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 392: // maths: divide
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5325 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 393: // maths: exponent
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5331 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 394: // maths: floor
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5337 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 395: // maths: ln
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5343 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 396: // maths: log
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5349 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 397: // maths: logten
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 398: // maths: mod
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5361 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 399: // maths: multiply
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 400: // maths: pow
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 401: // maths: round
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 402: // maths: sqrt
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5385 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 403: // maths: subtract
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 404: // maths: trunc
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 405: // maths: cosineDistance
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 406: // maths: innerProductDistance
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5409 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 407: // maths: euclideanDistance
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 408: // maths: normalizeVector
#line 1770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5421 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 409: // meta: "object" META "geoNearDistance" "end of object"
#line 1774 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 410: // meta: "object" META "geoNearPoint" "end of object"
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 411: // meta: "object" META "indexKey" "end of object"
#line 1780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5445 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 412: // meta: "object" META "randVal" "end of object"
#line 1783 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5453 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 413: // meta: "object" META "recordId" "end of object"
#line 1786 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5461 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 414: // meta: "object" META "searchHighlights" "end of object"
#line 1789 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5469 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 415: // meta: "object" META "searchScore" "end of object"
#line 1792 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5477 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 416: // meta: "object" META "sortKey" "end of object"
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 417: // meta: "object" META "textScore" "end of object"
#line 1798 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5493 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 418: // trig: sin
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 419: // trig: cos
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5505 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 420: // trig: tan
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 421: // trig: sinh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5517 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 422: // trig: cosh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 423: // trig: tanh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5529 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 424: // trig: asin
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5535 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 425: // trig: acos
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5541 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 426: // trig: atan
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5547 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 427: // trig: atan2
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5553 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 428: // trig: asinh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5559 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 429: // trig: acosh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 430: // trig: atanh
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 431: // trig: degreesToRadians
#line 1804 "/opt/dds/src/mongo/db/cst/grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5577 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 432: // trig: radiansToDegrees
#line 1804 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 433: // add: "object" ADD expressionArray "end of object"
#line 1808 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 434: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1815 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5601 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 435: // abs: "object" ABS singleArgExpression "end of object"
#line 1821 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5609 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 436: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1826 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5617 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 437: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1831 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5626 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 438: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1837 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5634 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 439: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1842 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5642 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 440: // ln: "object" LN singleArgExpression "end of object"
#line 1847 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5650 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 441: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1852 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 442: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1858 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 443: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1863 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5676 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 444: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1869 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5688 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 445: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1878 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5697 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 446: // innerProductDistance: "object" INNERPRODUCT_DISTANCE "array" expression expression "end of array" "end of object"
#line 1884 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5706 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 447: // euclideanDistance: "object" EUCLIDEAN_DISTANCE "array" expression expression "end of array" "end of object"
#line 1890 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5715 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 448: // normalizeVector: "object" NORMALIZE_VECTOR singleArgExpression "end of object"
#line 1896 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::normalizeVector, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5723 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 449: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1901 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5732 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 450: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1907 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 451: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1913 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5749 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 452: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1918 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5758 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 453: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1924 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5767 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 454: // sin: "object" SIN singleArgExpression "end of object"
#line 1930 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5775 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 455: // cos: "object" COS singleArgExpression "end of object"
#line 1935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5783 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 456: // tan: "object" TAN singleArgExpression "end of object"
#line 1940 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5791 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 457: // sinh: "object" SINH singleArgExpression "end of object"
#line 1945 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5799 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 458: // cosh: "object" COSH singleArgExpression "end of object"
#line 1950 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5807 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 459: // tanh: "object" TANH singleArgExpression "end of object"
#line 1955 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 460: // asin: "object" ASIN singleArgExpression "end of object"
#line 1960 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 461: // acos: "object" ACOS singleArgExpression "end of object"
#line 1965 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 462: // atan: "object" ATAN singleArgExpression "end of object"
#line 1970 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 463: // asinh: "object" ASINH singleArgExpression "end of object"
#line 1975 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 464: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 1980 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 465: // atanh: "object" ATANH singleArgExpression "end of object"
#line 1985 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 466: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 1990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 467: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 1995 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 468: // boolExprs: and
#line 2001 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 469: // boolExprs: or
#line 2001 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 470: // boolExprs: not
#line 2001 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5897 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 471: // and: "object" AND expressionArray "end of object"
#line 2005 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 472: // or: "object" OR expressionArray "end of object"
#line 2012 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 473: // not: "object" NOT "array" expression "end of array" "end of object"
#line 2019 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5924 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 474: // arrayExps: arrayElemAt
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5930 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 475: // arrayExps: arrayToObject
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5936 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 476: // arrayExps: concatArrays
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5942 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 477: // arrayExps: filter
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5948 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 478: // arrayExps: first
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 479: // arrayExps: in
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5960 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 480: // arrayExps: indexOfArray
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5966 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 481: // arrayExps: isArray
#line 2026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5972 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 482: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2030 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 483: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2037 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5989 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 484: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2043 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 5998 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 485: // asArg: %empty
#line 2050 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 6006 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 486: // asArg: "as argument" string
#line 2053 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6014 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 487: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2059 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 6023 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 488: // first: "object" FIRST expression "end of object"
#line 2066 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 6031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 489: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 490: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2080 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6049 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 491: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6058 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 492: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2088 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6067 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 493: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2095 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6075 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 494: // stringExps: concat
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6081 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 495: // stringExps: dateFromString
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6087 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 496: // stringExps: dateToString
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6093 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 497: // stringExps: indexOfBytes
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6099 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 498: // stringExps: indexOfCP
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6105 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 499: // stringExps: ltrim
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6111 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 500: // stringExps: regexFind
#line 2101 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6117 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 501: // stringExps: regexFindAll
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6123 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 502: // stringExps: regexMatch
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6129 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 503: // stringExps: replaceOne
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6135 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 504: // stringExps: replaceAll
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 505: // stringExps: rtrim
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6147 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 506: // stringExps: split
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6153 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 507: // stringExps: strLenBytes
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6159 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 508: // stringExps: strLenCP
#line 2102 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6165 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 509: // stringExps: strcasecmp
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6171 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 510: // stringExps: substr
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6177 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 511: // stringExps: substrBytes
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6183 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 512: // stringExps: substrCP
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 513: // stringExps: toLower
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6195 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 514: // stringExps: trim
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6201 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 515: // stringExps: toUpper
#line 2103 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6207 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 516: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2107 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6216 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 517: // formatArg: %empty
#line 2114 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6224 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 518: // formatArg: "format argument" expression
#line 2117 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6232 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 519: // timezoneArg: %empty
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6240 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 520: // timezoneArg: "timezone argument" expression
#line 2126 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6248 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 521: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2134 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6258 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 522: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6268 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 523: // dateExps: dateFromParts
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6274 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 524: // dateExps: dateToParts
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 525: // dateExps: dayOfMonth
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6286 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 526: // dateExps: dayOfWeek
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 527: // dateExps: dayOfYear
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 528: // dateExps: hour
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 529: // dateExps: isoDayOfWeek
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6310 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 530: // dateExps: isoWeek
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6316 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 531: // dateExps: isoWeekYear
#line 2151 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6322 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 532: // dateExps: millisecond
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6328 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 533: // dateExps: minute
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6334 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 534: // dateExps: month
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6340 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 535: // dateExps: second
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6346 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 536: // dateExps: week
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6352 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 537: // dateExps: year
#line 2152 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6358 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 538: // hourArg: %empty
#line 2156 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 539: // hourArg: "hour argument" expression
#line 2159 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6374 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 540: // minuteArg: %empty
#line 2165 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6382 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 541: // minuteArg: "minute argument" expression
#line 2168 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 542: // secondArg: %empty
#line 2174 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6398 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 543: // secondArg: "second argument" expression
#line 2177 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6406 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 544: // millisecondArg: %empty
#line 2183 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6414 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 545: // millisecondArg: "millisecond argument" expression
#line 2186 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6422 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 546: // dayArg: %empty
#line 2192 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6430 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 547: // dayArg: "day argument" expression
#line 2195 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6438 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 548: // isoDayOfWeekArg: %empty
#line 2201 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 549: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2204 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 550: // isoWeekArg: %empty
#line 2210 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 551: // isoWeekArg: "ISO week argument" expression
#line 2213 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6470 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 552: // iso8601Arg: %empty
#line 2219 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 553: // iso8601Arg: "ISO 8601 argument" bool
#line 2222 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6486 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 554: // monthArg: %empty
#line 2228 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 555: // monthArg: "month argument" expression
#line 2231 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 556: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2238 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6512 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 557: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2244 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6522 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 558: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2252 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6532 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 559: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2260 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6540 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 560: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2263 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6549 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 561: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2267 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6557 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 562: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2273 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6566 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 563: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2277 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6575 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 564: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2281 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 565: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2287 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 566: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2291 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6601 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 567: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2295 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6609 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 568: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2301 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6618 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 569: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2305 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6627 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 570: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2309 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6635 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 571: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2315 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6644 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 572: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2319 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6653 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 573: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2323 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6661 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 574: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2329 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6670 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 575: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2333 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6679 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 576: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2337 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6687 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 577: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2343 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 578: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2347 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6705 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 579: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2351 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6713 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 580: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2357 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6722 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 581: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2361 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 582: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2365 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6739 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 583: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2371 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6748 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 584: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2375 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6757 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 585: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2379 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6765 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 586: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2385 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6774 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 587: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2389 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6783 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 588: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2393 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6791 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 589: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2399 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 590: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2403 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6809 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 591: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2407 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6817 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 592: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2413 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6826 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 593: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2417 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6835 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 594: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2421 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 595: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6852 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 596: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2431 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6861 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 597: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 598: // exprZeroToTwo: %empty
#line 2441 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 599: // exprZeroToTwo: expression
#line 2444 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 600: // exprZeroToTwo: expression expression
#line 2447 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6893 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 601: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6905 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 602: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2465 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6917 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 603: // charsArg: %empty
#line 2475 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 6925 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 604: // charsArg: "chars argument" expression
#line 2478 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 605: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2484 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 606: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2492 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6953 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 607: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2500 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6963 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 608: // optionsArg: %empty
#line 2508 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 6971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 609: // optionsArg: "options argument" expression
#line 2511 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6979 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 610: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2516 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 6991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 611: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2525 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 612: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2531 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7007 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 613: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2537 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7015 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 614: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2544 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7026 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 615: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2554 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 616: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2563 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 617: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2570 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 618: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2577 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7064 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 619: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2585 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7073 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 620: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2593 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7082 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 621: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2601 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7091 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 622: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2609 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7100 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 623: // toLower: "object" TO_LOWER expression "end of object"
#line 2616 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7108 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 624: // toUpper: "object" TO_UPPER expression "end of object"
#line 2622 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7116 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 625: // metaSortKeyword: "randVal"
#line 2628 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7124 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 626: // metaSortKeyword: "textScore"
#line 2631 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7132 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 627: // metaSort: "object" META metaSortKeyword "end of object"
#line 2637 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7140 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 628: // sortSpecs: "object" specList "end of object"
#line 2643 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7148 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 629: // specList: %empty
#line 2648 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7156 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 630: // specList: specList sortSpec
#line 2651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7165 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 631: // oneOrNegOne: "1 (int)"
#line 2658 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7173 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 632: // oneOrNegOne: "-1 (int)"
#line 2661 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7181 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 633: // oneOrNegOne: "1 (long)"
#line 2664 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7189 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 634: // oneOrNegOne: "-1 (long)"
#line 2667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 635: // oneOrNegOne: "1 (double)"
#line 2670 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7205 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 636: // oneOrNegOne: "-1 (double)"
#line 2673 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7213 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 637: // oneOrNegOne: "1 (decimal)"
#line 2676 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 638: // oneOrNegOne: "-1 (decimal)"
#line 2679 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7229 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 639: // sortFieldname: valueFieldname
#line 2684 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7237 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 640: // sortFieldname: "fieldname containing dotted path"
#line 2686 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7249 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 641: // sortSpec: sortFieldname metaSort
#line 2696 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7257 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 642: // sortSpec: sortFieldname oneOrNegOne
#line 2698 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7265 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 643: // findProject: "object" findProjectFields "end of object"
#line 2704 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7286 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 644: // findProjectFields: %empty
#line 2723 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7294 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 645: // findProjectFields: findProjectFields findProjectField
#line 2726 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 646: // findProjectField: ID topLevelFindProjection
#line 2733 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 647: // findProjectField: projectionFieldname topLevelFindProjection
#line 2736 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 648: // topLevelFindProjection: findProjection
#line 2742 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 649: // findProjection: projectionCommon
#line 2756 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7341 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 650: // findProjection: findProjectionObject
#line 2757 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 651: // findProjection: aggregationOperatorWithoutSlice
#line 2758 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7353 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 652: // findProjection: findProjectionSlice
#line 2759 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 653: // findProjection: elemMatch
#line 2760 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7365 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 654: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2764 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 655: // findProjectionSlice: "object" "slice" num "end of object"
#line 2770 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7381 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 656: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2773 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 657: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2781 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7398 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 658: // findProjectionObjectFields: findProjectionObjectField
#line 2788 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 659: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2792 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7416 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 660: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7424 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 661: // findProjectionObjectField: projectionFieldname findProjection
#line 2803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7432 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 662: // setExpression: allElementsTrue
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7438 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 663: // setExpression: anyElementTrue
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7444 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 664: // setExpression: setDifference
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7450 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 665: // setExpression: setEquals
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7456 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 666: // setExpression: setIntersection
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 667: // setExpression: setIsSubset
#line 2809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7468 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 668: // setExpression: setUnion
#line 2810 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7474 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 669: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2814 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7482 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 670: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2820 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7490 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 671: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2826 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 672: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2834 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 673: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2845 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 674: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2855 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7532 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 675: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2863 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 676: // literalEscapes: const
#line 2873 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7550 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 677: // literalEscapes: literal
#line 2873 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7556 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 678: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2877 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7565 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 679: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2884 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7574 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 680: // value: simpleValue
#line 2891 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7580 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 681: // value: compoundValue
#line 2891 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7586 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 682: // compoundValue: valueArray
#line 2895 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 683: // compoundValue: valueObject
#line 2895 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 684: // valueArray: "array" values "end of array"
#line 2899 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 685: // values: %empty
#line 2905 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 7612 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 686: // values: values value
#line 2906 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 687: // valueObject: "object" valueFields "end of object"
#line 2913 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7629 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 688: // valueFields: %empty
#line 2919 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7637 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 689: // valueFields: valueFields valueField
#line 2922 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7646 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 690: // valueField: valueFieldname value
#line 2929 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7654 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 691: // valueFieldname: invariableUserFieldname
#line 2936 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7660 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 692: // valueFieldname: stageAsUserFieldname
#line 2937 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7666 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 693: // valueFieldname: argAsUserFieldname
#line 2938 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7672 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 694: // valueFieldname: aggExprAsUserFieldname
#line 2939 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7678 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 695: // valueFieldname: idAsUserFieldname
#line 2940 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7684 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 696: // valueFieldname: elemMatchAsUserFieldname
#line 2941 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7690 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 697: // compExprs: cmp
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 698: // compExprs: eq
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7702 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 699: // compExprs: gt
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7708 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 700: // compExprs: gte
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7714 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 701: // compExprs: lt
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7720 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 702: // compExprs: lte
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 703: // compExprs: ne
#line 2944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7732 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 704: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2946 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7741 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 705: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2951 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7750 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 706: // gt: "object" GT exprFixedTwoArg "end of object"
#line 2956 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7759 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 707: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 2961 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 708: // lt: "object" LT exprFixedTwoArg "end of object"
#line 2966 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7777 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 709: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 2971 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7786 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 710: // ne: "object" NE exprFixedTwoArg "end of object"
#line 2976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7795 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 711: // typeExpression: convert
#line 2982 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7801 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 712: // typeExpression: toBool
#line 2983 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7807 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 713: // typeExpression: toDate
#line 2984 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7813 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 714: // typeExpression: toDecimal
#line 2985 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7819 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 715: // typeExpression: toDouble
#line 2986 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7825 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 716: // typeExpression: toInt
#line 2987 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 717: // typeExpression: toLong
#line 2988 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7837 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 718: // typeExpression: toObjectId
#line 2989 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 719: // typeExpression: toString
#line 2990 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7849 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 720: // typeExpression: type
#line 2991 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 721: // onErrorArg: %empty
#line 2996 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 722: // onErrorArg: "onError argument" expression
#line 2999 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 723: // onNullArg: %empty
#line 3006 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 724: // onNullArg: "onNull argument" expression
#line 3009 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 725: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 3016 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7898 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 726: // toBool: "object" TO_BOOL expression "end of object"
#line 3025 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 727: // toDate: "object" TO_DATE expression "end of object"
#line 3030 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7914 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 728: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3035 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7922 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 729: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3040 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7930 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 730: // toInt: "object" TO_INT expression "end of object"
#line 3045 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7938 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 731: // toLong: "object" TO_LONG expression "end of object"
#line 3050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7946 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 732: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3055 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 733: // toString: "object" TO_STRING expression "end of object"
#line 3060 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7962 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 734: // type: "object" TYPE expression "end of object"
#line 3065 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7970 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;


#line 7974 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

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


  const short ParserGen::yypact_ninf_ = -1162;

  const short ParserGen::yytable_ninf_ = -549;

  const short
  ParserGen::yypact_[] =
  {
    -154,  -118,  -110,  -108,  -105,    63,   -97, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162,   155,   -12,  2334,  2407,  1399,
     -83,   364,  -110,   -70,   -69,   364,   -63,    10, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
    4384, -1162,  4546, -1162, -1162, -1162,   -63,     6, -1162, -1162,
   -1162, -1162, -1162,   -61,  5032, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162,  5194, -1162, -1162,  5194, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162,   160, -1162, -1162,
      24, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162,    59, -1162, -1162,    91,   -97, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162,  2154, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162,    95, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162,  1588, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
     -11, -1162, -1162, -1162,  2513,   364,    -9, -1162,  2764,  1966,
    2926,  4708,  4708,  4708,   -49,   -48,   -49,   -42,   -41,  4546,
    4708,  4708,  4708,   -41,  4708,  4708,   -41,   -37,   -35,   -32,
     -63,  4708,  4708,   -31,   -63,   -63,   -63,   -63,  4870,  4870,
    4870,  4708,   -28,   -41,   -22,  4708,   -63,  4546,  4708,   -41,
     -41,  4870,   -41,   -13,   -10,    -6,    -5,  4708,  4870,  4870,
    4870,    -1,  4708,     1,  4708,   -41,   -41,   -63,   209,  4870,
    4870,     4,  4870,     5,   -41,  4708,     9,   -49,    12,  4708,
     -63,   -63,   -63,   -63,   -63,    14,   -63,  4870,   -41,    15,
      19,   -41,    26,  4708,  4708,    27,    28,  4708,    29,  4546,
    4546,    30,    36,    39,    46,  4708,  4708,  4546,  4546,  4546,
    4546,  4546,  4546,  4546,  4546,  4546,  4546,   -63,    47,  4546,
    4870,  4870,  2765,    34,   101,  -110,   -50,  -110, -1162,   276,
    5194,  5194,  2586, -1162,   -91, -1162,  5337, -1162,  5337, -1162,
      31,    97, -1162, -1162, -1162, -1162,  4384, -1162, -1162,  4546,
   -1162, -1162, -1162, -1162, -1162,    64, -1162,    70,    73,    74,
    4546,    79,  4546,  4546,    83,    98,   102,   105,   115,   124,
     131,   134,   135, -1162, -1162,  4384,   118,   136,   137,  4546,
     126,   163,   206,   207,  2154,   208, -1162,   138, -1162,   147,
     211,   153,   154,   220,   162,   164,   166,  4546,   168,  4546,
     169,   239,   174,   175,   177,   178,   242,   183,   187,   196,
    4546,   197,   199,  4546,  4546,  4546,   200,   264,   202,   205,
     271,   212,   213,   272,   214,   223,  4384,   224,  4546,   236,
     238,   240,   277,   241,   243,   244,   247,   248,   249,   250,
     251,   252,   283,   256,   257,   321,   259,   263,  4546,   327,
     274,   278,  4546,   279,   282,  4546,   284,  4546,   285,   331,
     286,   288,   289,   335,   341,  4546,   277,   353,   291,   292,
     293,  4546,  4546,   294,  4546,   295,   296,  4546,   300,   301,
    4546,   303,  4546,   304,   305,  4546,  4546,  4546,  4546,   306,
     311,   312,   313,   315,   316,   318,   319,   324,   325,   326,
     329,   277,  4546,   330,   390,   332,   333,   394,   334,   336,
   -1162, -1162, -1162, -1162,  4546, -1162, -1162,    34,   385,   342,
   -1162,  4384,   261,  -117,   194, -1162, -1162, -1162, -1162, -1162,
     340,   364,   343, -1162, -1162, -1162, -1162, -1162, -1162,   344,
    1777, -1162, -1162, -1162, -1162, -1162, -1162, -1162,   -40, -1162,
     346, -1162, -1162, -1162, -1162,   347, -1162,   348,  4546, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,  3088,  3250,
     349,  4546, -1162, -1162,  4546,  4546,   405,  4546,  4546,  4546,
    4546, -1162, -1162,  4546, -1162, -1162,  4546, -1162, -1162, -1162,
    4546, -1162,  4546, -1162,    -9,   414, -1162, -1162, -1162, -1162,
    4546, -1162, -1162, -1162,  4546, -1162, -1162,  4546,  4546,  4546,
   -1162,  4546, -1162, -1162,  4546, -1162, -1162,  4546, -1162, -1162,
     354, -1162,  4546, -1162, -1162, -1162,  4546,   407, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162,  4546, -1162, -1162,
    4546, -1162, -1162,  4546,  4546, -1162, -1162,  4546, -1162, -1162,
     359, -1162,  4546, -1162,  4546, -1162, -1162, -1162,  4546,  4546,
    4546,   417,  4546, -1162, -1162, -1162,  4546,  4546, -1162,  4546,
   -1162, -1162,  4546, -1162, -1162,  4546, -1162,  4546, -1162, -1162,
    4546,  4546,  4546,  4546, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162,   418,  4546, -1162,  4546,
   -1162, -1162,  4546, -1162, -1162, -1162, -1162,    -9,   404, -1162,
   -1162,   364, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
     364, -1162, -1162,  5337,  2692, -1162,  5337,   365, -1162,   366,
     368,   371,   373,   375,   376,   423,   372, -1162,  4546,    20,
     435,   433,   435,   419,   419,   419,   381,   382, -1162,  4546,
     419,  3412,  4546,  4546,   384,   419,   419,   419,   388,   391,
   -1162,  4546,   419,   419,   392,   419, -1162,   389,   393,   428,
     448,   449,   400,  4546,   419, -1162, -1162, -1162,  3412,   401,
     402,  4546,  4546,  4546,   408,  4546,   409,   419,   419, -1162,
      -9,   406,   364,   -51,  5480,   410, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162,  4546,   455,   411,
   -1162,  4546,  4546,   460,   465,  4546,   419,    34,   419,   419,
    4546,   415,   416,   420,   421,   424,   469,   425,  3574,  4546,
     427,   430,   431,   432,   434,   436, -1162,   437,   438,   439,
     440,   441,   443,  3736, -1162,   444,  4546,   461,  4546,  4546,
     445,   446,   451,  3898,  4060,  4222,   450,   452,   453,   470,
     471,   473,   454,   474,   482,   484,   486, -1162, -1162,   496,
     500, -1162, -1162,   501, -1162,  4546,   459, -1162, -1162, -1162,
    4546,   477,  4546,   478, -1162,   423, -1162,   502,   455, -1162,
     503,   505,   507, -1162, -1162,  4546,   509, -1162,   515, -1162,
     516,   517, -1162,   519,   521,   522, -1162,   525,   534,   536,
   -1162,   542,   543, -1162, -1162,  4546,   556,   587, -1162,   550,
     551,   553,   555,   557, -1162, -1162,   559,   560,   564, -1162,
     565, -1162,   567,   568, -1162, -1162, -1162, -1162,  4546, -1162,
    4546,   472, -1162,  4546,   455,   569,   570, -1162, -1162, -1162,
     573, -1162,   575, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162,   578,  4546,  4546, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162,   580, -1162,  4546,
     419,   630,   584, -1162,   585,   586, -1162, -1162,   589,   591,
     593, -1162,   622,   460,   594, -1162, -1162,   595,   597, -1162,
    4546,   477, -1162, -1162, -1162,   598,   472,   599,   419, -1162,
     601,   602, -1162
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     644,     4,   629,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   386,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   643,     0,    70,    72,     0,    71,   137,   645,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   212,   227,   213,   228,   214,   215,   216,
     268,   197,   387,   628,   179,   280,   198,   273,   274,   199,
     180,   181,   217,   275,   276,   229,   230,   279,   277,   218,
     219,   220,   175,   200,   201,   202,   182,   183,   231,   232,
     221,   222,   203,   223,   204,   184,   281,   177,   176,   205,
     269,   233,   234,   235,   237,   236,   206,   238,   224,   251,
     252,   253,   254,   255,   256,   259,   207,   239,   208,   129,
     132,   133,   134,   135,   131,   130,   242,   240,   241,   243,
     244,   245,   209,   258,   261,   186,   187,   188,   189,   190,
     191,   246,   192,   193,   248,   247,   210,   194,   225,   226,
     640,   691,   692,   693,   694,   695,   696,     0,   630,   639,
       0,   322,   321,   320,   318,   317,   316,   310,   309,   308,
     314,   313,   312,   307,   311,   315,   319,    25,    20,    21,
      22,    23,    26,    28,     0,    24,     9,     0,     7,   324,
     323,   283,   284,   285,   286,   287,   288,   289,   290,   685,
     688,   291,   282,   292,   293,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   305,   306,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   343,   344,   345,   338,   339,   340,   341,   342,   680,
     104,   681,   682,   683,   346,   380,   348,   118,   351,   358,
     359,   350,   349,   360,   368,   367,   389,   427,   390,   391,
     392,   393,   394,   395,   396,   397,   398,   399,   405,   406,
     407,   408,   400,   401,   402,   403,   404,   418,   419,   420,
     421,   422,   423,   424,   425,   426,   428,   429,   430,   431,
     432,   361,   468,   469,   470,   370,   474,   475,   476,   477,
     478,   479,   480,   481,   365,   494,   495,   496,   369,   523,
     524,   525,   526,   529,   527,   528,   534,   536,   530,   531,
     537,   535,   532,   533,   497,   498,   499,   505,   514,   500,
     501,   502,   503,   504,   506,   507,   508,   509,   510,   511,
     512,   513,   515,   366,   662,   663,   664,   665,   666,   667,
     668,   362,   676,   677,   363,   697,   698,   699,   700,   701,
     702,   703,   364,   711,   712,   713,   714,   715,   716,   717,
     718,   719,   720,   120,   127,   128,   112,    90,    87,    88,
      64,    63,    60,    59,    62,    56,    55,    58,    48,    47,
      50,    52,    51,    54,     0,    49,    53,    57,    61,   649,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    65,    66,    67,   651,    68,   646,   648,   653,   652,
     650,   647,   638,   637,   636,   635,   632,   631,   634,   633,
       0,   641,   642,    18,     0,     0,     0,     8,     0,     0,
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
       0,     0,     0,     0,   122,     0,     0,     0,   388,     0,
       0,     0,     0,   658,     0,    27,     0,    29,     0,    69,
       0,     0,   684,   686,   687,   689,     0,   375,   347,     0,
     352,   377,   353,   357,   378,     0,   356,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   346,   346,     0,     0,     0,     0,     0,
     546,     0,     0,     0,     9,     0,   354,     0,   355,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   485,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   603,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   603,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   603,     0,     0,     0,     0,     0,     0,     0,     0,
     379,   383,   384,   381,     0,   385,   121,     0,   124,   113,
      89,     0,     0,     0,     0,    91,    93,    94,    92,    95,
       0,     0,     0,   661,   660,   657,   659,   625,   626,     0,
       0,    30,    32,    33,    34,    35,    31,    17,     0,   690,
       0,   435,   461,   464,   433,     0,   471,     0,     0,   482,
     483,   460,   463,   462,   434,   465,   436,   704,     0,     0,
       0,     0,   455,   458,     0,     0,   538,     0,     0,     0,
       0,   559,   561,     0,   562,   564,     0,   568,   570,   466,
       0,   705,     0,   438,     0,     0,   488,   439,   706,   707,
       0,   571,   573,   489,     0,   491,   492,     0,     0,     0,
     493,     0,   565,   567,     0,   580,   582,     0,   583,   585,
       0,   440,     0,   442,   708,   709,     0,     0,   409,   410,
     411,   412,   413,   414,   415,   416,   417,     0,   592,   594,
       0,   595,   597,     0,     0,   574,   576,     0,   710,   448,
       0,   472,     0,   467,     0,   611,   612,   613,     0,     0,
       0,     0,     0,   589,   591,   671,     0,     0,   674,     0,
     454,   457,     0,   373,   374,     0,   451,     0,   617,   618,
       0,     0,     0,     0,   456,   459,   726,   727,   728,   729,
     730,   731,   623,   732,   733,   624,     0,     0,   734,     0,
     577,   579,     0,   586,   588,   382,   123,     0,     0,   108,
      96,     0,    90,   105,    98,   100,   103,   102,   101,   654,
       0,   655,   627,     0,     0,    74,     0,     0,   376,     0,
       0,     0,     0,     0,     0,   721,     0,   547,     0,   544,
     517,   552,   517,   519,   519,   519,     0,     0,   486,     0,
     519,     0,   598,   598,     0,   519,   519,   519,     0,     0,
     604,     0,   519,   519,     0,   519,   346,     0,     0,   608,
       0,     0,     0,     0,   519,   346,   346,   346,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   519,   519,   125,
       0,     0,     0,     0,     0,     0,    77,    73,    75,    76,
      19,   669,   670,   371,   516,   484,   678,     0,   723,     0,
     539,     0,     0,   540,   550,     0,   519,     0,   519,   519,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   599,
       0,     0,     0,     0,     0,     0,   679,     0,     0,     0,
       0,     0,     0,     0,   473,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   126,   119,     0,
      91,    97,    99,     0,   722,     0,     0,   445,   549,   545,
       0,   554,     0,     0,   518,   721,   553,     0,   723,   520,
       0,     0,     0,   437,   447,     0,     0,   372,     0,   600,
       0,     0,   446,     0,     0,     0,   441,     0,     0,     0,
     443,     0,     0,   449,   609,     0,     0,     0,   450,     0,
       0,     0,     0,     0,   616,   619,     0,     0,     0,   452,
       0,   453,     0,     0,   107,   106,   656,   724,     0,   541,
       0,   542,   551,     0,   723,     0,     0,   560,   563,   569,
       0,   572,     0,   601,   602,   566,   581,   584,   605,   593,
     596,   575,   444,     0,     0,     0,   606,   590,   672,   673,
     675,   620,   621,   622,   607,   578,   587,     0,   555,     0,
     519,   544,     0,   558,     0,     0,   490,   610,     0,     0,
       0,   543,     0,   540,     0,   522,   487,     0,     0,   725,
       0,   554,   521,   615,   614,     0,   542,     0,   519,   556,
       0,     0,   557
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1162, -1162, -1162,   426,   767, -1162, -1162, -1162, -1162,    43,
   -1162, -1162, -1162, -1162, -1162, -1162,    50,  -970,  -629,   185,
     -15, -1162, -1162,  -334,   -17, -1162, -1162, -1162, -1162,  -321,
    -396, -1162, -1162, -1162,  -388, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162,   -16, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162,    -3, -1162,    -7, -1162,   -75, -1162, -1162,   -52,
     -38,   -27,   -18,    -2,   -85,    21,   -71,    32,    56,    65,
      81,    90,     3,    17,    -8,    25,  -619,   674,  -658,   -72,
   -1162,   511, -1162,  -319,   -73,   698,   103, -1162,   -62,   201,
    2511,  5077, -1162, -1162, -1162,     2, -1162,  -814, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162,  -333,  -947, -1162, -1162, -1162, -1162,  -575,  -584,
    -558, -1162, -1162, -1162, -1162,  -577, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162,  -328, -1162, -1162,  -727, -1162, -1162, -1162, -1162,  -509,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162, -1162, -1162,   631,  -542, -1162, -1162, -1162, -1162,
      99, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162, -1162,  -479, -1162, -1162, -1162, -1162, -1162, -1162,   225,
   -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,  -456,
   -1161, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162, -1162,
   -1162
  };

  const short
  ParserGen::yydefgoto_[] =
  {
       0,     5,     7,    16,   759,    27,    28,    29,    30,  1015,
      31,    32,    33,    34,   504,   637,   841,   842,   469,  1023,
     639,   844,  1024,  1025,     9,    17,    79,    80,   448,   626,
     825,   826,  1016,  1094,  1017,   827,    81,   828,   829,    82,
      83,   625,    84,   221,    86,    87,   624,   818,  1008,  1091,
      88,   222,   223,    97,    98,   224,   288,   289,   290,   291,
     292,   293,   294,   295,   296,   297,   298,   299,   300,   301,
     302,   303,   304,   305,   306,   307,   308,   316,   510,   648,
     651,   687,   652,   318,   319,   664,   712,   320,   321,   654,
     655,   322,   622,   813,   814,   225,   226,   631,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   895,   369,   370,   371,   372,   373,
     374,   375,  1116,  1121,   376,   377,   378,  1039,  1181,  1280,
    1113,   876,  1114,  1183,  1118,  1241,   379,   380,   381,   382,
     383,   384,   385,   386,   387,   388,   389,   390,   391,   392,
     393,  1130,   394,   395,   927,   396,   397,   398,  1147,   760,
     399,   400,   401,   402,   403,   404,   405,   406,   407,   408,
     409,   410,   411,   412,   839,   501,    13,    19,   502,   227,
     228,    11,    18,    99,   486,   487,   488,   489,   490,   632,
     633,   413,   414,   415,   416,   417,   418,   419,   420,   421,
     422,   423,   310,   311,   312,   508,   313,   509,   645,   229,
     424,   425,   426,   427,   428,   429,   430,   431,   432,  1108,
    1176,   433,   434,   435,   436,   437,   438,   439,   440,   441,
     442
  };

  const short
  ParserGen::yytable_[] =
  {
     317,    85,   444,    96,   816,   252,   445,   843,   476,   843,
      90,   476,    90,   250,    89,   868,   869,   250,   470,    91,
     484,   470,   478,   484,   248,   478,  1026,  1246,   248,   643,
     820,   485,   821,   821,   485,   234,   235,   236,   249,   961,
     837,   471,   249,     6,   471,  1012,   251,  1111,  -548,  -548,
     251,  1112,     8,  1096,    10,   472,  1099,    12,   472,     1,
       2,     3,     4,    14,   247,    15,   473,    35,   255,   473,
     822,   822,   761,   762,   996,   474,   823,   823,   474,   230,
     261,   262,   838,  1282,   280,   259,   260,   263,   833,   834,
     258,   475,   253,   254,   475,   261,   262,  1122,  1123,   256,
     446,   505,   263,  1127,   503,   623,   506,   634,  1133,  1134,
    1135,   847,   314,   660,   477,  1139,  1140,   477,  1142,   662,
     663,   817,   264,   265,   673,   479,   674,  1152,   479,   675,
     679,   266,   267,   697,   848,   824,   824,   264,   265,   699,
    1165,  1166,   268,   871,   851,   875,   266,   267,   710,   480,
     852,   713,   480,   853,   854,   714,   715,   268,   481,   856,
     726,   481,   728,   859,   271,   748,   752,   849,   245,  1185,
     755,  1187,  1188,   757,   482,   765,   771,   482,   860,   271,
     772,   877,   861,   483,   272,   862,   483,   774,   777,   780,
     782,   785,   653,   653,   653,   863,   870,   786,  1006,   272,
     787,   653,   653,   653,   864,   653,   653,   788,   802,   282,
    1026,   865,   653,   653,   866,   867,   872,   873,   881,   688,
     688,   688,   653,   878,   879,   880,   653,   882,   883,   653,
     492,   493,   688,   884,   885,   494,   495,   886,   653,   688,
     688,   688,   887,   653,   888,   653,   889,   920,   891,   893,
     688,   688,   894,   688,   896,   897,   653,   898,   899,   900,
     653,   496,   497,   901,   231,   232,   233,   902,   688,   234,
     235,   236,   498,   499,   653,   653,   903,   905,   653,   906,
     910,   911,   912,   261,   262,   913,   653,   653,   914,   917,
     263,   926,   915,   916,   918,   237,   238,   239,   733,   734,
     937,   688,   688,   919,   921,   735,   240,   241,   242,    20,
      21,    22,    23,    24,    25,    26,   923,   845,   924,   845,
     925,   928,   500,   929,   930,   264,   265,   931,   932,   933,
     934,   935,   936,  1292,   266,   267,   938,   939,   940,   941,
     736,   737,  1010,   942,   944,   268,   231,   232,   233,   738,
     739,   234,   235,   236,   945,  1014,   954,   958,   946,   948,
     740,  1310,   949,   959,   951,   953,   955,   271,   956,   957,
     962,   963,   964,   965,   968,   970,   971,   237,   238,   239,
     973,   974,   741,   976,   978,   979,   984,   272,   240,   241,
     242,   985,   986,   987,   843,   988,   989,   843,   990,   991,
     243,   244,   245,   246,   992,   993,   994,   999,  1143,   995,
     998,  1002,  1000,  1001,  1003,  1007,  1004,  1153,  1154,  1155,
    1019,  1009,  1011,  1021,  1022,  1028,  1029,  1030,  1034,  1038,
    1049,   641,  1061,  1058,   231,   232,   233,   831,  1067,   234,
     235,   236,  1073,  1085,  1090,  1100,  1101,   665,  1102,   630,
    1103,  1109,   659,  1104,   661,  1105,  1106,  1107,  1115,  1117,
    1124,  1125,  1120,  1132,  1146,   237,   238,   239,  1136,  1144,
    1137,  1141,  1145,  1148,  1149,   702,   240,   241,   242,  1150,
    1157,  1158,   243,   244,   245,   246,  1168,  1162,  1164,  1173,
    1175,  1177,  1180,  1182,  1195,  1190,  1191,   250,  1186,  1215,
    1192,  1193,    90,  1238,  1194,  1196,  1200,  1243,   248,  1201,
    1240,  1202,  1203,  1279,  1204,   756,  1205,  1206,  1207,  1208,
    1209,  1210,   249,  1211,  1213,  1218,  1219,   783,   784,  1197,
     251,  1220,  1224,  1225,  1229,   791,   792,   793,   794,   795,
     796,   797,   798,   799,   800,   476,   476,   803,   640,  1226,
    1227,   476,  1228,   476,  1230,   470,   470,   484,   484,   478,
     478,   470,  1231,   470,  1232,   478,  1233,   478,   485,   485,
     243,   244,   245,   246,   485,  1234,   485,   850,   471,   471,
    1235,  1236,  1245,  1247,   471,  1248,   471,  1249,   855,  1251,
     857,   858,   472,   472,  1252,  1264,  1253,  1254,   472,  1255,
     472,  1256,  1257,   473,   473,  1258,   811,   874,   819,   473,
     830,   473,   474,   474,  1259,    90,  1260,   630,   474,   812,
     474,   250,  1261,  1262,   815,   890,  1265,   892,   475,   475,
    1266,  1267,   248,  1268,   475,  1269,   475,  1270,   904,  1271,
    1272,   907,   908,   909,  1273,  1274,   249,  1275,  1276,  1283,
    1284,   477,   477,  1285,   251,  1286,   922,   477,  1287,   477,
    1290,  1112,   479,   479,  1294,  1295,  1296,  1300,   479,  1297,
     479,  1298,   832,  1299,  1302,  1303,   943,  1304,  1307,  1309,
     947,  1311,  1312,   950,   507,   952,   480,   480,   846,   638,
    1098,  1093,   480,   960,   480,   481,   481,  1170,   779,   966,
     967,   481,   969,   481,   845,   972,  1172,   845,   975,  1119,
     977,   482,   482,   980,   981,   982,   983,   482,  1301,   482,
     483,   483,  1308,  1293,  1306,  1131,   483,   491,   483,  1244,
     997,   836,     0,     0,   646,     0,     0,     0,  1013,   689,
     692,   695,  1005,     0,   309,     0,     0,     0,     0,  1018,
       0,     0,   708,     0,     0,     0,     0,     0,   449,   719,
     722,   725,     0,     0,     0,     0,     0,     0,     0,     0,
     744,   747,     0,   751,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1031,     0,   769,     0,
       0,     0,     0,   257,     0,     0,     0,     0,     0,  1035,
       0,     0,  1036,  1037,     0,  1040,  1041,  1042,  1043,     0,
       0,  1044,     0,     0,  1045,     0,   250,     0,  1046,  1048,
    1047,   806,   809,   250,     0,     0,     0,   248,  1050,     0,
       0,     0,  1051,     0,   248,  1052,  1053,  1054,     0,  1055,
    1027,   249,  1056,   443,     0,  1057,     0,     0,   249,   251,
    1059,     0,     0,     0,  1060,     0,   251,     0,     0,     0,
       0,     0,     0,     0,     0,  1062,     0,     0,  1063,     0,
       0,  1064,  1065,     0,  1020,  1066,     0,     0,     0,     0,
    1068,     0,  1069,     0,     0,     0,  1070,  1071,  1072,     0,
    1074,     0,     0,     0,  1075,  1076,     0,  1077,     0,     0,
    1078,     0,     0,  1079,     0,  1080,     0,     0,  1081,  1082,
    1083,  1084,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1086,     0,  1087,     0,     0,
    1088,     0,  1089,     0,     0,     0,     0,     0,   476,     0,
       0,   476,     0,     0,     0,     0,     0,     0,   470,     0,
       0,   470,   478,     0,     0,   478,     0,     0,     0,     0,
       0,   485,     0,     0,   485,     0,  1110,     0,     0,     0,
       0,   471,     0,     0,   471,     0,     0,  1126,     0,  1128,
    1129,  1129,     0,     0,     0,   472,     0,     0,   472,  1138,
       0,     0,     0,     0,     0,     0,   473,     0,     0,   473,
       0,  1151,     0,   250,     0,   474,  1156,     0,   474,  1159,
    1160,  1161,   250,  1163,   248,  1167,     0,     0,     0,  1018,
       0,   475,     0,   248,   475,     0,     0,     0,   249,     0,
       0,     0,     0,     0,     0,  1174,   251,   249,     0,  1178,
    1179,     0,     0,  1184,   477,   251,     0,   477,  1189,     0,
     691,   694,     0,     0,  1092,   479,  1198,  1199,   479,     0,
       0,     0,   707,  1095,     0,     0,     0,     0,     0,   718,
     721,   724,     0,     0,  1214,     0,  1216,  1217,     0,   480,
     743,   746,   480,   750,   250,     0,   250,     0,   481,     0,
       0,   481,     0,     0,     0,   248,     0,   248,   768,     0,
       0,     0,     0,  1237,   482,     0,     0,   482,  1239,   249,
    1242,   249,     0,   483,     0,     0,   483,   251,     0,   251,
       0,     0,     0,  1250,     0,     0,     0,     0,     0,     0,
       0,   805,   808,     0,     0,  1169,     0,     0,     0,     0,
       0,     0,     0,  1263,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1277,     0,  1278,     0,
       0,  1281,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   309,     0,     0,   650,   650,   650,     0,     0,
       0,     0,  1288,  1289,   650,   650,   650,     0,   650,   650,
       0,     0,     0,     0,     0,   650,   650,  1291,     0,     0,
       0,     0,   686,   686,   686,   650,     0,     0,     0,   650,
       0,   669,   650,     0,   672,   686,     0,     0,  1305,     0,
       0,   650,   686,   686,   686,     0,   650,     0,   650,     0,
       0,   698,     0,   686,   686,     0,   686,   704,   705,   650,
     709,   711,     0,   650,     0,     0,     0,     0,     0,     0,
       0,   686,     0,   730,   731,     0,     0,   650,   650,     0,
       0,   650,   753,     0,     0,     0,     0,     0,     0,   650,
     650,     0,     0,     0,     0,     0,   770,     0,     0,   773,
       0,     0,     0,   778,   686,   686,     0,   676,     0,     0,
       0,   680,   681,   682,   683,   685,   690,   693,     0,     0,
       0,     0,     0,   701,     0,     0,     0,     0,   706,     0,
     309,     0,     0,     0,     0,   717,   720,   723,     0,     0,
       0,     0,     0,     0,   732,     0,   742,   745,     0,   749,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   309,
     763,   764,     0,   766,   767,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   801,     0,     0,   804,   807,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     309,     0,   100,   101,   102,   103,   104,   105,   106,    37,
     107,   108,    38,    39,    40,    41,    42,    43,    44,    45,
       0,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,   109,   110,   111,   112,   113,
       0,     0,   114,   115,     0,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,     0,
       0,     0,   130,   131,     0,     0,     0,   132,     0,   133,
     134,   135,     0,   136,     0,   137,   138,   139,     0,     0,
     140,   141,   142,    73,   143,   309,   144,   145,   146,   147,
       0,     0,     0,   148,   149,   150,   151,   152,   153,   154,
     155,     0,     0,     0,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,     0,   166,   167,   168,   169,   170,
       0,     0,   171,   172,   173,   174,   175,   176,   177,     0,
       0,   178,   179,   180,   181,   182,   183,   184,   185,   186,
       0,   187,   188,   189,   190,   191,   192,   193,   194,   195,
       0,     0,   196,   197,   198,   199,   200,   201,   202,   203,
     204,     0,     0,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,   218,     0,   219,    78,
     220,   511,   512,   513,   514,   515,   516,   517,    37,   518,
     519,    38,    39,    40,    41,    42,    43,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,   520,   521,   522,   523,   524,     0,
       0,   525,   526,     0,   527,   528,   529,   530,   531,   532,
     533,   534,   535,   536,   537,   538,   539,   540,     0,     0,
       0,   541,   542,     0,     0,     0,   627,     0,     0,   543,
     544,     0,   545,     0,   546,   547,   548,     0,     0,   549,
     550,   551,   628,   552,     0,   553,   554,   555,   556,     0,
       0,     0,   557,   558,   559,   560,   561,   562,   563,   564,
       0,     0,     0,   565,   566,   567,   568,   569,   570,   571,
     572,   573,   574,     0,   575,   576,   577,   578,   579,     0,
       0,   580,   581,   582,   583,   584,   585,   586,     0,     0,
     587,   588,   589,   590,   591,   592,   593,   594,   629,     0,
     596,   597,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   598,   599,   600,   601,   602,   603,   604,   605,   606,
       0,     0,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   616,   617,   618,   619,   620,     0,   621,    94,    95,
     511,   512,   513,   514,   515,   516,   517,    37,   518,   519,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,   520,   521,   522,   523,   524,     0,     0,
     525,   526,     0,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538,   539,   540,     0,     0,     0,
     541,   542,     0,     0,     0,     0,     0,     0,   543,   544,
       0,   545,     0,   546,   547,   548,     0,     0,   549,   550,
     551,   628,   552,     0,   553,   554,   555,   556,     0,     0,
       0,   557,   558,   559,   560,   561,   562,   563,   564,     0,
       0,     0,   565,   566,   567,   568,   569,   570,   571,   572,
     573,   574,     0,   575,   576,   577,   578,   579,     0,     0,
     580,   581,   582,   583,   584,   585,   586,     0,     0,   587,
     588,   589,   590,   591,   592,   593,   594,   595,     0,   596,
     597,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     598,   599,   600,   601,   602,   603,   604,   605,   606,     0,
       0,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     616,   617,   618,   619,   620,     0,   621,    94,    95,   100,
     101,   102,   103,   104,   105,   106,    37,   107,   108,    38,
      39,    40,    41,    42,    43,    44,    45,     0,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,   109,   110,   111,   112,   113,     0,     0,   114,
     115,     0,   116,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,   129,     0,     0,     0,   130,
     131,     0,     0,     0,   132,     0,   644,   134,   135,     0,
     136,     0,   137,   138,   139,     0,     0,   140,   141,   142,
      73,   143,     0,   144,   145,   146,   147,     0,     0,     0,
     148,   149,   150,   151,   152,   153,   154,   155,     0,     0,
       0,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,     0,   166,   167,   168,   169,   170,     0,     0,   171,
     172,   173,   174,   175,   176,   177,     0,     0,   178,   179,
     180,   181,   182,   183,   184,   185,   186,     0,   187,   188,
     189,   190,   191,   192,   193,   194,   195,     0,     0,   196,
     197,   198,   199,   200,   201,   202,   203,   204,     0,     0,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,     0,   219,    78,   511,   512,   513,
     514,   515,   516,   517,     0,   518,   519,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     520,   521,   522,   523,   524,     0,     0,   525,   526,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,     0,     0,     0,   541,   542,     0,
       0,     0,     0,     0,     0,   543,   544,     0,   545,     0,
     546,   547,   548,     0,     0,   549,   550,   551,     0,   552,
       0,   553,   554,   555,   556,     0,     0,     0,   557,   558,
     559,   560,   561,   562,   563,   564,     0,     0,     0,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   574,     0,
     575,   576,   577,   578,   579,     0,     0,   580,   581,   582,
     583,   584,   585,   586,     0,     0,   587,   588,   589,   590,
     591,   592,   593,   594,   595,     0,   596,   597,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   598,   599,   600,
     601,   602,   603,   604,   605,   606,     0,     0,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   616,   617,   618,
     619,   620,    36,   621,    37,     0,     0,    38,    39,    40,
      41,    42,    43,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    70,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    71,     0,     0,    37,     0,    72,
      38,    39,    40,    41,    42,    43,    44,    45,    73,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,     0,     0,     0,     0,     0,    74,
       0,     0,    75,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    92,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    93,     0,     0,     0,     0,    76,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    77,    37,    78,     0,    38,    39,    40,    41,
      42,    43,    44,    45,     0,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   635,     0,     0,    37,    94,    95,    38,
      39,    40,    41,    42,    43,    44,    45,   636,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   835,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     628,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,    94,    95,    38,    39,    40,    41,    42,
      43,    44,    45,     0,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1097,     0,     0,    37,    94,    95,    38,    39,
      40,    41,    42,    43,    44,    45,   628,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,     0,     0,     0,     0,   259,   260,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   231,   232,   233,     0,     0,   234,
     235,   236,     0,   642,     0,   810,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,    73,
     263,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,   240,   241,   242,     0,
       0,     0,    94,    95,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   264,   265,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    78,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     243,   244,   245,   246,   285,   286,   287,   259,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   231,   232,   233,     0,
       0,   234,   235,   236,     0,   647,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,     0,     0,     0,
       0,     0,   263,   657,   658,     0,     0,   237,   238,   239,
       0,   666,   667,   668,     0,   670,   671,     0,   240,   241,
     242,     0,   677,   678,     0,     0,     0,     0,     0,     0,
       0,     0,   696,     0,     0,     0,   700,   264,   265,   703,
       0,     0,     0,     0,     0,     0,   266,   267,   716,     0,
       0,     0,     0,   727,     0,   729,     0,   268,     0,     0,
       0,     0,     0,     0,     0,     0,   754,   314,   315,     0,
     758,     0,     0,     0,     0,     0,     0,     0,     0,   271,
       0,     0,     0,     0,   775,   776,     0,     0,   781,     0,
       0,     0,     0,     0,     0,     0,   789,   790,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   243,   244,   245,   246,   285,   286,   287,   259,
     260,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   231,   232,
     233,     0,     0,   234,   235,   236,     0,  1032,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   261,   262,     0,
       0,     0,     0,     0,   263,     0,     0,     0,     0,   237,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
     240,   241,   242,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   314,
     315,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   271,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   243,   244,   245,   246,   285,   286,
     287,   259,   260,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     231,   232,   233,     0,     0,   234,   235,   236,     0,  1033,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,     0,     0,     0,     0,     0,   263,     0,     0,     0,
       0,   237,   238,   239,     0,     0,     0,     0,     0,     0,
       0,     0,   240,   241,   242,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   264,   265,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   314,   315,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   271,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   243,   244,   245,   246,
     285,   286,   287,   259,   260,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   231,   232,   233,     0,     0,   234,   235,   236,
       0,  1103,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,   263,     0,
       0,     0,     0,   237,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,   240,   241,   242,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   264,   265,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   314,   315,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   271,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   243,   244,
     245,   246,   285,   286,   287,   259,   260,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   231,   232,   233,     0,     0,   234,
     235,   236,     0,  1197,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
     263,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,   240,   241,   242,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   264,   265,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   314,   315,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     243,   244,   245,   246,   285,   286,   287,   259,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   231,   232,   233,     0,
       0,   234,   235,   236,     0,  1212,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,     0,     0,     0,
       0,     0,   263,     0,     0,     0,     0,   237,   238,   239,
       0,     0,     0,     0,     0,     0,     0,     0,   240,   241,
     242,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   264,   265,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   314,   315,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   271,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   243,   244,   245,   246,   285,   286,   287,   259,
     260,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   231,   232,
     233,     0,     0,   234,   235,   236,     0,  1221,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   261,   262,     0,
       0,     0,     0,     0,   263,     0,     0,     0,     0,   237,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
     240,   241,   242,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   314,
     315,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   271,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   243,   244,   245,   246,   285,   286,
     287,   259,   260,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     231,   232,   233,     0,     0,   234,   235,   236,     0,  1222,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,     0,     0,     0,     0,     0,   263,     0,     0,     0,
       0,   237,   238,   239,     0,     0,     0,     0,     0,     0,
       0,     0,   240,   241,   242,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   264,   265,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   314,   315,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   271,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   243,   244,   245,   246,
     285,   286,   287,   259,   260,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   231,   232,   233,     0,     0,   234,   235,   236,
       0,  1223,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,   263,     0,
       0,     0,     0,   237,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,   240,   241,   242,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   264,   265,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   314,   315,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   271,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   243,   244,
     245,   246,   285,   286,   287,   259,   260,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   231,   232,   233,     0,     0,   234,
     235,   236,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
     263,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,   240,   241,   242,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   264,   265,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     243,   244,   245,   246,   285,   286,   287,   259,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   231,   232,   233,     0,
       0,   234,   235,   236,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,     0,     0,     0,
       0,     0,   263,     0,     0,     0,     0,   237,   238,   239,
       0,     0,     0,     0,     0,     0,     0,     0,   240,   241,
     242,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   264,   265,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   314,   315,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   271,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   243,   244,   245,   246,   285,   286,   287,   259,
     260,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   231,   232,
     233,     0,     0,   234,   235,   236,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   261,   262,     0,
       0,     0,     0,     0,   263,     0,     0,     0,     0,   237,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
     240,   241,   242,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   649,
     315,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   271,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   243,   244,   245,   246,   285,   286,
     287,   259,   260,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     231,   232,   233,     0,     0,   234,   235,   236,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,     0,     0,     0,     0,     0,   263,     0,     0,     0,
       0,   237,   238,   239,     0,     0,     0,     0,     0,     0,
       0,     0,   240,   241,   242,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   264,   265,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   649,   684,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   271,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   243,   244,   245,   246,
     285,   286,   287,   259,   260,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   231,   232,   233,     0,     0,   234,   235,   236,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,   263,     0,
       0,     0,     0,   237,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,   240,   241,   242,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   264,   265,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   447,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   271,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   243,   244,
     245,   246,   285,   286,   287,   450,   451,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   452,   453,   454,     0,     0,   455,
     456,   457,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
     263,     0,     0,     0,     0,   458,   459,   460,     0,     0,
       0,     0,     0,     0,     0,     0,   461,   462,   463,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   264,   265,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   314,   464,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   271,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   272,   450,   451,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     465,   466,   467,   468,   285,   286,   287,   452,   453,   454,
       0,     0,   455,   456,   457,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,   263,     0,     0,     0,     0,   458,   459,
     460,     0,     0,     0,     0,     0,     0,     0,     0,   461,
     462,   463,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   264,   265,
       0,     0,     0,     0,     0,     0,     0,   266,   267,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   314,   840,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     271,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     272,     0,     0,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   465,   466,   467,   468,   285,   286,   287,
     231,   232,   233,     0,     0,   234,   235,   236,     0,  1171,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,     0,     0,     0,     0,     0,   263,     0,     0,     0,
       0,   237,   238,   239,     0,     0,     0,     0,   656,   656,
     656,     0,   240,   241,   242,     0,     0,   656,   656,   656,
       0,   656,   656,     0,     0,     0,     0,     0,   656,   656,
       0,   264,   265,     0,     0,     0,     0,     0,   656,     0,
     266,   267,   656,     0,     0,   656,     0,     0,     0,     0,
       0,   268,     0,     0,   656,     0,     0,     0,     0,   656,
       0,   656,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   656,   271,     0,     0,   656,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     656,   656,     0,   272,   656,     0,     0,     0,     0,     0,
       0,     0,   656,   656,     0,     0,   243,   244,   245,   246
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,    17,    77,    18,   623,    22,    77,   636,    93,   638,
      17,    96,    19,    21,    17,   673,   674,    25,    93,    17,
      93,    96,    93,    96,    21,    96,   840,  1188,    25,   508,
      80,    93,    83,    83,    96,    75,    76,    77,    21,   766,
     131,    93,    25,   161,    96,   162,    21,    27,    28,    29,
      25,    31,   162,  1023,   162,    93,  1026,   162,    96,   213,
     214,   215,   216,     0,    21,   162,    93,    79,    25,    96,
     121,   121,   581,   582,   801,    93,   127,   127,    96,   162,
      89,    90,   173,  1244,   201,    51,    52,    96,   630,   631,
      80,    93,   162,   162,    96,    89,    90,  1044,  1045,   162,
     161,    42,    96,  1050,    80,    10,    15,   118,  1055,  1056,
    1057,    80,   161,   161,    93,  1062,  1063,    96,  1065,   161,
     161,    20,   131,   132,   161,    93,   161,  1074,    96,   161,
     161,   140,   141,   161,    37,   186,   186,   131,   132,   161,
    1087,  1088,   151,    25,    80,    19,   140,   141,   161,    93,
      80,   161,    96,    80,    80,   161,   161,   151,    93,    80,
     161,    96,   161,    80,   173,   161,   161,   646,   208,  1116,
     161,  1118,  1119,   161,    93,   161,   161,    96,    80,   173,
     161,    18,    80,    93,   193,    80,    96,   161,   161,   161,
     161,   161,   511,   512,   513,    80,   675,   161,   817,   193,
     161,   520,   521,   522,    80,   524,   525,   161,   161,   203,
    1024,    80,   531,   532,    80,    80,    80,    80,    80,   538,
     539,   540,   541,    17,    17,    17,   545,    80,    17,   548,
      70,    71,   551,    80,    80,    75,    76,    17,   557,   558,
     559,   560,    80,   562,    80,   564,    80,   726,    80,    80,
     569,   570,    13,   572,    80,    80,   575,    80,    80,    17,
     579,   101,   102,    80,    70,    71,    72,    80,   587,    75,
      76,    77,   112,   113,   593,   594,    80,    80,   597,    80,
      80,    17,    80,    89,    90,    80,   605,   606,    17,    17,
      96,    14,    80,    80,    80,   101,   102,   103,    89,    90,
      17,   620,   621,    80,    80,    96,   112,   113,   114,   154,
     155,   156,   157,   158,   159,   160,    80,   636,    80,   638,
      80,    80,   162,    80,    80,   131,   132,    80,    80,    80,
      80,    80,    80,  1280,   140,   141,    80,    80,    17,    80,
     131,   132,   821,    80,    17,   151,    70,    71,    72,   140,
     141,    75,    76,    77,    80,   161,    25,    22,    80,    80,
     151,  1308,    80,    22,    80,    80,    80,   173,    80,    80,
      17,    80,    80,    80,    80,    80,    80,   101,   102,   103,
      80,    80,   173,    80,    80,    80,    80,   193,   112,   113,
     114,    80,    80,    80,  1023,    80,    80,  1026,    80,    80,
     206,   207,   208,   209,    80,    80,    80,    17,  1066,    80,
      80,    17,    80,    80,    80,    30,    80,  1075,  1076,  1077,
      80,    79,   161,    80,    80,    79,    79,    79,    79,    24,
      16,   506,    25,    79,    70,    71,    72,   161,    79,    75,
      76,    77,    25,    25,    40,    80,    80,   519,    80,   464,
      79,    79,   514,    80,   516,    80,    80,    34,    23,    26,
      79,    79,    43,    79,    36,   101,   102,   103,    80,    80,
      79,    79,    79,    25,    25,   547,   112,   113,   114,    79,
      79,    79,   206,   207,   208,   209,    80,    79,    79,    79,
      35,    80,    32,    28,    25,    80,    80,   505,  1117,    38,
      80,    80,   509,    44,    80,    80,    79,    29,   505,    79,
      33,    80,    80,    41,    80,   577,    80,    80,    80,    80,
      80,    80,   505,    80,    80,    80,    80,   599,   600,    79,
     505,    80,    80,    80,    80,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   616,   630,   631,   619,   505,    79,
      79,   636,    79,   638,    80,   630,   631,   630,   631,   630,
     631,   636,    80,   638,    80,   636,    80,   638,   630,   631,
     206,   207,   208,   209,   636,    79,   638,   649,   630,   631,
      80,    80,    80,    80,   636,    80,   638,    80,   660,    80,
     662,   663,   630,   631,    79,    39,    80,    80,   636,    80,
     638,    80,    80,   630,   631,    80,   622,   679,   625,   636,
     627,   638,   630,   631,    80,   622,    80,   632,   636,   622,
     638,   629,    80,    80,   622,   697,    39,   699,   630,   631,
      80,    80,   629,    80,   636,    80,   638,    80,   710,    80,
      80,   713,   714,   715,    80,    80,   629,    80,    80,    80,
      80,   630,   631,    80,   629,    80,   728,   636,    80,   638,
      80,    31,   630,   631,    80,    80,    80,    45,   636,    80,
     638,    80,   629,    80,    80,    80,   748,    80,    80,    80,
     752,    80,    80,   755,   258,   757,   630,   631,   638,   504,
    1024,  1012,   636,   765,   638,   630,   631,  1093,   595,   771,
     772,   636,   774,   638,  1023,   777,  1094,  1026,   780,  1042,
     782,   630,   631,   785,   786,   787,   788,   636,  1293,   638,
     630,   631,  1306,  1281,  1301,  1053,   636,    96,   638,  1185,
     802,   632,    -1,    -1,   509,    -1,    -1,    -1,   823,   538,
     539,   540,   814,    -1,    70,    -1,    -1,    -1,    -1,   824,
      -1,    -1,   551,    -1,    -1,    -1,    -1,    -1,    84,   558,
     559,   560,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     569,   570,    -1,   572,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   858,    -1,   587,    -1,
      -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,    -1,   871,
      -1,    -1,   874,   875,    -1,   877,   878,   879,   880,    -1,
      -1,   883,    -1,    -1,   886,    -1,   824,    -1,   890,   894,
     892,   620,   621,   831,    -1,    -1,    -1,   824,   900,    -1,
      -1,    -1,   904,    -1,   831,   907,   908,   909,    -1,   911,
     848,   824,   914,    76,    -1,   917,    -1,    -1,   831,   824,
     922,    -1,    -1,    -1,   926,    -1,   831,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   937,    -1,    -1,   940,    -1,
      -1,   943,   944,    -1,   831,   947,    -1,    -1,    -1,    -1,
     952,    -1,   954,    -1,    -1,    -1,   958,   959,   960,    -1,
     962,    -1,    -1,    -1,   966,   967,    -1,   969,    -1,    -1,
     972,    -1,    -1,   975,    -1,   977,    -1,    -1,   980,   981,
     982,   983,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   997,    -1,   999,    -1,    -1,
    1002,    -1,  1007,    -1,    -1,    -1,    -1,    -1,  1023,    -1,
      -1,  1026,    -1,    -1,    -1,    -1,    -1,    -1,  1023,    -1,
      -1,  1026,  1023,    -1,    -1,  1026,    -1,    -1,    -1,    -1,
      -1,  1023,    -1,    -1,  1026,    -1,  1038,    -1,    -1,    -1,
      -1,  1023,    -1,    -1,  1026,    -1,    -1,  1049,    -1,  1051,
    1052,  1053,    -1,    -1,    -1,  1023,    -1,    -1,  1026,  1061,
      -1,    -1,    -1,    -1,    -1,    -1,  1023,    -1,    -1,  1026,
      -1,  1073,    -1,  1011,    -1,  1023,  1078,    -1,  1026,  1081,
    1082,  1083,  1020,  1085,  1011,  1090,    -1,    -1,    -1,  1094,
      -1,  1023,    -1,  1020,  1026,    -1,    -1,    -1,  1011,    -1,
      -1,    -1,    -1,    -1,    -1,  1107,  1011,  1020,    -1,  1111,
    1112,    -1,    -1,  1115,  1023,  1020,    -1,  1026,  1120,    -1,
     539,   540,    -1,    -1,  1011,  1023,  1128,  1129,  1026,    -1,
      -1,    -1,   551,  1020,    -1,    -1,    -1,    -1,    -1,   558,
     559,   560,    -1,    -1,  1146,    -1,  1148,  1149,    -1,  1023,
     569,   570,  1026,   572,  1092,    -1,  1094,    -1,  1023,    -1,
      -1,  1026,    -1,    -1,    -1,  1092,    -1,  1094,   587,    -1,
      -1,    -1,    -1,  1175,  1023,    -1,    -1,  1026,  1180,  1092,
    1182,  1094,    -1,  1023,    -1,    -1,  1026,  1092,    -1,  1094,
      -1,    -1,    -1,  1195,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   620,   621,    -1,    -1,  1092,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1215,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1238,    -1,  1240,    -1,
      -1,  1243,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   508,    -1,    -1,   511,   512,   513,    -1,    -1,
      -1,    -1,  1264,  1265,   520,   521,   522,    -1,   524,   525,
      -1,    -1,    -1,    -1,    -1,   531,   532,  1279,    -1,    -1,
      -1,    -1,   538,   539,   540,   541,    -1,    -1,    -1,   545,
      -1,   523,   548,    -1,   526,   551,    -1,    -1,  1300,    -1,
      -1,   557,   558,   559,   560,    -1,   562,    -1,   564,    -1,
      -1,   543,    -1,   569,   570,    -1,   572,   549,   550,   575,
     552,   553,    -1,   579,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   587,    -1,   565,   566,    -1,    -1,   593,   594,    -1,
      -1,   597,   574,    -1,    -1,    -1,    -1,    -1,    -1,   605,
     606,    -1,    -1,    -1,    -1,    -1,   588,    -1,    -1,   591,
      -1,    -1,    -1,   595,   620,   621,    -1,   530,    -1,    -1,
      -1,   534,   535,   536,   537,   538,   539,   540,    -1,    -1,
      -1,    -1,    -1,   546,    -1,    -1,    -1,    -1,   551,    -1,
     646,    -1,    -1,    -1,    -1,   558,   559,   560,    -1,    -1,
      -1,    -1,    -1,    -1,   567,    -1,   569,   570,    -1,   572,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   675,
     583,   584,    -1,   586,   587,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   617,    -1,    -1,   620,   621,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     726,    -1,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    53,    54,    -1,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    73,    74,    -1,    -1,    -1,    78,    -1,    80,
      81,    82,    -1,    84,    -1,    86,    87,    88,    -1,    -1,
      91,    92,    93,    94,    95,   821,    97,    98,    99,   100,
      -1,    -1,    -1,   104,   105,   106,   107,   108,   109,   110,
     111,    -1,    -1,    -1,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,    -1,   126,   127,   128,   129,   130,
      -1,    -1,   133,   134,   135,   136,   137,   138,   139,    -1,
      -1,   142,   143,   144,   145,   146,   147,   148,   149,   150,
      -1,   152,   153,   154,   155,   156,   157,   158,   159,   160,
      -1,    -1,   163,   164,   165,   166,   167,   168,   169,   170,
     171,    -1,    -1,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   186,   187,    -1,   189,   190,
     191,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    -1,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    73,    74,    -1,    -1,    -1,    78,    -1,    -1,    81,
      82,    -1,    84,    -1,    86,    87,    88,    -1,    -1,    91,
      92,    93,    94,    95,    -1,    97,    98,    99,   100,    -1,
      -1,    -1,   104,   105,   106,   107,   108,   109,   110,   111,
      -1,    -1,    -1,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,    -1,   126,   127,   128,   129,   130,    -1,
      -1,   133,   134,   135,   136,   137,   138,   139,    -1,    -1,
     142,   143,   144,   145,   146,   147,   148,   149,   150,    -1,
     152,   153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   163,   164,   165,   166,   167,   168,   169,   170,   171,
      -1,    -1,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,   184,   185,   186,   187,    -1,   189,   190,   191,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    -1,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    81,    82,
      -1,    84,    -1,    86,    87,    88,    -1,    -1,    91,    92,
      93,    94,    95,    -1,    97,    98,    99,   100,    -1,    -1,
      -1,   104,   105,   106,   107,   108,   109,   110,   111,    -1,
      -1,    -1,   115,   116,   117,   118,   119,   120,   121,   122,
     123,   124,    -1,   126,   127,   128,   129,   130,    -1,    -1,
     133,   134,   135,   136,   137,   138,   139,    -1,    -1,   142,
     143,   144,   145,   146,   147,   148,   149,   150,    -1,   152,
     153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     163,   164,   165,   166,   167,   168,   169,   170,   171,    -1,
      -1,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,   186,   187,    -1,   189,   190,   191,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    -1,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    -1,    -1,    -1,    73,
      74,    -1,    -1,    -1,    78,    -1,    80,    81,    82,    -1,
      84,    -1,    86,    87,    88,    -1,    -1,    91,    92,    93,
      94,    95,    -1,    97,    98,    99,   100,    -1,    -1,    -1,
     104,   105,   106,   107,   108,   109,   110,   111,    -1,    -1,
      -1,   115,   116,   117,   118,   119,   120,   121,   122,   123,
     124,    -1,   126,   127,   128,   129,   130,    -1,    -1,   133,
     134,   135,   136,   137,   138,   139,    -1,    -1,   142,   143,
     144,   145,   146,   147,   148,   149,   150,    -1,   152,   153,
     154,   155,   156,   157,   158,   159,   160,    -1,    -1,   163,
     164,   165,   166,   167,   168,   169,   170,   171,    -1,    -1,
     174,   175,   176,   177,   178,   179,   180,   181,   182,   183,
     184,   185,   186,   187,    -1,   189,   190,     3,     4,     5,
       6,     7,     8,     9,    -1,    11,    12,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      46,    47,    48,    49,    50,    -1,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    -1,    -1,    -1,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    81,    82,    -1,    84,    -1,
      86,    87,    88,    -1,    -1,    91,    92,    93,    -1,    95,
      -1,    97,    98,    99,   100,    -1,    -1,    -1,   104,   105,
     106,   107,   108,   109,   110,   111,    -1,    -1,    -1,   115,
     116,   117,   118,   119,   120,   121,   122,   123,   124,    -1,
     126,   127,   128,   129,   130,    -1,    -1,   133,   134,   135,
     136,   137,   138,   139,    -1,    -1,   142,   143,   144,   145,
     146,   147,   148,   149,   150,    -1,   152,   153,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   163,   164,   165,
     166,   167,   168,   169,   170,   171,    -1,    -1,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,     8,   189,    10,    -1,    -1,    13,    14,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    55,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    80,    -1,    -1,    10,    -1,    85,
      13,    14,    15,    16,    17,    18,    19,    20,    94,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,   125,
      -1,    -1,   128,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    94,    -1,    -1,    -1,    -1,   172,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   188,    10,   190,    -1,    13,    14,    15,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    80,    -1,    -1,    10,   190,   191,    13,
      14,    15,    16,    17,    18,    19,    20,    94,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    10,   190,   191,    13,    14,    15,    16,    17,
      18,    19,    20,    -1,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    -1,    10,   190,   191,    13,    14,
      15,    16,    17,    18,    19,    20,    94,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    -1,    -1,    -1,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    79,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    94,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,   190,   191,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   140,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   161,   162,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   190,    -1,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,
      -1,    -1,    96,   512,   513,    -1,    -1,   101,   102,   103,
      -1,   520,   521,   522,    -1,   524,   525,    -1,   112,   113,
     114,    -1,   531,   532,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   541,    -1,    -1,    -1,   545,   131,   132,   548,
      -1,    -1,    -1,    -1,    -1,    -1,   140,   141,   557,    -1,
      -1,    -1,    -1,   562,    -1,   564,    -1,   151,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   575,   161,   162,    -1,
     579,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,
      -1,    -1,    -1,    -1,   593,   594,    -1,    -1,   597,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   605,   606,    -1,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
     162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    79,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,
      -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,   212,    51,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,
      -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   140,   141,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   161,   162,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   140,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   161,   162,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
     114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   140,   141,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,   162,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
     162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    79,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,
      -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,   212,    51,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,
      -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   140,   141,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   161,   162,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   140,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   161,   162,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,   103,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
     114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   140,   141,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,   162,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,
     102,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
     162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,
      -1,   101,   102,   103,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,   114,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   162,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,   212,    51,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    -1,    -1,    -1,    -1,    -1,    96,    -1,
      -1,    -1,    -1,   101,   102,   103,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,   114,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   140,   141,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   162,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    -1,    -1,    -1,    -1,
      96,    -1,    -1,    -1,    -1,   101,   102,   103,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,   114,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   140,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   161,   162,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   173,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,    51,    52,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,    70,    71,    72,
      -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    -1,
      -1,    -1,    -1,    96,    -1,    -1,    -1,    -1,   101,   102,
     103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,
     113,   114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,   132,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   140,   141,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,   162,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     173,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     193,    -1,    -1,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    79,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      90,    -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,
      -1,   101,   102,   103,    -1,    -1,    -1,    -1,   511,   512,
     513,    -1,   112,   113,   114,    -1,    -1,   520,   521,   522,
      -1,   524,   525,    -1,    -1,    -1,    -1,    -1,   531,   532,
      -1,   131,   132,    -1,    -1,    -1,    -1,    -1,   541,    -1,
     140,   141,   545,    -1,    -1,   548,    -1,    -1,    -1,    -1,
      -1,   151,    -1,    -1,   557,    -1,    -1,    -1,    -1,   562,
      -1,   564,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   575,   173,    -1,    -1,   579,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     593,   594,    -1,   193,   597,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   605,   606,    -1,    -1,   206,   207,   208,   209
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   213,   214,   215,   216,   218,   161,   219,   162,   241,
     162,   428,   162,   423,     0,   162,   220,   242,   429,   424,
     154,   155,   156,   157,   158,   159,   160,   222,   223,   224,
     225,   227,   228,   229,   230,    79,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    80,    85,    94,   125,   128,   172,   188,   190,   243,
     244,   253,   256,   257,   259,   260,   261,   262,   267,   269,
     271,   312,    80,    94,   190,   191,   237,   270,   271,   430,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      73,    74,    78,    80,    81,    82,    84,    86,    87,    88,
      91,    92,    93,    95,    97,    98,    99,   100,   104,   105,
     106,   107,   108,   109,   110,   111,   115,   116,   117,   118,
     119,   120,   121,   122,   123,   124,   126,   127,   128,   129,
     130,   133,   134,   135,   136,   137,   138,   139,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   163,   164,   165,   166,
     167,   168,   169,   170,   171,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   189,
     191,   260,   268,   269,   272,   312,   313,   426,   427,   456,
     162,    70,    71,    72,    75,    76,    77,   101,   102,   103,
     112,   113,   114,   206,   207,   208,   209,   226,   289,   290,
     291,   292,   241,   162,   162,   226,   162,   221,    80,    51,
      52,    89,    90,    96,   131,   132,   140,   141,   151,   161,
     162,   173,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   210,   211,   212,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     449,   450,   451,   453,   161,   162,   294,   296,   300,   301,
     304,   305,   308,   315,   316,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   362,
     363,   364,   365,   366,   367,   368,   371,   372,   373,   383,
     384,   385,   386,   387,   388,   389,   390,   391,   392,   393,
     394,   395,   396,   397,   399,   400,   402,   403,   404,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   417,
     418,   419,   420,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   447,   448,   457,   458,   459,   460,   461,   462,
     463,   464,   465,   468,   469,   470,   471,   472,   473,   474,
     475,   476,   477,   221,   273,   283,   161,   162,   245,   294,
      51,    52,    70,    71,    72,    75,    76,    77,   101,   102,
     103,   112,   113,   114,   162,   206,   207,   208,   209,   235,
     273,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   301,   305,   431,   432,   433,   434,
     435,   431,    70,    71,    75,    76,   101,   102,   112,   113,
     162,   422,   425,    80,   231,    42,    15,   220,   452,   454,
     295,     3,     4,     5,     6,     7,     8,     9,    11,    12,
      46,    47,    48,    49,    50,    53,    54,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    73,    74,    81,    82,    84,    86,    87,    88,    91,
      92,    93,    95,    97,    98,    99,   100,   104,   105,   106,
     107,   108,   109,   110,   111,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   124,   126,   127,   128,   129,   130,
     133,   134,   135,   136,   137,   138,   139,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   152,   153,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   189,   309,    10,   263,   258,   246,    78,    94,   150,
     237,   314,   436,   437,   118,    80,    94,   232,   236,   237,
     226,   273,    79,   449,    80,   455,   456,    79,   296,   161,
     294,   297,   299,   300,   306,   307,   308,   307,   307,   305,
     161,   305,   161,   161,   302,   296,   307,   307,   307,   302,
     307,   307,   302,   161,   161,   161,   221,   307,   307,   161,
     221,   221,   221,   221,   162,   221,   294,   298,   300,   306,
     221,   298,   306,   221,   298,   306,   307,   161,   302,   161,
     307,   221,   296,   307,   302,   302,   221,   298,   306,   302,
     161,   302,   303,   161,   161,   161,   307,   221,   298,   306,
     221,   298,   306,   221,   298,   306,   161,   307,   161,   307,
     302,   302,   221,    89,    90,    96,   131,   132,   140,   141,
     151,   173,   221,   298,   306,   221,   298,   306,   161,   221,
     298,   306,   161,   302,   307,   161,   305,   161,   307,   221,
     406,   406,   406,   221,   221,   161,   221,   221,   298,   306,
     302,   161,   161,   302,   161,   307,   307,   161,   302,   303,
     161,   307,   161,   296,   296,   161,   161,   161,   161,   307,
     307,   296,   296,   296,   296,   296,   296,   296,   296,   296,
     296,   221,   161,   296,   221,   298,   306,   221,   298,   306,
      80,   260,   269,   310,   311,   312,   293,    20,   264,   241,
      80,    83,   121,   127,   186,   247,   248,   252,   254,   255,
     241,   161,   226,   432,   432,    80,   437,   131,   173,   421,
     162,   233,   234,   235,   238,   300,   233,    80,    37,   449,
     296,    80,    80,    80,    80,   296,    80,   296,   296,    80,
      80,    80,    80,    80,    80,    80,    80,    80,   295,   295,
     449,    25,    80,    80,   296,    19,   378,    18,    17,    17,
      17,    80,    80,    17,    80,    80,    17,    80,    80,    80,
     296,    80,   296,    80,    13,   361,    80,    80,    80,    80,
      17,    80,    80,    80,   296,    80,    80,   296,   296,   296,
      80,    17,    80,    80,    17,    80,    80,    17,    80,    80,
     449,    80,   296,    80,    80,    80,    14,   401,    80,    80,
      80,    80,    80,    80,    80,    80,    80,    17,    80,    80,
      17,    80,    80,   296,    17,    80,    80,   296,    80,    80,
     296,    80,   296,    80,    25,    80,    80,    80,    22,    22,
     296,   401,    17,    80,    80,    80,   296,   296,    80,   296,
      80,    80,   296,    80,    80,   296,    80,   296,    80,    80,
     296,   296,   296,   296,    80,    80,    80,    80,    80,    80,
      80,    80,    80,    80,    80,    80,   401,   296,    80,    17,
      80,    80,    17,    80,    80,   296,   293,    30,   265,    79,
     449,   161,   162,   281,   161,   226,   249,   251,   273,    80,
     226,    80,    80,   236,   239,   240,   314,   291,    79,    79,
      79,   296,    79,    79,    79,   296,   296,   296,    24,   374,
     296,   296,   296,   296,   296,   296,   296,   296,   273,    16,
     296,   296,   296,   296,   296,   296,   296,   296,    79,   296,
     296,    25,   296,   296,   296,   296,   296,    79,   296,   296,
     296,   296,   296,    25,   296,   296,   296,   296,   296,   296,
     296,   296,   296,   296,   296,    25,   296,   296,   296,   273,
      40,   266,   226,   246,   250,   226,   234,    80,   240,   234,
      80,    80,    80,    79,    80,    80,    80,    34,   466,    79,
     296,    27,    31,   377,   379,    23,   369,    26,   381,   369,
      43,   370,   370,   370,    79,    79,   296,   370,   296,   296,
     398,   398,    79,   370,   370,   370,    80,    79,   296,   370,
     370,    79,   370,   295,    80,    79,    36,   405,    25,    25,
      79,   296,   370,   295,   295,   295,   296,    79,    79,   296,
     296,   296,    79,   296,    79,   370,   370,   273,    80,   226,
     247,    79,   251,    79,   296,    35,   467,    80,   296,   296,
      32,   375,    28,   380,   296,   370,   293,   370,   370,   296,
      80,    80,    80,    80,    80,    25,    80,    79,   296,   296,
      79,    79,    80,    80,    80,    80,    80,    80,    80,    80,
      80,    80,    79,    80,   296,    38,   296,   296,    80,    80,
      80,    79,    79,    79,    80,    80,    79,    79,    79,    80,
      80,    80,    80,    80,    79,    80,    80,   296,    44,   296,
      33,   382,   296,    29,   466,    80,   467,    80,    80,    80,
     296,    80,    79,    80,    80,    80,    80,    80,    80,    80,
      80,    80,    80,   296,    39,    39,    80,    80,    80,    80,
      80,    80,    80,    80,    80,    80,    80,   296,   296,    41,
     376,   296,   467,    80,    80,    80,    80,    80,   296,   296,
      80,   296,   370,   377,    80,    80,    80,    80,    80,    80,
      45,   375,    80,    80,    80,   296,   382,    80,   376,    80,
     370,    80,    80
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   217,   218,   218,   218,   218,   219,   220,   220,   221,
     222,   222,   222,   222,   222,   222,   222,   223,   224,   225,
     226,   226,   226,   226,   227,   228,   229,   230,   231,   231,
     232,   232,   233,   234,   234,   234,   235,   235,   235,   235,
     235,   235,   235,   235,   235,   235,   235,   235,   235,   235,
     235,   235,   235,   235,   235,   235,   235,   235,   235,   235,
     235,   235,   235,   235,   235,   235,   235,   235,   235,   236,
     237,   237,   237,   238,   239,   239,   240,   240,   241,   242,
     242,   243,   243,   243,   243,   243,   243,   244,   245,   245,
     246,   246,   247,   247,   247,   247,   248,   249,   250,   250,
     251,   251,   252,   252,   253,   254,   254,   255,   256,   257,
     257,   257,   258,   258,   259,   259,   259,   260,   261,   262,
     263,   263,   264,   264,   265,   265,   266,   267,   267,   268,
     268,   268,   268,   268,   268,   268,   269,   270,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   272,   272,
     272,   272,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   289,   289,   289,
     289,   290,   290,   290,   290,   291,   291,   291,   291,   292,
     292,   292,   292,   293,   293,   294,   294,   294,   294,   294,
     294,   294,   294,   294,   294,   294,   294,   294,   294,   294,
     294,   294,   294,   294,   294,   294,   295,   295,   296,   296,
     296,   296,   297,   297,   298,   298,   299,   299,   300,   300,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   302,   303,   304,   304,   305,   306,   307,   307,   308,
     309,   309,   310,   311,   311,   311,   312,   313,   314,   315,
     315,   315,   315,   315,   315,   315,   315,   315,   315,   315,
     315,   315,   315,   315,   315,   315,   315,   315,   315,   316,
     316,   316,   316,   316,   316,   316,   316,   316,   317,   317,
     317,   317,   317,   317,   317,   317,   317,   317,   317,   317,
     317,   317,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   353,
     353,   354,   355,   356,   357,   357,   357,   357,   357,   357,
     357,   357,   358,   359,   360,   361,   361,   362,   363,   364,
     365,   365,   365,   366,   367,   367,   367,   367,   367,   367,
     367,   367,   367,   367,   367,   367,   367,   367,   367,   367,
     367,   367,   367,   367,   367,   367,   368,   369,   369,   370,
     370,   371,   372,   373,   373,   373,   373,   373,   373,   373,
     373,   373,   373,   373,   373,   373,   373,   373,   374,   374,
     375,   375,   376,   376,   377,   377,   378,   378,   379,   379,
     380,   380,   381,   381,   382,   382,   383,   383,   384,   385,
     385,   385,   386,   386,   386,   387,   387,   387,   388,   388,
     388,   389,   389,   389,   390,   390,   390,   391,   391,   391,
     392,   392,   392,   393,   393,   393,   394,   394,   394,   395,
     395,   395,   396,   396,   396,   397,   397,   397,   398,   398,
     398,   399,   400,   401,   401,   402,   403,   404,   405,   405,
     406,   407,   408,   409,   410,   411,   412,   413,   414,   415,
     416,   417,   418,   419,   420,   421,   421,   422,   423,   424,
     424,   425,   425,   425,   425,   425,   425,   425,   425,   426,
     426,   427,   427,   428,   429,   429,   430,   430,   431,   432,
     432,   432,   432,   432,   433,   434,   434,   435,   436,   436,
     437,   437,   438,   438,   438,   438,   438,   438,   438,   439,
     440,   441,   442,   443,   444,   445,   446,   446,   447,   448,
     449,   449,   450,   450,   451,   452,   452,   453,   454,   454,
     455,   456,   456,   456,   456,   456,   456,   457,   457,   457,
     457,   457,   457,   457,   458,   459,   460,   461,   462,   463,
     464,   465,   465,   465,   465,   465,   465,   465,   465,   465,
     465,   466,   466,   467,   467,   468,   469,   470,   471,   472,
     473,   474,   475,   476,   477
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
       1,     1,     1,     1,     1,     1,     0,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     5,     4,     4,     3,     3,     1,     1,     3,
       0,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     4,     4,     4,     7,     4,     4,
       4,     7,     4,     7,     8,     7,     7,     7,     4,     7,
       7,     4,     7,     7,     4,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     1,     1,
       1,     4,     4,     6,     1,     1,     1,     1,     1,     1,
       1,     1,     4,     4,     6,     0,     2,    10,     4,     4,
       9,     4,     4,     4,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     6,     0,     2,     0,
       2,    11,    10,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     2,
       0,     2,     0,     2,     0,     2,     0,     2,     0,     2,
       0,     2,     0,     2,     0,     2,    14,    16,     9,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     0,     1,
       2,     8,     8,     0,     2,     8,     8,     8,     0,     2,
       7,     4,     4,     4,    11,    11,     7,     4,     4,     7,
       8,     8,     8,     4,     4,     1,     1,     4,     3,     0,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     3,     0,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     4,     4,     7,     3,     1,     2,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     6,
       6,     4,     8,     8,     4,     8,     1,     1,     6,     6,
       1,     1,     1,     1,     3,     0,     2,     3,     0,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     4,     4,     4,     4,     4,     4,
       4,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     0,     2,     0,     2,    11,     4,     4,     4,     4,
       4,     4,     4,     4,     4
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
  "MOD", "MONTH", "MULTIPLY", "NE", "NOR", "NORMALIZE_VECTOR", "NOT", "OR",
  "POW", "RADIANS_TO_DEGREES", "\"randVal\"", "\"recordId\"", "REGEX_FIND",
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
  "cosineDistance", "innerProductDistance", "euclideanDistance",
  "normalizeVector", "pow", "round", "sqrt", "subtract", "trunc", "sin",
  "cos", "tan", "sinh", "cosh", "tanh", "asin", "acos", "atan", "asinh",
  "acosh", "atanh", "degreesToRadians", "radiansToDegrees", "boolExprs",
  "and", "or", "not", "arrayExps", "arrayElemAt", "arrayToObject",
  "concatArrays", "asArg", "filter", "first", "in", "indexOfArray",
  "isArray", "stringExps", "concat", "formatArg", "timezoneArg",
  "dateFromString", "dateToString", "dateExps", "hourArg", "minuteArg",
  "secondArg", "millisecondArg", "dayArg", "isoDayOfWeekArg", "isoWeekArg",
  "iso8601Arg", "monthArg", "dateFromParts", "dateToParts", "dayOfMonth",
  "dayOfWeek", "isoDayOfWeek", "dayOfYear", "hour", "month", "week",
  "isoWeek", "isoWeekYear", "year", "second", "millisecond", "minute",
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
       0,   421,   421,   424,   427,   430,   437,   443,   444,   452,
     455,   455,   455,   455,   455,   455,   455,   458,   468,   474,
     484,   484,   484,   484,   488,   493,   498,   504,   523,   526,
     533,   536,   542,   556,   557,   558,   562,   563,   564,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   576,   579,
     582,   585,   588,   591,   594,   597,   600,   603,   606,   609,
     612,   615,   618,   621,   624,   627,   628,   629,   630,   635,
     644,   655,   656,   671,   678,   682,   690,   693,   699,   705,
     708,   715,   716,   719,   720,   721,   722,   725,   734,   735,
     741,   744,   752,   752,   752,   752,   756,   762,   768,   769,
     776,   776,   780,   789,   799,   805,   810,   819,   829,   837,
     838,   839,   842,   845,   852,   852,   852,   855,   861,   867,
     886,   889,   894,   897,   902,   905,   910,   916,   917,   923,
     926,   929,   932,   935,   938,   941,   947,   953,   969,   972,
     975,   978,   981,   984,   987,   990,   993,   996,   999,  1002,
    1005,  1008,  1011,  1014,  1017,  1020,  1023,  1026,  1029,  1032,
    1035,  1038,  1041,  1044,  1047,  1050,  1053,  1056,  1059,  1062,
    1065,  1073,  1076,  1079,  1082,  1085,  1088,  1091,  1094,  1097,
    1100,  1103,  1106,  1109,  1112,  1115,  1118,  1121,  1124,  1127,
    1130,  1133,  1136,  1139,  1142,  1145,  1148,  1151,  1154,  1157,
    1160,  1163,  1166,  1169,  1172,  1175,  1178,  1181,  1184,  1187,
    1190,  1193,  1196,  1199,  1202,  1205,  1208,  1211,  1214,  1217,
    1220,  1223,  1226,  1229,  1232,  1235,  1238,  1241,  1244,  1247,
    1250,  1253,  1256,  1259,  1262,  1265,  1268,  1271,  1274,  1277,
    1280,  1283,  1286,  1289,  1292,  1295,  1298,  1301,  1304,  1307,
    1310,  1313,  1316,  1319,  1322,  1325,  1328,  1331,  1334,  1337,
    1340,  1343,  1346,  1349,  1352,  1355,  1358,  1361,  1364,  1367,
    1370,  1373,  1376,  1379,  1382,  1385,  1388,  1391,  1394,  1397,
    1400,  1403,  1410,  1415,  1418,  1421,  1424,  1427,  1430,  1433,
    1436,  1439,  1445,  1459,  1473,  1479,  1485,  1491,  1497,  1503,
    1509,  1515,  1521,  1527,  1533,  1539,  1545,  1551,  1554,  1557,
    1560,  1566,  1569,  1572,  1575,  1581,  1584,  1587,  1590,  1596,
    1599,  1602,  1605,  1611,  1614,  1620,  1621,  1622,  1623,  1624,
    1625,  1626,  1627,  1628,  1629,  1630,  1631,  1632,  1633,  1634,
    1635,  1636,  1637,  1638,  1639,  1640,  1647,  1648,  1655,  1655,
    1655,  1655,  1659,  1659,  1663,  1663,  1667,  1667,  1671,  1671,
    1675,  1675,  1675,  1675,  1675,  1675,  1675,  1676,  1676,  1676,
    1676,  1681,  1688,  1694,  1698,  1707,  1714,  1719,  1719,  1724,
    1730,  1733,  1740,  1747,  1747,  1747,  1751,  1757,  1763,  1769,
    1769,  1769,  1769,  1769,  1769,  1769,  1769,  1769,  1769,  1769,
    1769,  1769,  1770,  1770,  1770,  1770,  1770,  1770,  1770,  1774,
    1777,  1780,  1783,  1786,  1789,  1792,  1795,  1798,  1803,  1803,
    1803,  1803,  1803,  1803,  1803,  1803,  1803,  1803,  1803,  1803,
    1803,  1804,  1804,  1808,  1815,  1821,  1826,  1831,  1837,  1842,
    1847,  1852,  1858,  1863,  1869,  1878,  1884,  1890,  1896,  1901,
    1907,  1913,  1918,  1924,  1930,  1935,  1940,  1945,  1950,  1955,
    1960,  1965,  1970,  1975,  1980,  1985,  1990,  1995,  2001,  2001,
    2001,  2005,  2012,  2019,  2026,  2026,  2026,  2026,  2026,  2026,
    2026,  2026,  2030,  2037,  2043,  2050,  2053,  2059,  2066,  2072,
    2079,  2084,  2088,  2095,  2101,  2101,  2101,  2101,  2101,  2101,
    2101,  2102,  2102,  2102,  2102,  2102,  2102,  2102,  2102,  2103,
    2103,  2103,  2103,  2103,  2103,  2103,  2107,  2114,  2117,  2123,
    2126,  2133,  2142,  2151,  2151,  2151,  2151,  2151,  2151,  2151,
    2151,  2151,  2152,  2152,  2152,  2152,  2152,  2152,  2156,  2159,
    2165,  2168,  2174,  2177,  2183,  2186,  2192,  2195,  2201,  2204,
    2210,  2213,  2219,  2222,  2228,  2231,  2237,  2243,  2252,  2260,
    2263,  2267,  2273,  2277,  2281,  2287,  2291,  2295,  2301,  2305,
    2309,  2315,  2319,  2323,  2329,  2333,  2337,  2343,  2347,  2351,
    2357,  2361,  2365,  2371,  2375,  2379,  2385,  2389,  2393,  2399,
    2403,  2407,  2413,  2417,  2421,  2427,  2431,  2435,  2441,  2444,
    2447,  2453,  2464,  2475,  2478,  2484,  2492,  2500,  2508,  2511,
    2516,  2525,  2531,  2537,  2543,  2553,  2563,  2570,  2577,  2584,
    2592,  2600,  2608,  2616,  2622,  2628,  2631,  2637,  2643,  2648,
    2651,  2658,  2661,  2664,  2667,  2670,  2673,  2676,  2679,  2684,
    2686,  2696,  2698,  2704,  2723,  2726,  2733,  2736,  2742,  2756,
    2757,  2758,  2759,  2760,  2764,  2770,  2773,  2781,  2788,  2792,
    2800,  2803,  2809,  2809,  2809,  2809,  2809,  2809,  2810,  2814,
    2820,  2826,  2833,  2844,  2855,  2862,  2873,  2873,  2877,  2884,
    2891,  2891,  2895,  2895,  2899,  2905,  2906,  2913,  2919,  2922,
    2929,  2936,  2937,  2938,  2939,  2940,  2941,  2944,  2944,  2944,
    2944,  2944,  2944,  2944,  2946,  2951,  2956,  2961,  2966,  2971,
    2976,  2982,  2983,  2984,  2985,  2986,  2987,  2988,  2989,  2990,
    2991,  2996,  2999,  3006,  3009,  3015,  3025,  3030,  3035,  3040,
    3045,  3050,  3055,  3060,  3065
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
#line 10342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

#line 3069 "/opt/dds/src/mongo/db/cst/grammar.yy"

