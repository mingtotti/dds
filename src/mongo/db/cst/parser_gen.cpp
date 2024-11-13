// A Bison parser, made by GNU Bison 3.7.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2020 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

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
# define YY_SYMBOL_PRINT(Title, Symbol)  YYUSE (Symbol)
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

  /*---------------.
  | symbol kinds.  |
  `---------------*/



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
    YYUSE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YYUSE (yykind);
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
  ParserGen::yypop_ (int n)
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
  ParserGen::yy_pact_value_is_default_ (int yyvalue)
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  ParserGen::yy_table_value_is_error_ (int yyvalue)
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
#line 419 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 422 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 425 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 428 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2327 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 441 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 2341 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 442 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2349 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 450 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2361 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2385 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 15: // stage: project
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 453 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 456 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2409 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 466 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2417 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 472 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2430 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 20: // num: int
#line 482 "/opt/dds/src/mongo/db/cst/grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2436 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 21: // num: long
#line 482 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2442 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 22: // num: double
#line 482 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2448 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 482 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 486 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 491 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2470 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 496 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 502 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 521 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2507 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 524 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2516 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 531 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2524 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 534 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2532 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 540 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2548 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 554 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2554 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 555 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2560 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 556 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2566 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 560 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2572 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 561 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2578 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 562 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2584 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 563 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2590 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 564 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2596 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 565 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2602 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 566 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2608 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 567 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2614 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 568 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2620 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 569 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2626 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 570 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2632 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 571 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 574 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 577 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2656 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 580 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2664 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 583 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2672 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 586 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2680 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 589 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2688 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 592 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2696 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 595 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2704 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 598 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 601 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2720 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 604 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 607 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 610 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2744 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 613 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 616 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 619 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 622 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2794 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 633 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2810 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 642 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2826 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 653 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2832 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 654 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2848 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 669 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2856 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 676 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2865 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 680 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2874 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 688 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2882 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 691 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2890 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 697 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2898 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 703 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 706 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 713 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2921 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 714 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 717 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 718 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2939 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 719 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2945 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 720 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2951 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 723 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2959 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 732 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2965 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 733 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2973 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 739 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 742 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2990 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 750 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2996 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 750 "/opt/dds/src/mongo/db/cst/grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3002 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 750 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3008 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 750 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3014 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 754 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 760 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3030 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 766 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 3036 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 767 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3045 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 774 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3051 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 774 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3057 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3071 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 787 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3083 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 797 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3091 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 803 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3099 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 808 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3110 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 817 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3121 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 827 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3131 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 835 "/opt/dds/src/mongo/db/cst/grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3137 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 836 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3143 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 837 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3149 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 840 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3157 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 843 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 850 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3172 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 850 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3178 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 850 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3184 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 853 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3192 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 859 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3200 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 871 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3216 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 884 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3224 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 887 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3232 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 892 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3240 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 895 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3248 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 900 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3256 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 903 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3264 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 908 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3272 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 914 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3278 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3284 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 921 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 924 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3300 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 927 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3308 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 930 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3316 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 933 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3324 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 936 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3332 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 939 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3340 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 945 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3348 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 951 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 967 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 970 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 973 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 979 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 982 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 985 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 988 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3427 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 991 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 994 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3443 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 997 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3451 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 1000 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3459 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1003 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1006 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3475 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1009 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3483 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1012 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3491 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1015 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1018 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3507 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1021 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3515 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1024 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1027 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3531 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1030 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3539 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1033 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3547 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1036 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3555 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1039 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3563 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1042 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1045 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1048 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3587 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1051 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3595 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1054 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3603 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1057 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3611 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1060 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1063 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3627 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1071 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3635 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1074 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3643 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1077 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3651 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1080 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1083 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1086 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3675 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1089 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3683 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1092 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3691 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1095 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3699 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1098 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3707 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1101 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3715 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1104 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3723 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1107 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1110 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3739 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1113 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3747 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1116 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3755 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1119 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3763 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3771 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1125 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3779 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1128 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3787 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1131 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3795 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1134 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3803 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1137 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3811 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1140 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3819 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1143 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3827 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1146 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3835 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1149 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1152 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1155 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3859 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1158 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3867 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1161 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3875 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1164 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3883 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1167 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1170 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3899 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1173 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3907 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1176 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1179 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3923 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1182 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3931 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1185 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3939 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1188 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3947 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1191 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3955 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1194 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3963 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1197 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 3971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1200 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 3979 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1203 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 3987 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1206 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 3995 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1209 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 4003 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1212 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4011 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1215 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1218 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4027 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1221 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4035 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1224 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4043 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1227 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4051 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1230 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4059 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1233 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4067 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1236 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4075 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1239 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4083 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1242 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4091 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1245 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4099 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1248 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4107 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1251 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4115 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1254 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4123 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1257 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4131 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1260 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4139 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1263 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4147 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1266 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4155 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1269 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4163 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1272 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4171 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1275 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4179 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1278 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4187 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1281 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4195 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1284 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1287 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4211 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1290 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4219 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1293 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4227 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1296 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4235 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1299 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4243 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1302 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1305 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1308 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4267 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1311 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4275 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1314 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4283 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1317 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4291 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1320 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4299 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1323 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4307 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1326 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4315 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1329 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4323 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1332 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4331 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1335 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4339 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1338 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1341 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1344 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1347 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1350 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1353 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1356 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1359 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1362 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1365 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1368 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4427 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1371 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1374 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4443 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1377 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4451 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1380 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4459 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1383 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1386 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4475 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1389 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4483 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1392 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4491 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 279: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE
#line 1395 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistance"};
    }
#line 4499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 280: // string: "string"
#line 1402 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4507 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 281: // string: "geoNearDistance"
#line 1407 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4515 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 282: // string: "geoNearPoint"
#line 1410 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 283: // string: "indexKey"
#line 1413 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4531 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 284: // string: "randVal"
#line 1416 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4539 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 285: // string: "recordId"
#line 1419 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4547 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 286: // string: "searchHighlights"
#line 1422 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4555 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 287: // string: "searchScore"
#line 1425 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4563 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 288: // string: "sortKey"
#line 1428 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 289: // string: "textScore"
#line 1431 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 290: // aggregationFieldPath: "$-prefixed string"
#line 1437 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4595 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 291: // variable: "$$-prefixed string"
#line 1451 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4611 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 292: // binary: "BinData"
#line 1465 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 293: // undefined: "undefined"
#line 1471 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4627 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 294: // objectId: "ObjectID"
#line 1477 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4635 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 295: // date: "Date"
#line 1483 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4643 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 296: // null: "null"
#line 1489 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4651 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 297: // regex: "regex"
#line 1495 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 298: // dbPointer: "dbPointer"
#line 1501 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 299: // javascript: "Code"
#line 1507 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4675 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 300: // symbol: "Symbol"
#line 1513 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4683 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 301: // javascriptWScope: "CodeWScope"
#line 1519 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4691 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 302: // timestamp: "Timestamp"
#line 1525 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4699 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 303: // minKey: "minKey"
#line 1531 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4707 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 304: // maxKey: "maxKey"
#line 1537 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4715 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 305: // int: "arbitrary integer"
#line 1543 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4723 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 306: // int: "zero (int)"
#line 1546 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 307: // int: "1 (int)"
#line 1549 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4739 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 308: // int: "-1 (int)"
#line 1552 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4747 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 309: // long: "arbitrary long"
#line 1558 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4755 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 310: // long: "zero (long)"
#line 1561 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4763 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 311: // long: "1 (long)"
#line 1564 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4771 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 312: // long: "-1 (long)"
#line 1567 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4779 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 313: // double: "arbitrary double"
#line 1573 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4787 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 314: // double: "zero (double)"
#line 1576 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4795 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 315: // double: "1 (double)"
#line 1579 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4803 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 316: // double: "-1 (double)"
#line 1582 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4811 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 317: // decimal: "arbitrary decimal"
#line 1588 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4819 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 318: // decimal: "zero (decimal)"
#line 1591 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4827 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 319: // decimal: "1 (decimal)"
#line 1594 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4835 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 320: // decimal: "-1 (decimal)"
#line 1597 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 321: // bool: "true"
#line 1603 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 322: // bool: "false"
#line 1606 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4859 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 323: // simpleValue: string
#line 1612 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4865 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 324: // simpleValue: aggregationFieldPath
#line 1613 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 325: // simpleValue: variable
#line 1614 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 326: // simpleValue: binary
#line 1615 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4883 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 327: // simpleValue: undefined
#line 1616 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4889 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 328: // simpleValue: objectId
#line 1617 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 329: // simpleValue: date
#line 1618 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4901 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 330: // simpleValue: null
#line 1619 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4907 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 331: // simpleValue: regex
#line 1620 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4913 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 332: // simpleValue: dbPointer
#line 1621 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 333: // simpleValue: javascript
#line 1622 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4925 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 334: // simpleValue: symbol
#line 1623 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4931 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 335: // simpleValue: javascriptWScope
#line 1624 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4937 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 336: // simpleValue: int
#line 1625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 337: // simpleValue: long
#line 1626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4949 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 338: // simpleValue: double
#line 1627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4955 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 339: // simpleValue: decimal
#line 1628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4961 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 340: // simpleValue: bool
#line 1629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4967 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 341: // simpleValue: timestamp
#line 1630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4973 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 342: // simpleValue: minKey
#line 1631 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4979 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 343: // simpleValue: maxKey
#line 1632 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4985 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 344: // expressions: %empty
#line 1639 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 4991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 345: // expressions: expressions expression
#line 1640 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 5000 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 346: // expression: simpleValue
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5006 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 347: // expression: expressionObject
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5012 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 348: // expression: expressionArray
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5018 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 349: // expression: aggregationOperator
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5024 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 350: // nonArrayExpression: simpleValue
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5030 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 351: // nonArrayExpression: nonArrayCompoundExpression
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5036 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 352: // nonArrayNonObjExpression: simpleValue
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5042 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 353: // nonArrayNonObjExpression: aggregationOperator
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5048 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 354: // nonArrayCompoundExpression: expressionObject
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5054 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 355: // nonArrayCompoundExpression: aggregationOperator
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5060 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 356: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5066 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 357: // aggregationOperator: slice
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5072 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 358: // aggregationOperatorWithoutSlice: maths
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5078 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 359: // aggregationOperatorWithoutSlice: boolExprs
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5084 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 360: // aggregationOperatorWithoutSlice: literalEscapes
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5090 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 361: // aggregationOperatorWithoutSlice: compExprs
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5096 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 362: // aggregationOperatorWithoutSlice: typeExpression
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5102 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 363: // aggregationOperatorWithoutSlice: stringExps
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5108 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: setExpression
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5114 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: trig
#line 1668 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5120 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: meta
#line 1668 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: dateExps
#line 1668 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5132 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 368: // aggregationOperatorWithoutSlice: arrayExps
#line 1668 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 369: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1673 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5146 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 370: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1680 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5154 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 371: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1686 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5163 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 372: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1690 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5172 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 373: // expressionArray: "array" expressions "end of array"
#line 1699 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5180 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 374: // expressionSingletonArray: "array" expression "end of array"
#line 1706 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5188 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 375: // singleArgExpression: nonArrayExpression
#line 1711 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5194 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 376: // singleArgExpression: expressionSingletonArray
#line 1711 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5200 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 377: // expressionObject: "object" expressionFields "end of object"
#line 1716 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5208 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 378: // expressionFields: %empty
#line 1722 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5216 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 379: // expressionFields: expressionFields expressionField
#line 1725 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5225 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 380: // expressionField: expressionFieldname expression
#line 1732 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5233 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 381: // expressionFieldname: invariableUserFieldname
#line 1739 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5239 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 382: // expressionFieldname: argAsUserFieldname
#line 1739 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 383: // expressionFieldname: idAsUserFieldname
#line 1739 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 384: // idAsUserFieldname: ID
#line 1743 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 385: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1749 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5267 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 386: // idAsProjectionPath: ID
#line 1755 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5275 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 387: // maths: add
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5281 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 388: // maths: abs
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5287 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 389: // maths: ceil
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5293 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 390: // maths: divide
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5299 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 391: // maths: exponent
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5305 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 392: // maths: floor
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 393: // maths: ln
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5317 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 394: // maths: log
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5323 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 395: // maths: logten
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5329 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 396: // maths: mod
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 397: // maths: multiply
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5341 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 398: // maths: pow
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 399: // maths: round
#line 1761 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5353 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 400: // maths: sqrt
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 401: // maths: subtract
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5365 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 402: // maths: trunc
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 403: // maths: cosineDistance
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5377 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 404: // maths: innerProductDistance
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 405: // meta: "object" META "geoNearDistance" "end of object"
#line 1766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 406: // meta: "object" META "geoNearPoint" "end of object"
#line 1769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 407: // meta: "object" META "indexKey" "end of object"
#line 1772 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 408: // meta: "object" META "randVal" "end of object"
#line 1775 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 409: // meta: "object" META "recordId" "end of object"
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 410: // meta: "object" META "searchHighlights" "end of object"
#line 1781 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5431 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 411: // meta: "object" META "searchScore" "end of object"
#line 1784 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5439 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 412: // meta: "object" META "sortKey" "end of object"
#line 1787 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 413: // meta: "object" META "textScore" "end of object"
#line 1790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5455 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 414: // trig: sin
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5461 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 415: // trig: cos
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 416: // trig: tan
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5473 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 417: // trig: sinh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5479 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 418: // trig: cosh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 419: // trig: tanh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5491 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 420: // trig: asin
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5497 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 421: // trig: acos
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5503 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 422: // trig: atan
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 423: // trig: atan2
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5515 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 424: // trig: asinh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5521 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 425: // trig: acosh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5527 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 426: // trig: atanh
#line 1795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5533 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 427: // trig: degreesToRadians
#line 1796 "/opt/dds/src/mongo/db/cst/grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5539 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 428: // trig: radiansToDegrees
#line 1796 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5545 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 429: // add: "object" ADD expressionArray "end of object"
#line 1800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5554 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 430: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1807 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5563 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 431: // abs: "object" ABS singleArgExpression "end of object"
#line 1813 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 432: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1818 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 433: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1823 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5588 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 434: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5596 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 435: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1834 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5604 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 436: // ln: "object" LN singleArgExpression "end of object"
#line 1839 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5612 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 437: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1844 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 438: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1850 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5629 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 439: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1855 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5638 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 440: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1861 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5650 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 441: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1870 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 442: // innerProductDistance: "object" INNERPRODUCT_DISTANCE "array" expression expression "end of array" "end of object"
#line 1876 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5668 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 443: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1882 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 444: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1888 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5686 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 445: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1894 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5694 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 446: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1899 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5703 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 447: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1905 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 448: // sin: "object" SIN singleArgExpression "end of object"
#line 1911 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5720 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 449: // cos: "object" COS singleArgExpression "end of object"
#line 1916 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 450: // tan: "object" TAN singleArgExpression "end of object"
#line 1921 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 451: // sinh: "object" SINH singleArgExpression "end of object"
#line 1926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5744 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 452: // cosh: "object" COSH singleArgExpression "end of object"
#line 1931 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 453: // tanh: "object" TANH singleArgExpression "end of object"
#line 1936 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 454: // asin: "object" ASIN singleArgExpression "end of object"
#line 1941 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5768 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 455: // acos: "object" ACOS singleArgExpression "end of object"
#line 1946 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 456: // atan: "object" ATAN singleArgExpression "end of object"
#line 1951 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5784 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 457: // asinh: "object" ASINH singleArgExpression "end of object"
#line 1956 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5792 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 458: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 1961 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 459: // atanh: "object" ATANH singleArgExpression "end of object"
#line 1966 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 460: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 1971 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 461: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 1976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5824 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 462: // boolExprs: and
#line 1982 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 463: // boolExprs: or
#line 1982 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5836 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 464: // boolExprs: not
#line 1982 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5842 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 465: // and: "object" AND expressionArray "end of object"
#line 1986 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 466: // or: "object" OR expressionArray "end of object"
#line 1993 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5860 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 467: // not: "object" NOT "array" expression "end of array" "end of object"
#line 2000 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 468: // arrayExps: arrayElemAt
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5875 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 469: // arrayExps: arrayToObject
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5881 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 470: // arrayExps: concatArrays
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 471: // arrayExps: filter
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5893 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 472: // arrayExps: first
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5899 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 473: // arrayExps: in
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5905 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 474: // arrayExps: indexOfArray
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 475: // arrayExps: isArray
#line 2007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5917 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 476: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2011 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 477: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2018 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5934 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 478: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2024 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 5943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 479: // asArg: %empty
#line 2031 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 5951 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 480: // asArg: "as argument" string
#line 2034 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5959 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 481: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2040 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 5968 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 482: // first: "object" FIRST expression "end of object"
#line 2047 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 5976 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 483: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2053 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5985 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 484: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2061 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5994 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 485: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2065 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6003 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 486: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2069 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6012 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 487: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2076 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6020 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 488: // stringExps: concat
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6026 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 489: // stringExps: dateFromString
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6032 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 490: // stringExps: dateToString
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6038 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 491: // stringExps: indexOfBytes
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6044 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 492: // stringExps: indexOfCP
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6050 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 493: // stringExps: ltrim
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6056 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 494: // stringExps: regexFind
#line 2082 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6062 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 495: // stringExps: regexFindAll
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6068 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 496: // stringExps: regexMatch
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6074 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 497: // stringExps: replaceOne
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6080 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 498: // stringExps: replaceAll
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6086 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 499: // stringExps: rtrim
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6092 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 500: // stringExps: split
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6098 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 501: // stringExps: strLenBytes
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6104 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 502: // stringExps: strLenCP
#line 2083 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6110 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 503: // stringExps: strcasecmp
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6116 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 504: // stringExps: substr
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6122 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 505: // stringExps: substrBytes
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6128 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 506: // stringExps: substrCP
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6134 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 507: // stringExps: toLower
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6140 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 508: // stringExps: trim
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6146 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 509: // stringExps: toUpper
#line 2084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6152 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 510: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2088 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6161 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 511: // formatArg: %empty
#line 2095 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6169 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 512: // formatArg: "format argument" expression
#line 2098 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6177 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 513: // timezoneArg: %empty
#line 2104 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6185 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 514: // timezoneArg: "timezone argument" expression
#line 2107 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6193 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 515: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2115 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 516: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2124 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6213 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 517: // dateExps: dateFromParts
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6219 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 518: // dateExps: dateToParts
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6225 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 519: // dateExps: dayOfMonth
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6231 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 520: // dateExps: dayOfWeek
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6237 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 521: // dateExps: dayOfYear
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6243 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 522: // dateExps: hour
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6249 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 523: // dateExps: isoDayOfWeek
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6255 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 524: // dateExps: isoWeek
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6261 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 525: // dateExps: isoWeekYear
#line 2132 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6267 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 526: // dateExps: millisecond
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6273 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 527: // dateExps: minute
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6279 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 528: // dateExps: month
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6285 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 529: // dateExps: second
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6291 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 530: // dateExps: week
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6297 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 531: // dateExps: year
#line 2133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 532: // hourArg: %empty
#line 2137 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 533: // hourArg: "hour argument" expression
#line 2140 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 534: // minuteArg: %empty
#line 2146 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6327 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 535: // minuteArg: "minute argument" expression
#line 2149 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 536: // secondArg: %empty
#line 2155 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6343 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 537: // secondArg: "second argument" expression
#line 2158 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6351 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 538: // millisecondArg: %empty
#line 2164 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 539: // millisecondArg: "millisecond argument" expression
#line 2167 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 540: // dayArg: %empty
#line 2173 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6375 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 541: // dayArg: "day argument" expression
#line 2176 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 542: // isoDayOfWeekArg: %empty
#line 2182 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 543: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2185 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 544: // isoWeekArg: %empty
#line 2191 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 545: // isoWeekArg: "ISO week argument" expression
#line 2194 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 546: // iso8601Arg: %empty
#line 2200 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 547: // iso8601Arg: "ISO 8601 argument" bool
#line 2203 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6431 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 548: // monthArg: %empty
#line 2209 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6439 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 549: // monthArg: "month argument" expression
#line 2212 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 550: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2219 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6457 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 551: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2225 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 552: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2233 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6477 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 553: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2241 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6485 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 554: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2244 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 555: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2248 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 556: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2254 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 557: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2258 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6520 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 558: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2262 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6528 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 559: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2268 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6537 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 560: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2272 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6546 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 561: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2276 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6554 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 562: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2282 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6563 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 563: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2286 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6572 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 564: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2290 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6580 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 565: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2296 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6589 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 566: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2300 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 567: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2304 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 568: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2310 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 569: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2314 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6624 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 570: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2318 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6632 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 571: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2324 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6641 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 572: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2328 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6650 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 573: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2332 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6658 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 574: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2338 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 575: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2342 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6676 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 576: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2346 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6684 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 577: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2352 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 578: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2356 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6702 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 579: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2360 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6710 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 580: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2366 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6719 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 581: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2370 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 582: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2374 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 583: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2380 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6745 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 584: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2384 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6754 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 585: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2388 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6762 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 586: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2394 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6771 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 587: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2398 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 588: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2402 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 589: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2408 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6797 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 590: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2412 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6806 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 591: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2416 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 592: // exprZeroToTwo: %empty
#line 2422 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6822 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 593: // exprZeroToTwo: expression
#line 2425 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 594: // exprZeroToTwo: expression expression
#line 2428 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6838 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 595: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6850 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 596: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2446 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6862 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 597: // charsArg: %empty
#line 2456 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 6870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 598: // charsArg: "chars argument" expression
#line 2459 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6878 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 599: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2465 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6888 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 600: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2473 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6898 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 601: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2481 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6908 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 602: // optionsArg: %empty
#line 2489 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 6916 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 603: // optionsArg: "options argument" expression
#line 2492 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6924 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 604: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2497 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 6936 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 605: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2506 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6944 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 606: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2512 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6952 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 607: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2518 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6960 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 608: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2525 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 6971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 609: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2535 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 6982 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 610: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2544 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 611: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2551 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7000 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 612: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2558 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7009 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 613: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2566 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7018 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 614: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2574 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7027 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 615: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2582 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7036 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 616: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7045 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 617: // toLower: "object" TO_LOWER expression "end of object"
#line 2597 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7053 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 618: // toUpper: "object" TO_UPPER expression "end of object"
#line 2603 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7061 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 619: // metaSortKeyword: "randVal"
#line 2609 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7069 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 620: // metaSortKeyword: "textScore"
#line 2612 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7077 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 621: // metaSort: "object" META metaSortKeyword "end of object"
#line 2618 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7085 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 622: // sortSpecs: "object" specList "end of object"
#line 2624 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7093 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 623: // specList: %empty
#line 2629 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7101 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 624: // specList: specList sortSpec
#line 2632 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7110 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 625: // oneOrNegOne: "1 (int)"
#line 2639 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7118 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 626: // oneOrNegOne: "-1 (int)"
#line 2642 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 627: // oneOrNegOne: "1 (long)"
#line 2645 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7134 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 628: // oneOrNegOne: "-1 (long)"
#line 2648 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7142 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 629: // oneOrNegOne: "1 (double)"
#line 2651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7150 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 630: // oneOrNegOne: "-1 (double)"
#line 2654 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7158 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 631: // oneOrNegOne: "1 (decimal)"
#line 2657 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 632: // oneOrNegOne: "-1 (decimal)"
#line 2660 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7174 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 633: // sortFieldname: valueFieldname
#line 2665 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7182 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 634: // sortFieldname: "fieldname containing dotted path"
#line 2667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7194 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 635: // sortSpec: sortFieldname metaSort
#line 2677 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7202 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 636: // sortSpec: sortFieldname oneOrNegOne
#line 2679 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7210 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 637: // findProject: "object" findProjectFields "end of object"
#line 2685 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7231 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 638: // findProjectFields: %empty
#line 2704 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7239 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 639: // findProjectFields: findProjectFields findProjectField
#line 2707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7248 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 640: // findProjectField: ID topLevelFindProjection
#line 2714 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7256 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 641: // findProjectField: projectionFieldname topLevelFindProjection
#line 2717 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7264 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 642: // topLevelFindProjection: findProjection
#line 2723 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 643: // findProjection: projectionCommon
#line 2737 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7286 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 644: // findProjection: findProjectionObject
#line 2738 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 645: // findProjection: aggregationOperatorWithoutSlice
#line 2739 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 646: // findProjection: findProjectionSlice
#line 2740 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 647: // findProjection: elemMatch
#line 2741 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7310 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 648: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2745 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7318 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 649: // findProjectionSlice: "object" "slice" num "end of object"
#line 2751 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7326 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 650: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2754 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 651: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7343 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 652: // findProjectionObjectFields: findProjectionObjectField
#line 2769 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7352 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 653: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2773 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7361 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 654: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2781 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7369 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 655: // findProjectionObjectField: projectionFieldname findProjection
#line 2784 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7377 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 656: // setExpression: allElementsTrue
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 657: // setExpression: anyElementTrue
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7389 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 658: // setExpression: setDifference
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 659: // setExpression: setEquals
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7401 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 660: // setExpression: setIntersection
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 661: // setExpression: setIsSubset
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7413 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 662: // setExpression: setUnion
#line 2791 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 663: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2795 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7427 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 664: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2801 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 665: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2807 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7444 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 666: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2815 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7456 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 667: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2826 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7468 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 668: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2836 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7477 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 669: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2844 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7489 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 670: // literalEscapes: const
#line 2854 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7495 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 671: // literalEscapes: literal
#line 2854 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7501 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 672: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2858 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7510 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 673: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2865 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7519 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 674: // value: simpleValue
#line 2872 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7525 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 675: // value: compoundValue
#line 2872 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7531 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 676: // compoundValue: valueArray
#line 2876 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7537 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 677: // compoundValue: valueObject
#line 2876 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7543 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 678: // valueArray: "array" values "end of array"
#line 2880 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7551 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 679: // values: %empty
#line 2886 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 7557 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 680: // values: values value
#line 2887 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7566 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 681: // valueObject: "object" valueFields "end of object"
#line 2894 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7574 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 682: // valueFields: %empty
#line 2900 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 683: // valueFields: valueFields valueField
#line 2903 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 684: // valueField: valueFieldname value
#line 2910 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7599 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 685: // valueFieldname: invariableUserFieldname
#line 2917 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7605 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 686: // valueFieldname: stageAsUserFieldname
#line 2918 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7611 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 687: // valueFieldname: argAsUserFieldname
#line 2919 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7617 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 688: // valueFieldname: aggExprAsUserFieldname
#line 2920 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7623 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 689: // valueFieldname: idAsUserFieldname
#line 2921 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7629 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 690: // valueFieldname: elemMatchAsUserFieldname
#line 2922 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7635 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 691: // compExprs: cmp
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7641 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 692: // compExprs: eq
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7647 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 693: // compExprs: gt
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7653 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 694: // compExprs: gte
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 695: // compExprs: lt
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7665 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 696: // compExprs: lte
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7671 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 697: // compExprs: ne
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 698: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2927 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7686 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 699: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2932 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7695 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 700: // gt: "object" GT exprFixedTwoArg "end of object"
#line 2937 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7704 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 701: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 2942 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7713 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 702: // lt: "object" LT exprFixedTwoArg "end of object"
#line 2947 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7722 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 703: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 2952 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 704: // ne: "object" NE exprFixedTwoArg "end of object"
#line 2957 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7740 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 705: // typeExpression: convert
#line 2963 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7746 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 706: // typeExpression: toBool
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 707: // typeExpression: toDate
#line 2965 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7758 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 708: // typeExpression: toDecimal
#line 2966 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 709: // typeExpression: toDouble
#line 2967 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7770 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 710: // typeExpression: toInt
#line 2968 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 711: // typeExpression: toLong
#line 2969 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 712: // typeExpression: toObjectId
#line 2970 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 713: // typeExpression: toString
#line 2971 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7794 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 714: // typeExpression: type
#line 2972 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7800 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 715: // onErrorArg: %empty
#line 2977 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 716: // onErrorArg: "onError argument" expression
#line 2980 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7816 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 717: // onNullArg: %empty
#line 2987 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7824 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 718: // onNullArg: "onNull argument" expression
#line 2990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7832 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 719: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 2997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 720: // toBool: "object" TO_BOOL expression "end of object"
#line 3006 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 721: // toDate: "object" TO_DATE expression "end of object"
#line 3011 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7859 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 722: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3016 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7867 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 723: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3021 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7875 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 724: // toInt: "object" TO_INT expression "end of object"
#line 3026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7883 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 725: // toLong: "object" TO_LONG expression "end of object"
#line 3031 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 726: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3036 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7899 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 727: // toString: "object" TO_STRING expression "end of object"
#line 3041 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7907 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 728: // type: "object" TYPE expression "end of object"
#line 3046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;


#line 7919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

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

    int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        int yychecklim = yylast_ - yyn + 1;
        int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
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


  const short ParserGen::yypact_ninf_ = -1163;

  const short ParserGen::yytable_ninf_ = -543;

  const short
  ParserGen::yypact_[] =
  {
     -35,  -123,  -120,  -112,  -102,    67,   -88, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163,   -12,    18,  2298,   277,  1373,
     -79,  2726,  -120,   -58,   -57,  2726,   -54,    29, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    4251, -1163,  4411, -1163, -1163, -1163,   -54,   280, -1163, -1163,
   -1163, -1163, -1163,   -61,  4891, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163,  5051, -1163, -1163,  5051, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163,   163, -1163, -1163,    32, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163,    68, -1163, -1163,    99,   -88, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163,  2120, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,   110,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    1560, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163,     5, -1163, -1163, -1163,
    2370,  2726,   -34, -1163,  2651,  1934,  2811,  4571,  4571,  4571,
     -31,   -30,   -31,   -28,   -25,  4411,  4571,  4571,  4571,   -25,
    4571,  4571,   -25,   -24,   -10,    -8,   -54,  4571,  4571,    -7,
     -54,   -54,   -54,   -54,  4731,  4731,  4731,  4571,    -5,   -25,
    4571,   -54,  4411,  4571,   -25,   -25,  4731,   -25,    -4,    -1,
       6,     9,  4571,  4731,  4731,  4731,    14,  4571,    26,  4571,
     -25,   -25,   -54,   -38,  4731,  4731,    27,  4731,    36,   -25,
      37,   -31,    40,  4571,   -54,   -54,   -54,   -54,   -54,    43,
     -54,  4731,   -25,    44,    45,   -25,    46,  4571,  4571,    51,
      53,  4571,    55,  4411,  4411,    56,    61,    63,    64,  4571,
    4571,  4411,  4411,  4411,  4411,  4411,  4411,  4411,  4411,  4411,
    4411,   -54,    65,  4411,  4731,  4731,  2652,     1,   104,  -120,
     -52,  -120, -1163,  2672,  5051,  5051,  2475, -1163,  -109, -1163,
    5192, -1163,  5192, -1163,    76,    88, -1163, -1163, -1163, -1163,
    4251, -1163, -1163,  4411, -1163, -1163, -1163, -1163, -1163,    79,
   -1163,    80,    86,   113,  4411,   136,  4411,  4411,   145,   146,
     148,   149,   150,   151,   152,   156,   157, -1163, -1163,  4251,
     122,   160,   164,  4411,   224,   228,   230,   232,  2120,   233,
   -1163,   171, -1163,   172,   238,   176,   177,   241,   179,   180,
     181,  4411,   182,   185,   253,   187,   190,   191,   192,   256,
     196,   197,   198,  4411,   199,   200,  4411,  4411,  4411,   201,
     265,   203,   205,   271,   209,   244,   308,   247,   248,  4251,
     249,  4411,   250,   251,   252,   319,   254,   255,   257,   258,
     259,   260,   261,   263,   264,   328,   266,   267,   334,   272,
     276,  4411,   341,   279,   281,  4411,   282,  4411,   283,  4411,
     284,   311,   285,   291,   292,   338,   352,  4411,   319,   359,
     297,   301,   302,  4411,  4411,   303,  4411,   304,   306,  4411,
     307,   312,  4411,   313,  4411,   314,   315,  4411,  4411,  4411,
    4411,   316,   317,   318,   320,   321,   322,   323,   324,   325,
     326,   331,   332,   319,  4411,   335,   382,   340,   345,   397,
     346,   350, -1163, -1163, -1163, -1163,  4411, -1163, -1163,     1,
     391,   354, -1163,  4251,   287,  -121,   278, -1163, -1163, -1163,
   -1163, -1163,   351,  2726,   355, -1163, -1163, -1163, -1163, -1163,
   -1163,   356,  1747, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
      11, -1163,   360, -1163, -1163, -1163, -1163,   361, -1163,   362,
    4411, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    2971,  3131,   363,  4411, -1163, -1163,  4411,  4411,   414,  4411,
    4411,  4411,  4411, -1163, -1163,  4411, -1163, -1163,  4411, -1163,
   -1163, -1163,  4411, -1163, -1163,   -34,   432, -1163, -1163, -1163,
   -1163,  4411, -1163, -1163, -1163,  4411, -1163, -1163,  4411,  4411,
    4411, -1163,  4411, -1163, -1163,  4411, -1163, -1163,  4411, -1163,
   -1163,   371, -1163,  4411, -1163, -1163, -1163,  4411,   427, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,  4411, -1163,
   -1163,  4411, -1163, -1163,  4411,  4411, -1163, -1163,  4411, -1163,
     374, -1163,  4411, -1163,  4411, -1163, -1163, -1163,  4411,  4411,
    4411,   429,  4411, -1163, -1163, -1163,  4411,  4411, -1163,  4411,
   -1163, -1163,  4411, -1163, -1163,  4411, -1163,  4411, -1163, -1163,
    4411,  4411,  4411,  4411, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163,   431,  4411, -1163,  4411,
   -1163, -1163,  4411, -1163, -1163, -1163, -1163,   -34,   417, -1163,
   -1163,  2726, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    2726, -1163, -1163,  5192,  2547, -1163,  5192,   378, -1163,   379,
     380,   388,   381,   392,   395,   434,   398, -1163,  4411,    90,
     455,   453,   455,   437,   437,   437,   407, -1163,  4411,   437,
    3291,  4411,  4411,   409,   437,   437,   437,   411,   410, -1163,
    4411,   437,   437,   416,   437, -1163,   419,   418,   460,   475,
     476,   423,  4411,   437, -1163, -1163, -1163,  3291,   425,   426,
    4411,  4411,  4411,   428,  4411,   430,   437,   437, -1163,   -34,
     433,  2726,   -36,  5333,   435, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163,  4411,   471,   436, -1163,
    4411,  4411,   478,   480,  4411,   437,     1,   437,   437,  4411,
     438,   439,   440,   446,   486,   447,  3451,  4411,   449,   461,
     459,   462,   463,   464, -1163,   465,   468,   469,   473,   477,
     479,  3611, -1163,   484,  4411,   474,  4411,  4411,   485,   487,
     489,  3771,  3931,  4091,   491,   492,   493,   495,   498,   499,
     500,   506,   509,   510,   514, -1163, -1163,   517,   524, -1163,
   -1163,   526, -1163,  4411,   511, -1163, -1163, -1163,  4411,   482,
    4411,   550, -1163,   434, -1163,   527,   471, -1163,   531,   532,
     535, -1163,  4411,   537, -1163,   539, -1163,   544,   546, -1163,
     548,   552,   553, -1163,   557,   558,   560, -1163,   561,   562,
   -1163, -1163,  4411,   591,   604, -1163,   566,   568,   571,   573,
     576, -1163, -1163,   577,   581,   583, -1163,   585, -1163,   588,
     592, -1163, -1163, -1163, -1163,  4411, -1163,  4411,   630, -1163,
    4411,   471,   594,   596, -1163, -1163, -1163,   598, -1163,   599,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
     600,  4411,  4411, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163,   603, -1163,  4411,   437,   653,   606,
   -1163,   608,   610, -1163, -1163,   613,   618,   619, -1163,   659,
     478,   629, -1163, -1163,   633,   634, -1163,  4411,   482, -1163,
   -1163, -1163,   638,   630,   640,   437, -1163,   644,   647, -1163
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     638,     4,   623,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   384,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   637,     0,    70,    72,     0,    71,   137,   639,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   212,   227,   213,   228,   214,   215,   216,
     268,   197,   385,   622,   179,   198,   273,   274,   199,   180,
     181,   217,   275,   276,   229,   230,   279,   277,   218,   219,
     220,   175,   200,   201,   202,   182,   183,   231,   232,   221,
     222,   203,   223,   204,   184,   177,   176,   205,   269,   233,
     234,   235,   237,   236,   206,   238,   224,   251,   252,   253,
     254,   255,   256,   259,   207,   239,   208,   129,   132,   133,
     134,   135,   131,   130,   242,   240,   241,   243,   244,   245,
     209,   258,   261,   186,   187,   188,   189,   190,   191,   246,
     192,   193,   248,   247,   210,   194,   225,   226,   634,   685,
     686,   687,   688,   689,   690,     0,   624,   633,     0,   320,
     319,   318,   316,   315,   314,   308,   307,   306,   312,   311,
     310,   305,   309,   313,   317,    25,    20,    21,    22,    23,
      26,    28,     0,    24,     9,     0,     7,   322,   321,   281,
     282,   283,   284,   285,   286,   287,   288,   679,   682,   289,
     280,   290,   291,   292,   293,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   323,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   341,
     342,   343,   336,   337,   338,   339,   340,   674,   104,   675,
     676,   677,   344,   378,   346,   118,   349,   356,   357,   348,
     347,   358,   366,   365,   387,   423,   388,   389,   390,   391,
     392,   393,   394,   395,   396,   397,   403,   404,   398,   399,
     400,   401,   402,   414,   415,   416,   417,   418,   419,   420,
     421,   422,   424,   425,   426,   427,   428,   359,   462,   463,
     464,   368,   468,   469,   470,   471,   472,   473,   474,   475,
     363,   488,   489,   490,   367,   517,   518,   519,   520,   523,
     521,   522,   528,   530,   524,   525,   531,   529,   526,   527,
     491,   492,   493,   499,   508,   494,   495,   496,   497,   498,
     500,   501,   502,   503,   504,   505,   506,   507,   509,   364,
     656,   657,   658,   659,   660,   661,   662,   360,   670,   671,
     361,   691,   692,   693,   694,   695,   696,   697,   362,   705,
     706,   707,   708,   709,   710,   711,   712,   713,   714,   120,
     127,   128,   112,    90,    87,    88,    64,    63,    60,    59,
      62,    56,    55,    58,    48,    47,    50,    52,    51,    54,
       0,    49,    53,    57,    61,   643,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    65,    66,    67,
     645,    68,   640,   642,   647,   646,   644,   641,   632,   631,
     630,   629,   626,   625,   628,   627,     0,   635,   636,    18,
       0,     0,     0,     8,     0,     0,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,     0,     0,     0,   122,     0,
       0,     0,   386,     0,     0,     0,     0,   652,     0,    27,
       0,    29,     0,    69,     0,     0,   678,   680,   681,   683,
       0,   373,   345,     0,   350,   375,   351,   355,   376,     0,
     354,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   344,   344,     0,
       0,     0,     0,     0,   540,     0,     0,     0,     9,     0,
     352,     0,   353,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   479,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   597,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   597,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   597,     0,     0,     0,     0,     0,     0,
       0,     0,   377,   381,   382,   379,     0,   383,   121,     0,
     124,   113,    89,     0,     0,     0,     0,    91,    93,    94,
      92,    95,     0,     0,     0,   655,   654,   651,   653,   619,
     620,     0,     0,    30,    32,    33,    34,    35,    31,    17,
       0,   684,     0,   431,   455,   458,   429,     0,   465,     0,
       0,   476,   477,   454,   457,   456,   430,   459,   432,   698,
       0,     0,     0,     0,   449,   452,     0,     0,   532,     0,
       0,     0,     0,   553,   555,     0,   556,   558,     0,   562,
     564,   460,     0,   699,   434,     0,     0,   482,   435,   700,
     701,     0,   565,   567,   483,     0,   485,   486,     0,     0,
       0,   487,     0,   559,   561,     0,   574,   576,     0,   577,
     579,     0,   436,     0,   438,   702,   703,     0,     0,   405,
     406,   407,   408,   409,   410,   411,   412,   413,     0,   586,
     588,     0,   589,   591,     0,     0,   568,   570,     0,   704,
       0,   466,     0,   461,     0,   605,   606,   607,     0,     0,
       0,     0,     0,   583,   585,   665,     0,     0,   668,     0,
     448,   451,     0,   371,   372,     0,   445,     0,   611,   612,
       0,     0,     0,     0,   450,   453,   720,   721,   722,   723,
     724,   725,   617,   726,   727,   618,     0,     0,   728,     0,
     571,   573,     0,   580,   582,   380,   123,     0,     0,   108,
      96,     0,    90,   105,    98,   100,   103,   102,   101,   648,
       0,   649,   621,     0,     0,    74,     0,     0,   374,     0,
       0,     0,     0,     0,     0,   715,     0,   541,     0,   538,
     511,   546,   511,   513,   513,   513,     0,   480,     0,   513,
       0,   592,   592,     0,   513,   513,   513,     0,     0,   598,
       0,   513,   513,     0,   513,   344,     0,     0,   602,     0,
       0,     0,     0,   513,   344,   344,   344,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   513,   513,   125,     0,
       0,     0,     0,     0,     0,    77,    73,    75,    76,    19,
     663,   664,   369,   510,   478,   672,     0,   717,     0,   533,
       0,     0,   534,   544,     0,   513,     0,   513,   513,     0,
       0,     0,     0,     0,     0,     0,     0,   593,     0,     0,
       0,     0,     0,     0,   673,     0,     0,     0,     0,     0,
       0,     0,   467,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   126,   119,     0,    91,    97,
      99,     0,   716,     0,     0,   441,   543,   539,     0,   548,
       0,     0,   512,   715,   547,     0,   717,   514,     0,     0,
       0,   433,     0,     0,   370,     0,   594,     0,     0,   442,
       0,     0,     0,   437,     0,     0,     0,   439,     0,     0,
     443,   603,     0,     0,     0,   444,     0,     0,     0,     0,
       0,   610,   613,     0,     0,     0,   446,     0,   447,     0,
       0,   107,   106,   650,   718,     0,   535,     0,   536,   545,
       0,   717,     0,     0,   554,   557,   563,     0,   566,     0,
     595,   596,   560,   575,   578,   599,   587,   590,   569,   440,
       0,     0,     0,   600,   584,   666,   667,   669,   614,   615,
     616,   601,   572,   581,     0,   549,     0,   513,   538,     0,
     552,     0,     0,   484,   604,     0,     0,     0,   537,     0,
     534,     0,   516,   481,     0,     0,   719,     0,   548,   515,
     609,   608,     0,   536,     0,   513,   550,     0,     0,   551
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1163, -1163, -1163,   454,   732, -1163, -1163, -1163, -1163,    24,
   -1163, -1163, -1163, -1163, -1163, -1163,    96,  -978,  -628,   231,
     -13, -1163, -1163,  -284,   -21, -1163, -1163, -1163, -1163,  -270,
    -349, -1163, -1163, -1163,  -348, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163,     0, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163,     4, -1163,   -11, -1163,   -74, -1163, -1163,   -37,
     -33,   -22,    -3,    20,   -49,    30,   -64,    34,    57,    71,
      87,    91,   -14,     2,    -9,    16,  -608,   655,  -642,   -72,
   -1163,   -91, -1163,  -346,   -62,   207,   147, -1163,   -78,   525,
     763,  4957, -1163, -1163, -1163,     7, -1163,  -822, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    -295,  -969, -1163, -1163, -1163, -1163,  -542,  -553,  -527, -1163,
   -1163, -1163, -1163,  -544, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,  -299,
   -1163, -1163,  -694, -1163, -1163, -1163, -1163,  -533, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
   -1163, -1163,   649,  -545, -1163, -1163, -1163, -1163,   121, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163,
    -471, -1163, -1163, -1163, -1163, -1163, -1163,   243, -1163, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163,  -424, -1162, -1163,
   -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163, -1163
  };

  const short
  ParserGen::yydefgoto_[] =
  {
      -1,     5,     7,    16,   751,    27,    28,    29,    30,  1005,
      31,    32,    33,    34,   500,   631,   833,   834,   465,  1013,
     633,   836,  1014,  1015,     9,    17,    79,    80,   444,   620,
     817,   818,  1006,  1083,  1007,   819,    81,   820,   821,    82,
      83,   619,    84,   219,    86,    87,   618,   810,   998,  1080,
      88,   220,   221,    97,    98,   222,   286,   287,   288,   289,
     290,   291,   292,   293,   294,   295,   296,   297,   298,   299,
     300,   301,   302,   303,   304,   305,   306,   314,   506,   642,
     645,   681,   646,   316,   317,   658,   705,   318,   319,   648,
     649,   320,   616,   805,   806,   223,   224,   625,   321,   322,
     323,   324,   325,   326,   327,   328,   329,   330,   331,   332,
     333,   334,   335,   336,   337,   338,   339,   340,   341,   342,
     343,   344,   345,   346,   347,   348,   349,   350,   351,   352,
     353,   354,   355,   356,   357,   358,   359,   360,   361,   362,
     363,   364,   886,   365,   366,   367,   368,   369,   370,   371,
    1105,  1110,   372,   373,   374,  1029,  1169,  1267,  1102,   868,
    1103,  1171,  1107,  1228,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   388,   389,  1118,
     390,   391,   918,   392,   393,   394,  1135,   752,   395,   396,
     397,   398,   399,   400,   401,   402,   403,   404,   405,   406,
     407,   408,   831,   497,    13,    19,   498,   225,   226,    11,
      18,    99,   482,   483,   484,   485,   486,   626,   627,   409,
     410,   411,   412,   413,   414,   415,   416,   417,   418,   419,
     308,   309,   310,   504,   311,   505,   639,   227,   420,   421,
     422,   423,   424,   425,   426,   427,   428,  1097,  1164,   429,
     430,   431,   432,   433,   434,   435,   436,   437,   438
  };

  const short
  ParserGen::yytable_[] =
  {
     315,   250,   835,   440,   835,    96,    90,   246,    90,   808,
    1016,   246,   248,   441,  1233,   481,   248,    85,   481,   466,
     829,    89,   466,   247,    91,   860,   861,   247,   812,   474,
     813,   480,   474,   637,   480,  1085,     6,   249,  1088,  1002,
       8,   249,   753,   754,   472,   245,   813,   472,    10,   253,
     726,   727,   257,   258,   259,   260,   467,   728,    12,   467,
     468,   261,   830,   468,   951,  1111,  1112,    14,   814,  1269,
    1115,   469,    15,   815,   469,  1121,  1122,  1123,   278,   825,
     826,   228,  1127,  1128,   814,  1130,   232,   233,   234,   815,
     470,   729,   730,   470,  1140,   262,   263,    35,   442,   986,
     731,   732,   251,   252,   264,   265,   254,  1153,  1154,   256,
     501,   733,   499,   471,   502,   266,   471,  1100,  -542,  -542,
     617,  1101,   628,   473,   809,   840,   473,   475,   312,   654,
     475,   656,   816,   734,   657,   667,  1173,   269,  1175,  1176,
      20,    21,    22,    23,    24,    25,    26,   863,   816,   668,
     476,   669,   673,   476,   691,   703,   839,   270,   706,   843,
     844,   647,   647,   647,   477,   707,   845,   477,   708,   841,
     647,   647,   647,   719,   647,   647,     1,     2,     3,     4,
     478,   647,   647,   478,   479,   721,   741,   479,   682,   682,
     682,   647,  1016,   846,   647,   745,   747,   647,   862,   749,
     682,   996,   757,   763,   764,   766,   647,   682,   682,   682,
     769,   647,   772,   647,   774,   777,   848,   243,   682,   682,
     778,   682,   779,   780,   794,   851,   852,   647,   853,   854,
     855,   856,   857,   488,   489,   682,   858,   859,   490,   491,
     864,   647,   647,   867,   865,   647,   869,   870,   911,   871,
     872,   873,   874,   647,   647,   875,   876,   877,   878,   879,
     880,   881,   883,   492,   493,   884,   885,   887,   682,   682,
     888,   889,   890,   891,   494,   495,   892,   893,   894,   896,
     897,   901,   902,   903,   837,   904,   837,    37,   905,   906,
      38,    39,    40,    41,    42,    43,    44,    45,  1279,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,   496,   907,   908,  1297,   909,   910,   912,
     914,   915,   916,   917,   919,   920,   944,   921,   922,   923,
     924,   925,  1000,   926,   927,   928,   929,   930,   229,   230,
     231,   931,   932,   232,   233,   234,   933,    92,   935,   936,
     948,   937,   939,   941,   943,   945,   259,   260,   259,   260,
      93,   946,   947,   261,   949,   261,   952,   953,   235,   236,
     237,   954,   955,   958,   960,   835,   961,   963,   835,   238,
     239,   240,   964,   966,   968,   969,   974,   975,   976,   989,
     977,   978,   979,   980,   981,   982,   983,   262,   263,   262,
     263,   984,   985,  1131,   992,   988,   264,   265,   264,   265,
     990,   997,  1141,  1142,  1143,   991,   993,   266,   635,   266,
     994,  1009,   653,   999,   655,  1011,  1012,  1004,  1028,  1018,
    1019,  1020,  1024,   659,   685,   688,  1001,   624,  1038,   269,
    1047,   269,  1050,  1056,  1062,   700,  1074,  1079,  1089,  1090,
    1091,  1093,   711,   714,   717,    94,    95,  1092,  1096,   270,
     695,   270,  1094,   736,   739,  1095,   743,  1098,  1104,  1106,
    1109,   280,   241,   242,   243,   244,  1113,   246,  1120,  1125,
     760,  1124,   248,   748,    90,  1129,  1134,  1133,  1174,  1132,
    1136,  1137,  1138,   247,  1145,  1146,  1163,  1150,  1170,  1152,
    1168,  1182,  1202,  1156,  1161,  1227,  1165,   249,  1178,  1179,
    1180,   775,   776,   797,   800,   634,  1181,  1183,  1187,   783,
     784,   785,   786,   787,   788,   789,   790,   791,   792,  1189,
    1188,   795,  1190,  1191,  1192,  1193,   481,   481,  1194,  1195,
     466,   466,   481,  1196,   481,  1225,   466,  1197,   466,  1198,
     474,   474,   480,   480,  1200,  1205,   474,  1206,   474,  1207,
    1184,   842,  1211,  1212,  1213,   472,   472,  1214,  1215,  1230,
    1216,   472,   847,   472,   849,   850,  1217,   467,   467,  1218,
    1219,   468,   468,   467,  1220,   467,  1221,   468,   811,   468,
     822,   866,   469,   469,  1222,    90,  1223,  1232,   469,   246,
     469,  1234,  1235,   624,   248,  1236,   803,  1238,  1239,   882,
     804,   470,   470,   807,  1240,   247,  1241,   470,  1242,   470,
    1251,   895,  1243,  1244,   898,   899,   900,  1245,  1246,   249,
    1247,  1248,  1249,  1252,   471,   471,  1253,   824,  1254,   913,
     471,  1255,   471,  1256,   473,   473,  1257,  1258,   475,   475,
     473,  1259,   473,  1260,   475,  1261,   475,   837,  1262,   934,
     837,  1266,  1263,   938,  1270,   940,  1271,   942,  1272,  1273,
    1274,   476,   476,  1277,  1101,   950,  1281,   476,  1282,   476,
    1283,   956,   957,  1284,   959,   477,   477,   962,  1285,  1286,
     965,   477,   967,   477,  1287,   970,   971,   972,   973,  1289,
     503,   478,   478,  1290,  1291,   479,   479,   478,  1294,   478,
    1296,   479,   987,   479,  1298,   307,   663,  1299,   838,   666,
    1087,   632,  1082,  1158,   995,  1160,   771,  1108,  1288,   445,
    1295,  1280,  1008,  1119,  1293,   487,   692,   828,   640,  1231,
       0,   697,   698,     0,   702,   704,     0,     0,   255,     0,
       0,     0,     0,     0,     0,     0,  1003,   723,   724,     0,
       0,     0,     0,     0,     0,     0,   746,     0,  1021,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   762,
       0,  1025,   765,     0,  1026,  1027,   770,  1030,  1031,  1032,
    1033,     0,   246,  1034,     0,     0,  1035,   248,   439,   246,
    1036,  1037,     0,     0,   248,     0,     0,     0,   247,  1039,
       0,     0,     0,  1040,     0,   247,  1041,  1042,  1043,     0,
    1044,  1017,   249,  1045,     0,     0,  1046,     0,     0,   249,
       0,  1048,     0,     0,     0,  1049,     0,  1010,     0,     0,
       0,     0,     0,     0,     0,     0,  1051,     0,     0,  1052,
       0,     0,  1053,  1054,     0,     0,  1055,     0,     0,     0,
    1057,     0,  1058,     0,     0,     0,  1059,  1060,  1061,     0,
    1063,     0,     0,     0,  1064,  1065,     0,  1066,     0,     0,
    1067,     0,     0,  1068,     0,  1069,     0,     0,  1070,  1071,
    1072,  1073,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1075,     0,  1076,     0,     0,
    1077,     0,     0,  1078,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   481,     0,     0,   481,   466,
       0,     0,   466,     0,     0,     0,     0,     0,     0,   474,
       0,     0,   474,     0,     0,     0,  1099,     0,     0,     0,
       0,     0,     0,     0,   472,     0,  1114,   472,  1116,  1117,
    1117,     0,     0,     0,     0,     0,   467,     0,  1126,   467,
     468,     0,     0,   468,     0,     0,     0,   246,     0,     0,
    1139,   469,   248,     0,   469,  1144,   246,     0,  1147,  1148,
    1149,   248,  1151,   247,     0,  1155,     0,     0,     0,  1008,
     470,     0,   247,   470,     0,     0,     0,   249,     0,     0,
       0,     0,     0,     0,  1162,  1081,   249,     0,  1166,  1167,
       0,     0,  1172,   471,  1084,     0,   471,  1177,     0,     0,
       0,     0,     0,   473,  1185,  1186,   473,   475,     0,     0,
     475,     0,     0,     0,     0,     0,     0,     0,     0,   683,
     686,   689,  1201,     0,  1203,  1204,     0,   246,     0,   246,
     476,   701,   248,   476,   248,     0,     0,     0,   712,   715,
     718,     0,     0,   247,   477,   247,     0,   477,     0,   737,
     740,  1224,   744,     0,     0,     0,  1226,   249,  1229,   249,
     478,     0,     0,   478,   479,  1157,   761,   479,     0,     0,
    1237,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1250,     0,     0,     0,     0,     0,     0,     0,     0,   798,
     801,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1264,     0,  1265,     0,     0,  1268,   307,
       0,     0,   644,   644,   644,     0,     0,     0,     0,     0,
       0,   644,   644,   644,     0,   644,   644,     0,     0,  1275,
    1276,     0,   644,   644,     0,     0,     0,     0,     0,   680,
     680,   680,   644,     0,  1278,   644,     0,     0,   644,     0,
       0,   680,     0,     0,     0,     0,     0,   644,   680,   680,
     680,     0,   644,     0,   644,  1292,     0,     0,     0,   680,
     680,     0,   680,     0,     0,     0,     0,     0,   644,     0,
       0,     0,     0,     0,     0,     0,   680,     0,     0,     0,
       0,     0,   644,   644,     0,     0,   644,     0,     0,     0,
       0,     0,     0,     0,   644,   644,     0,     0,   670,     0,
       0,     0,   674,   675,   676,   677,   679,   684,   687,   680,
     680,   651,   652,   694,     0,     0,     0,     0,   699,   660,
     661,   662,     0,   664,   665,   710,   713,   716,     0,     0,
     671,   672,     0,     0,   725,   307,   735,   738,     0,   742,
     690,     0,     0,   693,     0,     0,   696,     0,     0,   755,
     756,     0,   758,   759,     0,   709,     0,     0,     0,     0,
     720,     0,   722,     0,   307,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   750,     0,     0,     0,
       0,     0,     0,   793,     0,     0,   796,   799,     0,     0,
     767,   768,     0,     0,   773,     0,     0,     0,     0,     0,
       0,     0,   781,   782,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   307,     0,   100,   101,   102,   103,
     104,   105,   106,    37,   107,   108,    38,    39,    40,    41,
      42,    43,    44,    45,     0,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,   109,
     110,   111,   112,   113,     0,     0,   114,   115,     0,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,     0,     0,     0,   130,   131,     0,     0,
       0,   132,     0,   133,   134,     0,   135,     0,   136,   137,
     138,     0,     0,   139,   140,   141,    73,   142,   307,   143,
     144,   145,   146,     0,     0,     0,   147,   148,   149,   150,
     151,   152,   153,   154,     0,     0,     0,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,     0,   165,   166,
     167,   168,     0,     0,   169,   170,   171,   172,   173,   174,
     175,     0,     0,   176,   177,   178,   179,   180,   181,   182,
     183,   184,     0,   185,   186,   187,   188,   189,   190,   191,
     192,   193,     0,     0,   194,   195,   196,   197,   198,   199,
     200,   201,   202,     0,     0,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,     0,
     217,    78,   218,   507,   508,   509,   510,   511,   512,   513,
      37,   514,   515,    38,    39,    40,    41,    42,    43,    44,
      45,     0,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,   516,   517,   518,   519,
     520,     0,     0,   521,   522,     0,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
       0,     0,     0,   537,   538,     0,     0,     0,   621,     0,
       0,   539,     0,   540,     0,   541,   542,   543,     0,     0,
     544,   545,   546,   622,   547,     0,   548,   549,   550,   551,
       0,     0,     0,   552,   553,   554,   555,   556,   557,   558,
     559,     0,     0,     0,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,     0,   570,   571,   572,   573,     0,
       0,   574,   575,   576,   577,   578,   579,   580,     0,     0,
     581,   582,   583,   584,   585,   586,   587,   588,   623,     0,
     590,   591,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   592,   593,   594,   595,   596,   597,   598,   599,   600,
       0,     0,   601,   602,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,     0,   615,    94,    95,
     507,   508,   509,   510,   511,   512,   513,    37,   514,   515,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,   516,   517,   518,   519,   520,     0,     0,
     521,   522,     0,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   534,   535,   536,     0,     0,     0,
     537,   538,     0,     0,     0,     0,     0,     0,   539,     0,
     540,     0,   541,   542,   543,     0,     0,   544,   545,   546,
     622,   547,     0,   548,   549,   550,   551,     0,     0,     0,
     552,   553,   554,   555,   556,   557,   558,   559,     0,     0,
       0,   560,   561,   562,   563,   564,   565,   566,   567,   568,
     569,     0,   570,   571,   572,   573,     0,     0,   574,   575,
     576,   577,   578,   579,   580,     0,     0,   581,   582,   583,
     584,   585,   586,   587,   588,   589,     0,   590,   591,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   592,   593,
     594,   595,   596,   597,   598,   599,   600,     0,     0,   601,
     602,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,     0,   615,    94,    95,   100,   101,   102,
     103,   104,   105,   106,    37,   107,   108,    38,    39,    40,
      41,    42,    43,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
     109,   110,   111,   112,   113,     0,     0,   114,   115,     0,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   129,     0,     0,     0,   130,   131,     0,
       0,     0,   132,     0,   638,   134,     0,   135,     0,   136,
     137,   138,     0,     0,   139,   140,   141,    73,   142,     0,
     143,   144,   145,   146,     0,     0,     0,   147,   148,   149,
     150,   151,   152,   153,   154,     0,     0,     0,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,     0,   165,
     166,   167,   168,     0,     0,   169,   170,   171,   172,   173,
     174,   175,     0,     0,   176,   177,   178,   179,   180,   181,
     182,   183,   184,     0,   185,   186,   187,   188,   189,   190,
     191,   192,   193,     0,     0,   194,   195,   196,   197,   198,
     199,   200,   201,   202,     0,     0,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
       0,   217,    78,   507,   508,   509,   510,   511,   512,   513,
       0,   514,   515,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   516,   517,   518,   519,
     520,     0,     0,   521,   522,     0,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
       0,     0,     0,   537,   538,     0,     0,     0,     0,     0,
       0,   539,     0,   540,     0,   541,   542,   543,     0,     0,
     544,   545,   546,     0,   547,     0,   548,   549,   550,   551,
       0,     0,     0,   552,   553,   554,   555,   556,   557,   558,
     559,     0,     0,     0,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,     0,   570,   571,   572,   573,     0,
       0,   574,   575,   576,   577,   578,   579,   580,     0,     0,
     581,   582,   583,   584,   585,   586,   587,   588,   589,     0,
     590,   591,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   592,   593,   594,   595,   596,   597,   598,   599,   600,
       0,     0,   601,   602,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,    36,   615,    37,     0,
       0,    38,    39,    40,    41,    42,    43,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    70,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    71,     0,
      37,     0,    72,    38,    39,    40,    41,    42,    43,    44,
      45,    73,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,     0,     0,     0,     0,
       0,     0,    74,     0,    75,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     629,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   630,     0,     0,     0,     0,    76,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    77,    37,    78,     0,    38,    39,
      40,    41,    42,    43,    44,    45,     0,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   827,     0,    37,    94,    95,
      38,    39,    40,    41,    42,    43,    44,    45,   622,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1086,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     622,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,    94,    95,    38,    39,    40,    41,    42,
      43,    44,    45,     0,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,     0,     0,
       0,     0,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
     636,     0,   802,     0,     0,    94,    95,     0,     0,   259,
     260,     0,   229,   230,   231,    73,   261,   232,   233,   234,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,   235,   236,   237,     0,     0,     0,     0,     0,
     262,   263,     0,   238,   239,   240,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,   229,   230,   231,     0,
     266,   232,   233,   234,     0,     0,     0,     0,     0,     0,
     267,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,   235,   236,   237,     0,
       0,   823,     0,     0,     0,     0,     0,   238,   239,   240,
      78,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   241,   242,   243,   244,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
     641,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
     241,   242,   243,   244,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1022,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1023,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1092,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1184,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1199,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1208,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1209,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
    1210,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     267,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     643,   313,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     643,   678,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   257,   258,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   229,   230,   231,     0,     0,   232,   233,   234,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   235,   236,   237,     0,     0,     0,     0,     0,     0,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   443,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   241,   242,   243,   244,   283,
     284,   285,   446,   447,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   448,   449,   450,     0,     0,   451,   452,   453,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,   261,     0,     0,     0,
       0,   454,   455,   456,     0,     0,     0,     0,     0,     0,
       0,     0,   457,   458,   459,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     262,   263,     0,     0,     0,     0,     0,     0,     0,   264,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     312,   460,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,   446,   447,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   461,   462,   463,   464,   283,
     284,   285,   448,   449,   450,     0,     0,   451,   452,   453,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     259,   260,     0,     0,     0,     0,     0,   261,     0,     0,
       0,     0,   454,   455,   456,     0,     0,     0,     0,     0,
       0,     0,     0,   457,   458,   459,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   262,   263,     0,     0,     0,     0,     0,     0,     0,
     264,   265,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   312,   832,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   269,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   270,     0,     0,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   461,   462,   463,   464,
     283,   284,   285,   229,   230,   231,     0,     0,   232,   233,
     234,     0,  1159,     0,     0,     0,     0,     0,     0,     0,
       0,   259,   260,     0,     0,     0,     0,     0,   261,     0,
       0,     0,     0,   235,   236,   237,     0,     0,     0,     0,
       0,     0,     0,     0,   238,   239,   240,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   262,   263,   650,   650,   650,     0,     0,     0,
       0,   264,   265,   650,   650,   650,     0,   650,   650,     0,
       0,     0,   266,     0,   650,   650,     0,     0,     0,     0,
       0,     0,     0,     0,   650,     0,     0,   650,     0,     0,
     650,     0,     0,     0,   269,     0,     0,     0,     0,   650,
       0,     0,     0,     0,   650,     0,   650,     0,     0,     0,
       0,     0,     0,     0,   270,     0,     0,     0,     0,     0,
     650,     0,     0,     0,     0,     0,     0,   241,   242,   243,
     244,     0,     0,     0,   650,   650,     0,     0,   650,     0,
       0,     0,     0,     0,     0,     0,   650,   650
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,    22,   630,    77,   632,    18,    17,    21,    19,   617,
     832,    25,    21,    77,  1176,    93,    25,    17,    96,    93,
     129,    17,    96,    21,    17,   667,   668,    25,    80,    93,
      82,    93,    96,   504,    96,  1013,   159,    21,  1016,   160,
     160,    25,   575,   576,    93,    21,    82,    96,   160,    25,
      88,    89,    51,    52,    88,    89,    93,    95,   160,    96,
      93,    95,   171,    96,   758,  1034,  1035,     0,   120,  1231,
    1039,    93,   160,   125,    96,  1044,  1045,  1046,   199,   624,
     625,   160,  1051,  1052,   120,  1054,    75,    76,    77,   125,
      93,   129,   130,    96,  1063,   129,   130,    79,   159,   793,
     138,   139,   160,   160,   138,   139,   160,  1076,  1077,    80,
      42,   149,    80,    93,    15,   149,    96,    27,    28,    29,
      10,    31,   117,    93,    20,    37,    96,    93,   159,   159,
      96,   159,   184,   171,   159,   159,  1105,   171,  1107,  1108,
     152,   153,   154,   155,   156,   157,   158,    25,   184,   159,
      93,   159,   159,    96,   159,   159,    80,   191,   159,    80,
      80,   507,   508,   509,    93,   159,    80,    96,   159,   640,
     516,   517,   518,   159,   520,   521,   211,   212,   213,   214,
      93,   527,   528,    96,    93,   159,   159,    96,   534,   535,
     536,   537,  1014,    80,   540,   159,   159,   543,   669,   159,
     546,   809,   159,   159,   159,   159,   552,   553,   554,   555,
     159,   557,   159,   559,   159,   159,    80,   206,   564,   565,
     159,   567,   159,   159,   159,    80,    80,   573,    80,    80,
      80,    80,    80,    70,    71,   581,    80,    80,    75,    76,
      80,   587,   588,    19,    80,   591,    18,    17,   719,    17,
      17,    80,    80,   599,   600,    17,    80,    80,    17,    80,
      80,    80,    80,   100,   101,    80,    13,    80,   614,   615,
      80,    80,    80,    17,   111,   112,    80,    80,    80,    80,
      80,    80,    17,    80,   630,    80,   632,    10,    17,    80,
      13,    14,    15,    16,    17,    18,    19,    20,  1267,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,   160,    80,    17,  1295,    80,    80,    80,
      80,    80,    80,    14,    80,    80,    25,    80,    80,    80,
      80,    80,   813,    80,    80,    17,    80,    80,    70,    71,
      72,    17,    80,    75,    76,    77,    80,    80,    17,    80,
      22,    80,    80,    80,    80,    80,    88,    89,    88,    89,
      93,    80,    80,    95,    22,    95,    17,    80,   100,   101,
     102,    80,    80,    80,    80,  1013,    80,    80,  1016,   111,
     112,   113,    80,    80,    80,    80,    80,    80,    80,    17,
      80,    80,    80,    80,    80,    80,    80,   129,   130,   129,
     130,    80,    80,  1055,    17,    80,   138,   139,   138,   139,
      80,    30,  1064,  1065,  1066,    80,    80,   149,   502,   149,
      80,    80,   510,    79,   512,    80,    80,   159,    24,    79,
      79,    79,    79,   515,   535,   536,   159,   460,    16,   171,
      79,   171,    25,    79,    25,   546,    25,    40,    80,    80,
      80,    80,   553,   554,   555,   188,   189,    79,    34,   191,
     542,   191,    80,   564,   565,    80,   567,    79,    23,    26,
      43,   201,   204,   205,   206,   207,    79,   501,    79,    79,
     581,    80,   501,   571,   505,    79,    36,    79,  1106,    80,
      25,    25,    79,   501,    79,    79,    35,    79,    28,    79,
      32,    25,    38,    80,    79,    33,    80,   501,    80,    80,
      80,   593,   594,   614,   615,   501,    80,    80,    79,   601,
     602,   603,   604,   605,   606,   607,   608,   609,   610,    80,
      79,   613,    80,    80,    80,    80,   624,   625,    80,    80,
     624,   625,   630,    80,   632,    44,   630,    80,   632,    80,
     624,   625,   624,   625,    80,    80,   630,    80,   632,    80,
      79,   643,    80,    80,    79,   624,   625,    79,    79,    29,
      80,   630,   654,   632,   656,   657,    80,   624,   625,    80,
      80,   624,   625,   630,    80,   632,    79,   630,   619,   632,
     621,   673,   624,   625,    80,   616,    80,    80,   630,   623,
     632,    80,    80,   626,   623,    80,   616,    80,    79,   691,
     616,   624,   625,   616,    80,   623,    80,   630,    80,   632,
      39,   703,    80,    80,   706,   707,   708,    80,    80,   623,
      80,    80,    80,    39,   624,   625,    80,   623,    80,   721,
     630,    80,   632,    80,   624,   625,    80,    80,   624,   625,
     630,    80,   632,    80,   630,    80,   632,  1013,    80,   741,
    1016,    41,    80,   745,    80,   747,    80,   749,    80,    80,
      80,   624,   625,    80,    31,   757,    80,   630,    80,   632,
      80,   763,   764,    80,   766,   624,   625,   769,    80,    80,
     772,   630,   774,   632,    45,   777,   778,   779,   780,    80,
     256,   624,   625,    80,    80,   624,   625,   630,    80,   632,
      80,   630,   794,   632,    80,    70,   519,    80,   632,   522,
    1014,   500,  1002,  1082,   806,  1083,   589,  1032,  1280,    84,
    1293,  1268,   816,  1042,  1288,    96,   539,   626,   505,  1173,
      -1,   544,   545,    -1,   547,   548,    -1,    -1,    26,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   815,   560,   561,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   569,    -1,   850,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   582,
      -1,   863,   585,    -1,   866,   867,   589,   869,   870,   871,
     872,    -1,   816,   875,    -1,    -1,   878,   816,    76,   823,
     882,   885,    -1,    -1,   823,    -1,    -1,    -1,   816,   891,
      -1,    -1,    -1,   895,    -1,   823,   898,   899,   900,    -1,
     902,   840,   816,   905,    -1,    -1,   908,    -1,    -1,   823,
      -1,   913,    -1,    -1,    -1,   917,    -1,   823,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   928,    -1,    -1,   931,
      -1,    -1,   934,   935,    -1,    -1,   938,    -1,    -1,    -1,
     942,    -1,   944,    -1,    -1,    -1,   948,   949,   950,    -1,
     952,    -1,    -1,    -1,   956,   957,    -1,   959,    -1,    -1,
     962,    -1,    -1,   965,    -1,   967,    -1,    -1,   970,   971,
     972,   973,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   987,    -1,   989,    -1,    -1,
     992,    -1,    -1,   997,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1013,    -1,    -1,  1016,  1013,
      -1,    -1,  1016,    -1,    -1,    -1,    -1,    -1,    -1,  1013,
      -1,    -1,  1016,    -1,    -1,    -1,  1028,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1013,    -1,  1038,  1016,  1040,  1041,
    1042,    -1,    -1,    -1,    -1,    -1,  1013,    -1,  1050,  1016,
    1013,    -1,    -1,  1016,    -1,    -1,    -1,  1001,    -1,    -1,
    1062,  1013,  1001,    -1,  1016,  1067,  1010,    -1,  1070,  1071,
    1072,  1010,  1074,  1001,    -1,  1079,    -1,    -1,    -1,  1083,
    1013,    -1,  1010,  1016,    -1,    -1,    -1,  1001,    -1,    -1,
      -1,    -1,    -1,    -1,  1096,  1001,  1010,    -1,  1100,  1101,
      -1,    -1,  1104,  1013,  1010,    -1,  1016,  1109,    -1,    -1,
      -1,    -1,    -1,  1013,  1116,  1117,  1016,  1013,    -1,    -1,
    1016,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   534,
     535,   536,  1134,    -1,  1136,  1137,    -1,  1081,    -1,  1083,
    1013,   546,  1081,  1016,  1083,    -1,    -1,    -1,   553,   554,
     555,    -1,    -1,  1081,  1013,  1083,    -1,  1016,    -1,   564,
     565,  1163,   567,    -1,    -1,    -1,  1168,  1081,  1170,  1083,
    1013,    -1,    -1,  1016,  1013,  1081,   581,  1016,    -1,    -1,
    1182,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1202,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   614,
     615,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1225,    -1,  1227,    -1,    -1,  1230,   504,
      -1,    -1,   507,   508,   509,    -1,    -1,    -1,    -1,    -1,
      -1,   516,   517,   518,    -1,   520,   521,    -1,    -1,  1251,
    1252,    -1,   527,   528,    -1,    -1,    -1,    -1,    -1,   534,
     535,   536,   537,    -1,  1266,   540,    -1,    -1,   543,    -1,
      -1,   546,    -1,    -1,    -1,    -1,    -1,   552,   553,   554,
     555,    -1,   557,    -1,   559,  1287,    -1,    -1,    -1,   564,
     565,    -1,   567,    -1,    -1,    -1,    -1,    -1,   573,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   581,    -1,    -1,    -1,
      -1,    -1,   587,   588,    -1,    -1,   591,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   599,   600,    -1,    -1,   526,    -1,
      -1,    -1,   530,   531,   532,   533,   534,   535,   536,   614,
     615,   508,   509,   541,    -1,    -1,    -1,    -1,   546,   516,
     517,   518,    -1,   520,   521,   553,   554,   555,    -1,    -1,
     527,   528,    -1,    -1,   562,   640,   564,   565,    -1,   567,
     537,    -1,    -1,   540,    -1,    -1,   543,    -1,    -1,   577,
     578,    -1,   580,   581,    -1,   552,    -1,    -1,    -1,    -1,
     557,    -1,   559,    -1,   669,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   573,    -1,    -1,    -1,
      -1,    -1,    -1,   611,    -1,    -1,   614,   615,    -1,    -1,
     587,   588,    -1,    -1,   591,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   599,   600,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   719,    -1,     3,     4,     5,     6,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    -1,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    -1,    -1,    -1,    73,    74,    -1,    -1,
      -1,    78,    -1,    80,    81,    -1,    83,    -1,    85,    86,
      87,    -1,    -1,    90,    91,    92,    93,    94,   813,    96,
      97,    98,    99,    -1,    -1,    -1,   103,   104,   105,   106,
     107,   108,   109,   110,    -1,    -1,    -1,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,    -1,   125,   126,
     127,   128,    -1,    -1,   131,   132,   133,   134,   135,   136,
     137,    -1,    -1,   140,   141,   142,   143,   144,   145,   146,
     147,   148,    -1,   150,   151,   152,   153,   154,   155,   156,
     157,   158,    -1,    -1,   161,   162,   163,   164,   165,   166,
     167,   168,   169,    -1,    -1,   172,   173,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,    -1,
     187,   188,   189,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    -1,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    73,    74,    -1,    -1,    -1,    78,    -1,
      -1,    81,    -1,    83,    -1,    85,    86,    87,    -1,    -1,
      90,    91,    92,    93,    94,    -1,    96,    97,    98,    99,
      -1,    -1,    -1,   103,   104,   105,   106,   107,   108,   109,
     110,    -1,    -1,    -1,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,    -1,   125,   126,   127,   128,    -1,
      -1,   131,   132,   133,   134,   135,   136,   137,    -1,    -1,
     140,   141,   142,   143,   144,   145,   146,   147,   148,    -1,
     150,   151,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   162,   163,   164,   165,   166,   167,   168,   169,
      -1,    -1,   172,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   185,    -1,   187,   188,   189,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    -1,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    81,    -1,
      83,    -1,    85,    86,    87,    -1,    -1,    90,    91,    92,
      93,    94,    -1,    96,    97,    98,    99,    -1,    -1,    -1,
     103,   104,   105,   106,   107,   108,   109,   110,    -1,    -1,
      -1,   114,   115,   116,   117,   118,   119,   120,   121,   122,
     123,    -1,   125,   126,   127,   128,    -1,    -1,   131,   132,
     133,   134,   135,   136,   137,    -1,    -1,   140,   141,   142,
     143,   144,   145,   146,   147,   148,    -1,   150,   151,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,   162,
     163,   164,   165,   166,   167,   168,   169,    -1,    -1,   172,
     173,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,    -1,   187,   188,   189,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    -1,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    -1,    -1,    -1,    73,    74,    -1,
      -1,    -1,    78,    -1,    80,    81,    -1,    83,    -1,    85,
      86,    87,    -1,    -1,    90,    91,    92,    93,    94,    -1,
      96,    97,    98,    99,    -1,    -1,    -1,   103,   104,   105,
     106,   107,   108,   109,   110,    -1,    -1,    -1,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   123,    -1,   125,
     126,   127,   128,    -1,    -1,   131,   132,   133,   134,   135,
     136,   137,    -1,    -1,   140,   141,   142,   143,   144,   145,
     146,   147,   148,    -1,   150,   151,   152,   153,   154,   155,
     156,   157,   158,    -1,    -1,   161,   162,   163,   164,   165,
     166,   167,   168,   169,    -1,    -1,   172,   173,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
      -1,   187,   188,     3,     4,     5,     6,     7,     8,     9,
      -1,    11,    12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    46,    47,    48,    49,
      50,    -1,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    81,    -1,    83,    -1,    85,    86,    87,    -1,    -1,
      90,    91,    92,    -1,    94,    -1,    96,    97,    98,    99,
      -1,    -1,    -1,   103,   104,   105,   106,   107,   108,   109,
     110,    -1,    -1,    -1,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,    -1,   125,   126,   127,   128,    -1,
      -1,   131,   132,   133,   134,   135,   136,   137,    -1,    -1,
     140,   141,   142,   143,   144,   145,   146,   147,   148,    -1,
     150,   151,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   162,   163,   164,   165,   166,   167,   168,   169,
      -1,    -1,   172,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   185,     8,   187,    10,    -1,
      -1,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    55,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,
      10,    -1,    84,    13,    14,    15,    16,    17,    18,    19,
      20,    93,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,   124,    -1,   126,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    93,    -1,    -1,    -1,    -1,   170,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   186,    10,   188,    -1,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    80,    -1,    10,   188,   189,
      13,    14,    15,    16,    17,    18,    19,    20,    93,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    10,   188,   189,    13,    14,    15,    16,    17,
      18,    19,    20,    -1,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      -1,    -1,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    80,    -1,    -1,   188,   189,    -1,    -1,    88,
      89,    -1,    70,    71,    72,    93,    95,    75,    76,    77,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,   111,   112,   113,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
     149,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,   100,   101,   102,    -1,
      -1,   159,    -1,    -1,    -1,    -1,    -1,   111,   112,   113,
     188,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   204,   205,   206,   207,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
     204,   205,   206,   207,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   191,    51,    52,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,
      -1,    -1,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   111,   112,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   129,   130,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,   139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   159,   160,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   171,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   191,    -1,    -1,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,
      -1,    -1,    -1,   100,   101,   102,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   111,   112,   113,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   129,   130,   507,   508,   509,    -1,    -1,    -1,
      -1,   138,   139,   516,   517,   518,    -1,   520,   521,    -1,
      -1,    -1,   149,    -1,   527,   528,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   537,    -1,    -1,   540,    -1,    -1,
     543,    -1,    -1,    -1,   171,    -1,    -1,    -1,    -1,   552,
      -1,    -1,    -1,    -1,   557,    -1,   559,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   191,    -1,    -1,    -1,    -1,    -1,
     573,    -1,    -1,    -1,    -1,    -1,    -1,   204,   205,   206,
     207,    -1,    -1,    -1,   587,   588,    -1,    -1,   591,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   599,   600
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   211,   212,   213,   214,   216,   159,   217,   160,   239,
     160,   424,   160,   419,     0,   160,   218,   240,   425,   420,
     152,   153,   154,   155,   156,   157,   158,   220,   221,   222,
     223,   225,   226,   227,   228,    79,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    80,    84,    93,   124,   126,   170,   186,   188,   241,
     242,   251,   254,   255,   257,   258,   259,   260,   265,   267,
     269,   310,    80,    93,   188,   189,   235,   268,   269,   426,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      73,    74,    78,    80,    81,    83,    85,    86,    87,    90,
      91,    92,    94,    96,    97,    98,    99,   103,   104,   105,
     106,   107,   108,   109,   110,   114,   115,   116,   117,   118,
     119,   120,   121,   122,   123,   125,   126,   127,   128,   131,
     132,   133,   134,   135,   136,   137,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   172,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   187,   189,   258,
     266,   267,   270,   310,   311,   422,   423,   452,   160,    70,
      71,    72,    75,    76,    77,   100,   101,   102,   111,   112,
     113,   204,   205,   206,   207,   224,   287,   288,   289,   290,
     239,   160,   160,   224,   160,   219,    80,    51,    52,    88,
      89,    95,   129,   130,   138,   139,   149,   159,   160,   171,
     191,   192,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   208,   209,   210,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   445,   446,
     447,   449,   159,   160,   292,   294,   298,   299,   302,   303,
     306,   313,   314,   315,   316,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   358,   359,   360,   361,   362,
     363,   364,   367,   368,   369,   379,   380,   381,   382,   383,
     384,   385,   386,   387,   388,   389,   390,   391,   392,   393,
     395,   396,   398,   399,   400,   403,   404,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     453,   454,   455,   456,   457,   458,   459,   460,   461,   464,
     465,   466,   467,   468,   469,   470,   471,   472,   473,   219,
     271,   281,   159,   160,   243,   292,    51,    52,    70,    71,
      72,    75,    76,    77,   100,   101,   102,   111,   112,   113,
     160,   204,   205,   206,   207,   233,   271,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     299,   303,   427,   428,   429,   430,   431,   427,    70,    71,
      75,    76,   100,   101,   111,   112,   160,   418,   421,    80,
     229,    42,    15,   218,   448,   450,   293,     3,     4,     5,
       6,     7,     8,     9,    11,    12,    46,    47,    48,    49,
      50,    53,    54,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    73,    74,    81,
      83,    85,    86,    87,    90,    91,    92,    94,    96,    97,
      98,    99,   103,   104,   105,   106,   107,   108,   109,   110,
     114,   115,   116,   117,   118,   119,   120,   121,   122,   123,
     125,   126,   127,   128,   131,   132,   133,   134,   135,   136,
     137,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     150,   151,   161,   162,   163,   164,   165,   166,   167,   168,
     169,   172,   173,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   187,   307,    10,   261,   256,
     244,    78,    93,   148,   235,   312,   432,   433,   117,    80,
      93,   230,   234,   235,   224,   271,    79,   445,    80,   451,
     452,    79,   294,   159,   292,   295,   297,   298,   304,   305,
     306,   305,   305,   303,   159,   303,   159,   159,   300,   294,
     305,   305,   305,   300,   305,   305,   300,   159,   159,   159,
     219,   305,   305,   159,   219,   219,   219,   219,   160,   219,
     292,   296,   298,   304,   219,   296,   304,   219,   296,   304,
     305,   159,   300,   305,   219,   294,   305,   300,   300,   219,
     296,   304,   300,   159,   300,   301,   159,   159,   159,   305,
     219,   296,   304,   219,   296,   304,   219,   296,   304,   159,
     305,   159,   305,   300,   300,   219,    88,    89,    95,   129,
     130,   138,   139,   149,   171,   219,   296,   304,   219,   296,
     304,   159,   219,   296,   304,   159,   300,   159,   303,   159,
     305,   219,   402,   402,   402,   219,   219,   159,   219,   219,
     296,   304,   300,   159,   159,   300,   159,   305,   305,   159,
     300,   301,   159,   305,   159,   294,   294,   159,   159,   159,
     159,   305,   305,   294,   294,   294,   294,   294,   294,   294,
     294,   294,   294,   219,   159,   294,   219,   296,   304,   219,
     296,   304,    80,   258,   267,   308,   309,   310,   291,    20,
     262,   239,    80,    82,   120,   125,   184,   245,   246,   250,
     252,   253,   239,   159,   224,   428,   428,    80,   433,   129,
     171,   417,   160,   231,   232,   233,   236,   298,   231,    80,
      37,   445,   294,    80,    80,    80,    80,   294,    80,   294,
     294,    80,    80,    80,    80,    80,    80,    80,    80,    80,
     293,   293,   445,    25,    80,    80,   294,    19,   374,    18,
      17,    17,    17,    80,    80,    17,    80,    80,    17,    80,
      80,    80,   294,    80,    80,    13,   357,    80,    80,    80,
      80,    17,    80,    80,    80,   294,    80,    80,   294,   294,
     294,    80,    17,    80,    80,    17,    80,    80,    17,    80,
      80,   445,    80,   294,    80,    80,    80,    14,   397,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    17,    80,
      80,    17,    80,    80,   294,    17,    80,    80,   294,    80,
     294,    80,   294,    80,    25,    80,    80,    80,    22,    22,
     294,   397,    17,    80,    80,    80,   294,   294,    80,   294,
      80,    80,   294,    80,    80,   294,    80,   294,    80,    80,
     294,   294,   294,   294,    80,    80,    80,    80,    80,    80,
      80,    80,    80,    80,    80,    80,   397,   294,    80,    17,
      80,    80,    17,    80,    80,   294,   291,    30,   263,    79,
     445,   159,   160,   279,   159,   224,   247,   249,   271,    80,
     224,    80,    80,   234,   237,   238,   312,   289,    79,    79,
      79,   294,    79,    79,    79,   294,   294,   294,    24,   370,
     294,   294,   294,   294,   294,   294,   294,   271,    16,   294,
     294,   294,   294,   294,   294,   294,   294,    79,   294,   294,
      25,   294,   294,   294,   294,   294,    79,   294,   294,   294,
     294,   294,    25,   294,   294,   294,   294,   294,   294,   294,
     294,   294,   294,   294,    25,   294,   294,   294,   271,    40,
     264,   224,   244,   248,   224,   232,    80,   238,   232,    80,
      80,    80,    79,    80,    80,    80,    34,   462,    79,   294,
      27,    31,   373,   375,    23,   365,    26,   377,   365,    43,
     366,   366,   366,    79,   294,   366,   294,   294,   394,   394,
      79,   366,   366,   366,    80,    79,   294,   366,   366,    79,
     366,   293,    80,    79,    36,   401,    25,    25,    79,   294,
     366,   293,   293,   293,   294,    79,    79,   294,   294,   294,
      79,   294,    79,   366,   366,   271,    80,   224,   245,    79,
     249,    79,   294,    35,   463,    80,   294,   294,    32,   371,
      28,   376,   294,   366,   291,   366,   366,   294,    80,    80,
      80,    80,    25,    80,    79,   294,   294,    79,    79,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    80,    79,
      80,   294,    38,   294,   294,    80,    80,    80,    79,    79,
      79,    80,    80,    79,    79,    79,    80,    80,    80,    80,
      80,    79,    80,    80,   294,    44,   294,    33,   378,   294,
      29,   462,    80,   463,    80,    80,    80,   294,    80,    79,
      80,    80,    80,    80,    80,    80,    80,    80,    80,    80,
     294,    39,    39,    80,    80,    80,    80,    80,    80,    80,
      80,    80,    80,    80,   294,   294,    41,   372,   294,   463,
      80,    80,    80,    80,    80,   294,   294,    80,   294,   366,
     373,    80,    80,    80,    80,    80,    80,    45,   371,    80,
      80,    80,   294,   378,    80,   372,    80,   366,    80,    80
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   215,   216,   216,   216,   216,   217,   218,   218,   219,
     220,   220,   220,   220,   220,   220,   220,   221,   222,   223,
     224,   224,   224,   224,   225,   226,   227,   228,   229,   229,
     230,   230,   231,   232,   232,   232,   233,   233,   233,   233,
     233,   233,   233,   233,   233,   233,   233,   233,   233,   233,
     233,   233,   233,   233,   233,   233,   233,   233,   233,   233,
     233,   233,   233,   233,   233,   233,   233,   233,   233,   234,
     235,   235,   235,   236,   237,   237,   238,   238,   239,   240,
     240,   241,   241,   241,   241,   241,   241,   242,   243,   243,
     244,   244,   245,   245,   245,   245,   246,   247,   248,   248,
     249,   249,   250,   250,   251,   252,   252,   253,   254,   255,
     255,   255,   256,   256,   257,   257,   257,   258,   259,   260,
     261,   261,   262,   262,   263,   263,   264,   265,   265,   266,
     266,   266,   266,   266,   266,   266,   267,   268,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   270,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   287,   287,   287,   288,
     288,   288,   288,   289,   289,   289,   289,   290,   290,   290,
     290,   291,   291,   292,   292,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   292,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   293,   293,   294,   294,   294,   294,
     295,   295,   296,   296,   297,   297,   298,   298,   299,   299,
     299,   299,   299,   299,   299,   299,   299,   299,   299,   300,
     301,   302,   302,   303,   304,   305,   305,   306,   307,   307,
     308,   309,   309,   309,   310,   311,   312,   313,   313,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   313,   313,   313,   314,   314,   314,   314,   314,
     314,   314,   314,   314,   315,   315,   315,   315,   315,   315,
     315,   315,   315,   315,   315,   315,   315,   315,   315,   316,
     317,   318,   319,   320,   321,   322,   323,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   340,   341,   342,   343,   344,   345,   346,
     347,   348,   349,   349,   349,   350,   351,   352,   353,   353,
     353,   353,   353,   353,   353,   353,   354,   355,   356,   357,
     357,   358,   359,   360,   361,   361,   361,   362,   363,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   363,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   363,   363,
     364,   365,   365,   366,   366,   367,   368,   369,   369,   369,
     369,   369,   369,   369,   369,   369,   369,   369,   369,   369,
     369,   369,   370,   370,   371,   371,   372,   372,   373,   373,
     374,   374,   375,   375,   376,   376,   377,   377,   378,   378,
     379,   379,   380,   381,   381,   381,   382,   382,   382,   383,
     383,   383,   384,   384,   384,   385,   385,   385,   386,   386,
     386,   387,   387,   387,   388,   388,   388,   389,   389,   389,
     390,   390,   390,   391,   391,   391,   392,   392,   392,   393,
     393,   393,   394,   394,   394,   395,   396,   397,   397,   398,
     399,   400,   401,   401,   402,   403,   404,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   417,
     417,   418,   419,   420,   420,   421,   421,   421,   421,   421,
     421,   421,   421,   422,   422,   423,   423,   424,   425,   425,
     426,   426,   427,   428,   428,   428,   428,   428,   429,   430,
     430,   431,   432,   432,   433,   433,   434,   434,   434,   434,
     434,   434,   434,   435,   436,   437,   438,   439,   440,   441,
     442,   442,   443,   444,   445,   445,   446,   446,   447,   448,
     448,   449,   450,   450,   451,   452,   452,   452,   452,   452,
     452,   453,   453,   453,   453,   453,   453,   453,   454,   455,
     456,   457,   458,   459,   460,   461,   461,   461,   461,   461,
     461,   461,   461,   461,   461,   462,   462,   463,   463,   464,
     465,   466,   467,   468,   469,   470,   471,   472,   473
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
       1,     1,     1,     1,     0,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       5,     4,     4,     3,     3,     1,     1,     3,     0,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       4,     4,     4,     7,     4,     4,     4,     7,     4,     7,
       8,     7,     7,     7,     7,     4,     7,     7,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     1,     1,     1,     4,     4,     6,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     4,     6,     0,
       2,    10,     4,     4,     9,     4,     4,     4,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       6,     0,     2,     0,     2,    11,    10,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     2,     0,     2,     0,     2,     0,     2,
       0,     2,     0,     2,     0,     2,     0,     2,     0,     2,
      14,    16,     9,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     0,     1,     2,     8,     8,     0,     2,     8,
       8,     8,     0,     2,     7,     4,     4,     4,    11,    11,
       7,     4,     4,     7,     8,     8,     8,     4,     4,     1,
       1,     4,     3,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     3,     0,     2,
       2,     2,     1,     1,     1,     1,     1,     1,     4,     4,
       7,     3,     1,     2,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     6,     6,     4,     8,     8,     4,     8,
       1,     1,     6,     6,     1,     1,     1,     1,     3,     0,
       2,     3,     0,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     4,     4,
       4,     4,     4,     4,     4,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     0,     2,     0,     2,    11,
       4,     4,     4,     4,     4,     4,     4,     4,     4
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
  "\"end of array\"", "\"end of object\"", "EQ", "EXISTS", "EXPONENT",
  "EXPR", "FILTER", "FIRST", "FLOOR", "\"geoNearDistance\"",
  "\"geoNearPoint\"", "GT", "GTE", "HOUR", "ID", "IN_", "\"indexKey\"",
  "INDEX_OF_ARRAY", "INDEX_OF_BYTES", "INDEX_OF_CP",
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
  "cosineDistance", "innerProductDistance", "pow", "round", "sqrt",
  "subtract", "trunc", "sin", "cos", "tan", "sinh", "cosh", "tanh", "asin",
  "acos", "atan", "asinh", "acosh", "atanh", "degreesToRadians",
  "radiansToDegrees", "boolExprs", "and", "or", "not", "arrayExps",
  "arrayElemAt", "arrayToObject", "concatArrays", "asArg", "filter",
  "first", "in", "indexOfArray", "isArray", "stringExps", "concat",
  "formatArg", "timezoneArg", "dateFromString", "dateToString", "dateExps",
  "hourArg", "minuteArg", "secondArg", "millisecondArg", "dayArg",
  "isoDayOfWeekArg", "isoWeekArg", "iso8601Arg", "monthArg",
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
       0,   419,   419,   422,   425,   428,   435,   441,   442,   450,
     453,   453,   453,   453,   453,   453,   453,   456,   466,   472,
     482,   482,   482,   482,   486,   491,   496,   502,   521,   524,
     531,   534,   540,   554,   555,   556,   560,   561,   562,   563,
     564,   565,   566,   567,   568,   569,   570,   571,   574,   577,
     580,   583,   586,   589,   592,   595,   598,   601,   604,   607,
     610,   613,   616,   619,   622,   625,   626,   627,   628,   633,
     642,   653,   654,   669,   676,   680,   688,   691,   697,   703,
     706,   713,   714,   717,   718,   719,   720,   723,   732,   733,
     739,   742,   750,   750,   750,   750,   754,   760,   766,   767,
     774,   774,   778,   787,   797,   803,   808,   817,   827,   835,
     836,   837,   840,   843,   850,   850,   850,   853,   859,   865,
     884,   887,   892,   895,   900,   903,   908,   914,   915,   921,
     924,   927,   930,   933,   936,   939,   945,   951,   967,   970,
     973,   976,   979,   982,   985,   988,   991,   994,   997,  1000,
    1003,  1006,  1009,  1012,  1015,  1018,  1021,  1024,  1027,  1030,
    1033,  1036,  1039,  1042,  1045,  1048,  1051,  1054,  1057,  1060,
    1063,  1071,  1074,  1077,  1080,  1083,  1086,  1089,  1092,  1095,
    1098,  1101,  1104,  1107,  1110,  1113,  1116,  1119,  1122,  1125,
    1128,  1131,  1134,  1137,  1140,  1143,  1146,  1149,  1152,  1155,
    1158,  1161,  1164,  1167,  1170,  1173,  1176,  1179,  1182,  1185,
    1188,  1191,  1194,  1197,  1200,  1203,  1206,  1209,  1212,  1215,
    1218,  1221,  1224,  1227,  1230,  1233,  1236,  1239,  1242,  1245,
    1248,  1251,  1254,  1257,  1260,  1263,  1266,  1269,  1272,  1275,
    1278,  1281,  1284,  1287,  1290,  1293,  1296,  1299,  1302,  1305,
    1308,  1311,  1314,  1317,  1320,  1323,  1326,  1329,  1332,  1335,
    1338,  1341,  1344,  1347,  1350,  1353,  1356,  1359,  1362,  1365,
    1368,  1371,  1374,  1377,  1380,  1383,  1386,  1389,  1392,  1395,
    1402,  1407,  1410,  1413,  1416,  1419,  1422,  1425,  1428,  1431,
    1437,  1451,  1465,  1471,  1477,  1483,  1489,  1495,  1501,  1507,
    1513,  1519,  1525,  1531,  1537,  1543,  1546,  1549,  1552,  1558,
    1561,  1564,  1567,  1573,  1576,  1579,  1582,  1588,  1591,  1594,
    1597,  1603,  1606,  1612,  1613,  1614,  1615,  1616,  1617,  1618,
    1619,  1620,  1621,  1622,  1623,  1624,  1625,  1626,  1627,  1628,
    1629,  1630,  1631,  1632,  1639,  1640,  1647,  1647,  1647,  1647,
    1651,  1651,  1655,  1655,  1659,  1659,  1663,  1663,  1667,  1667,
    1667,  1667,  1667,  1667,  1667,  1668,  1668,  1668,  1668,  1673,
    1680,  1686,  1690,  1699,  1706,  1711,  1711,  1716,  1722,  1725,
    1732,  1739,  1739,  1739,  1743,  1749,  1755,  1761,  1761,  1761,
    1761,  1761,  1761,  1761,  1761,  1761,  1761,  1761,  1761,  1761,
    1762,  1762,  1762,  1762,  1762,  1766,  1769,  1772,  1775,  1778,
    1781,  1784,  1787,  1790,  1795,  1795,  1795,  1795,  1795,  1795,
    1795,  1795,  1795,  1795,  1795,  1795,  1795,  1796,  1796,  1800,
    1807,  1813,  1818,  1823,  1829,  1834,  1839,  1844,  1850,  1855,
    1861,  1870,  1876,  1882,  1888,  1894,  1899,  1905,  1911,  1916,
    1921,  1926,  1931,  1936,  1941,  1946,  1951,  1956,  1961,  1966,
    1971,  1976,  1982,  1982,  1982,  1986,  1993,  2000,  2007,  2007,
    2007,  2007,  2007,  2007,  2007,  2007,  2011,  2018,  2024,  2031,
    2034,  2040,  2047,  2053,  2060,  2065,  2069,  2076,  2082,  2082,
    2082,  2082,  2082,  2082,  2082,  2083,  2083,  2083,  2083,  2083,
    2083,  2083,  2083,  2084,  2084,  2084,  2084,  2084,  2084,  2084,
    2088,  2095,  2098,  2104,  2107,  2114,  2123,  2132,  2132,  2132,
    2132,  2132,  2132,  2132,  2132,  2132,  2133,  2133,  2133,  2133,
    2133,  2133,  2137,  2140,  2146,  2149,  2155,  2158,  2164,  2167,
    2173,  2176,  2182,  2185,  2191,  2194,  2200,  2203,  2209,  2212,
    2218,  2224,  2233,  2241,  2244,  2248,  2254,  2258,  2262,  2268,
    2272,  2276,  2282,  2286,  2290,  2296,  2300,  2304,  2310,  2314,
    2318,  2324,  2328,  2332,  2338,  2342,  2346,  2352,  2356,  2360,
    2366,  2370,  2374,  2380,  2384,  2388,  2394,  2398,  2402,  2408,
    2412,  2416,  2422,  2425,  2428,  2434,  2445,  2456,  2459,  2465,
    2473,  2481,  2489,  2492,  2497,  2506,  2512,  2518,  2524,  2534,
    2544,  2551,  2558,  2565,  2573,  2581,  2589,  2597,  2603,  2609,
    2612,  2618,  2624,  2629,  2632,  2639,  2642,  2645,  2648,  2651,
    2654,  2657,  2660,  2665,  2667,  2677,  2679,  2685,  2704,  2707,
    2714,  2717,  2723,  2737,  2738,  2739,  2740,  2741,  2745,  2751,
    2754,  2762,  2769,  2773,  2781,  2784,  2790,  2790,  2790,  2790,
    2790,  2790,  2791,  2795,  2801,  2807,  2814,  2825,  2836,  2843,
    2854,  2854,  2858,  2865,  2872,  2872,  2876,  2876,  2880,  2886,
    2887,  2894,  2900,  2903,  2910,  2917,  2918,  2919,  2920,  2921,
    2922,  2925,  2925,  2925,  2925,  2925,  2925,  2925,  2927,  2932,
    2937,  2942,  2947,  2952,  2957,  2963,  2964,  2965,  2966,  2967,
    2968,  2969,  2970,  2971,  2972,  2977,  2980,  2987,  2990,  2996,
    3006,  3011,  3016,  3021,  3026,  3031,  3036,  3041,  3046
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
#line 10247 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

#line 3050 "/opt/dds/src/mongo/db/cst/grammar.yy"

