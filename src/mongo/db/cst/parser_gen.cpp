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
#line 418 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 421 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2306 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 424 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2314 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2322 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 434 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2330 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 440 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 2336 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 441 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2344 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 449 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2350 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2356 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2362 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2368 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2374 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2380 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 15: // stage: project
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2386 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 452 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2392 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2404 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 465 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2412 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 471 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2425 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 20: // num: int
#line 481 "/opt/dds/src/mongo/db/cst/grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2431 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 21: // num: long
#line 481 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 22: // num: double
#line 481 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2443 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 481 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2449 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 485 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2457 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 490 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2465 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 495 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2473 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 501 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 520 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 523 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 530 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2519 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 533 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2527 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 539 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2543 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 553 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2549 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 554 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2555 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 555 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2561 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 559 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2567 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 560 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2573 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 561 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 562 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2585 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 563 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 564 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2597 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 565 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2603 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 566 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2609 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 567 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 568 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 569 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2627 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 570 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2635 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 573 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2643 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 576 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2651 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 579 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2659 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 582 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 585 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2675 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 588 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2683 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 591 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2691 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 594 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2699 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 597 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2707 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 600 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2715 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 603 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2723 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 606 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2731 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 609 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2739 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 612 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2747 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 615 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2755 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 618 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2763 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 621 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2771 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 624 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2777 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2783 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2789 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2795 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 632 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2805 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 641 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2821 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 652 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2827 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 653 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2843 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 668 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2860 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 679 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 687 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 690 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 696 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2893 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 702 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2901 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 705 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2910 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 712 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2916 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 713 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2922 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 716 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2928 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 717 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2934 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 718 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2940 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 719 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2946 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 722 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 731 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2960 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 732 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2968 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 738 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2976 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 741 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2985 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 749 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 749 "/opt/dds/src/mongo/db/cst/grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2997 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 749 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3003 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 749 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3009 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 753 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3017 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 759 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3025 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 765 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 3031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 766 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 773 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 773 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3052 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3066 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 786 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3078 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 796 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3086 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 802 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3094 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 807 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3105 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 816 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3116 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 826 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 834 "/opt/dds/src/mongo/db/cst/grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3132 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 835 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 836 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3144 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 839 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3152 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 842 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3161 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 849 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 849 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3173 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 849 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3179 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 852 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3187 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 858 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3195 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 870 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3211 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 883 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3219 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 886 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3227 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 891 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3235 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 894 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3243 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 899 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 902 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3259 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 907 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3267 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 913 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3273 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 914 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3279 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 920 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3287 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 923 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3295 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 929 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 932 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 935 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3327 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 938 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 944 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3343 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 950 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3358 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 966 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 969 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3374 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 972 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3382 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 975 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 978 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3398 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 981 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3406 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 984 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3414 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 987 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3422 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3430 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 993 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3438 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 996 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 999 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1002 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1005 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3470 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1008 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1011 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3486 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1014 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1017 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1020 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3510 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1023 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3518 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1029 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3534 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1032 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3542 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1035 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3550 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1038 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3558 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1041 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3566 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1044 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3574 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1047 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3590 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1053 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1056 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1059 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3614 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1062 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3622 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1070 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1073 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3638 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1076 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3646 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1079 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3654 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1082 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3662 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1085 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3670 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1088 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3678 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1091 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3686 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1094 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3694 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1097 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3702 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1100 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3710 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1103 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3718 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1106 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1109 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3734 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1112 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3742 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1115 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3750 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1118 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3758 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3766 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1124 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3774 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1127 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1130 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3790 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1133 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3798 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1136 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3806 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1139 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1142 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3822 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1145 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1148 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3838 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1151 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3846 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1154 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3854 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1157 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3862 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1160 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1163 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3878 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1166 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3886 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1169 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3894 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1172 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3902 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1175 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3910 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1178 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3918 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1181 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1184 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3934 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1187 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3942 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1190 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3950 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1193 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3958 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1196 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 3966 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1199 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 3974 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1202 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 3982 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1205 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 3990 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1208 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 3998 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1211 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4006 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1214 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4014 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1217 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1220 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4030 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1223 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4038 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1226 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1229 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4054 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1232 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4062 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1235 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4070 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1238 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4078 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1241 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4086 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1244 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4094 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1247 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4102 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1250 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4110 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1253 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4118 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1256 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4126 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1259 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4134 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1262 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4142 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1265 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4150 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1268 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4158 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1271 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1274 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4174 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1277 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4182 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1280 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4190 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1283 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4198 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1286 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4206 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1289 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4214 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1292 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4222 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1295 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4230 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1298 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4238 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1301 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4246 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1304 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4254 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1307 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4262 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1310 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4270 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1313 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4278 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1316 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4286 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1319 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4294 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1322 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4302 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1325 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4310 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1328 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4318 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1331 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4326 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1334 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4334 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1337 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1340 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4350 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1343 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4358 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1346 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1349 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4374 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1352 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4382 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1355 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1358 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4398 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1361 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4406 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1364 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4414 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1367 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4422 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1370 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4430 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1373 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4438 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1376 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1379 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1382 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1385 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4470 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1388 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1391 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4486 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 279: // string: "string"
#line 1398 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 280: // string: "geoNearDistance"
#line 1403 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 281: // string: "geoNearPoint"
#line 1406 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4510 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 282: // string: "indexKey"
#line 1409 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4518 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 283: // string: "randVal"
#line 1412 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 284: // string: "recordId"
#line 1415 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4534 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 285: // string: "searchHighlights"
#line 1418 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4542 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 286: // string: "searchScore"
#line 1421 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4550 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 287: // string: "sortKey"
#line 1424 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4558 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 288: // string: "textScore"
#line 1427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4566 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 289: // aggregationFieldPath: "$-prefixed string"
#line 1433 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4582 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 290: // variable: "$$-prefixed string"
#line 1447 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 291: // binary: "BinData"
#line 1461 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 292: // undefined: "undefined"
#line 1467 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4614 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 293: // objectId: "ObjectID"
#line 1473 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4622 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 294: // date: "Date"
#line 1479 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 295: // null: "null"
#line 1485 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4638 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 296: // regex: "regex"
#line 1491 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4646 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 297: // dbPointer: "dbPointer"
#line 1497 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4654 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 298: // javascript: "Code"
#line 1503 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4662 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 299: // symbol: "Symbol"
#line 1509 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4670 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 300: // javascriptWScope: "CodeWScope"
#line 1515 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4678 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 301: // timestamp: "Timestamp"
#line 1521 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4686 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 302: // minKey: "minKey"
#line 1527 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4694 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 303: // maxKey: "maxKey"
#line 1533 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4702 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 304: // int: "arbitrary integer"
#line 1539 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4710 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 305: // int: "zero (int)"
#line 1542 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4718 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 306: // int: "1 (int)"
#line 1545 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 307: // int: "-1 (int)"
#line 1548 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4734 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 308: // long: "arbitrary long"
#line 1554 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4742 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 309: // long: "zero (long)"
#line 1557 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4750 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 310: // long: "1 (long)"
#line 1560 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4758 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 311: // long: "-1 (long)"
#line 1563 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4766 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 312: // double: "arbitrary double"
#line 1569 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4774 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 313: // double: "zero (double)"
#line 1572 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 314: // double: "1 (double)"
#line 1575 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4790 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 315: // double: "-1 (double)"
#line 1578 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4798 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 316: // decimal: "arbitrary decimal"
#line 1584 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4806 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 317: // decimal: "zero (decimal)"
#line 1587 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 318: // decimal: "1 (decimal)"
#line 1590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4822 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 319: // decimal: "-1 (decimal)"
#line 1593 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 320: // bool: "true"
#line 1599 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4838 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 321: // bool: "false"
#line 1602 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4846 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 322: // simpleValue: string
#line 1608 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4852 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 323: // simpleValue: aggregationFieldPath
#line 1609 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4858 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 324: // simpleValue: variable
#line 1610 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4864 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 325: // simpleValue: binary
#line 1611 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 326: // simpleValue: undefined
#line 1612 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4876 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 327: // simpleValue: objectId
#line 1613 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4882 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 328: // simpleValue: date
#line 1614 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4888 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 329: // simpleValue: null
#line 1615 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4894 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 330: // simpleValue: regex
#line 1616 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4900 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 331: // simpleValue: dbPointer
#line 1617 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 332: // simpleValue: javascript
#line 1618 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4912 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 333: // simpleValue: symbol
#line 1619 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4918 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 334: // simpleValue: javascriptWScope
#line 1620 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4924 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 335: // simpleValue: int
#line 1621 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4930 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 336: // simpleValue: long
#line 1622 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4936 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 337: // simpleValue: double
#line 1623 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4942 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 338: // simpleValue: decimal
#line 1624 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4948 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 339: // simpleValue: bool
#line 1625 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 340: // simpleValue: timestamp
#line 1626 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4960 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 341: // simpleValue: minKey
#line 1627 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4966 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 342: // simpleValue: maxKey
#line 1628 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4972 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 343: // expressions: %empty
#line 1635 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 4978 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 344: // expressions: expressions expression
#line 1636 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 4987 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 345: // expression: simpleValue
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4993 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 346: // expression: expressionObject
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 347: // expression: expressionArray
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5005 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 348: // expression: aggregationOperator
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5011 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 349: // nonArrayExpression: simpleValue
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5017 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 350: // nonArrayExpression: nonArrayCompoundExpression
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5023 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 351: // nonArrayNonObjExpression: simpleValue
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5029 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 352: // nonArrayNonObjExpression: aggregationOperator
#line 1651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5035 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 353: // nonArrayCompoundExpression: expressionObject
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5041 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 354: // nonArrayCompoundExpression: aggregationOperator
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5047 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 355: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5053 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 356: // aggregationOperator: slice
#line 1659 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5059 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 357: // aggregationOperatorWithoutSlice: maths
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5065 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 358: // aggregationOperatorWithoutSlice: boolExprs
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5071 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 359: // aggregationOperatorWithoutSlice: literalEscapes
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5077 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 360: // aggregationOperatorWithoutSlice: compExprs
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5083 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 361: // aggregationOperatorWithoutSlice: typeExpression
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5089 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 362: // aggregationOperatorWithoutSlice: stringExps
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5095 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 363: // aggregationOperatorWithoutSlice: setExpression
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5101 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: trig
#line 1664 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5107 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: meta
#line 1664 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5113 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: dateExps
#line 1664 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5119 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: arrayExps
#line 1664 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5125 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 368: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1669 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5133 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 369: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1676 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 370: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1682 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5150 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 371: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1686 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5159 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 372: // expressionArray: "array" expressions "end of array"
#line 1695 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 373: // expressionSingletonArray: "array" expression "end of array"
#line 1702 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5175 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 374: // singleArgExpression: nonArrayExpression
#line 1707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5181 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 375: // singleArgExpression: expressionSingletonArray
#line 1707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5187 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 376: // expressionObject: "object" expressionFields "end of object"
#line 1712 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5195 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 377: // expressionFields: %empty
#line 1718 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 378: // expressionFields: expressionFields expressionField
#line 1721 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5212 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 379: // expressionField: expressionFieldname expression
#line 1728 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5220 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 380: // expressionFieldname: invariableUserFieldname
#line 1735 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5226 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 381: // expressionFieldname: argAsUserFieldname
#line 1735 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5232 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 382: // expressionFieldname: idAsUserFieldname
#line 1735 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5238 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 383: // idAsUserFieldname: ID
#line 1739 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5246 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 384: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1745 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5254 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 385: // idAsProjectionPath: ID
#line 1751 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5262 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 386: // maths: add
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5268 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 387: // maths: abs
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5274 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 388: // maths: ceil
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 389: // maths: divide
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5286 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 390: // maths: exponent
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 391: // maths: floor
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 392: // maths: ln
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 393: // maths: log
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5310 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 394: // maths: logten
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5316 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 395: // maths: mod
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5322 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 396: // maths: multiply
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5328 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 397: // maths: pow
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5334 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 398: // maths: round
#line 1757 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5340 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 399: // maths: sqrt
#line 1758 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5346 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 400: // maths: subtract
#line 1758 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5352 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 401: // maths: trunc
#line 1758 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5358 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 402: // maths: cosineDistance
#line 1758 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5364 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 403: // meta: "object" META "geoNearDistance" "end of object"
#line 1762 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5372 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 404: // meta: "object" META "geoNearPoint" "end of object"
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5380 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 405: // meta: "object" META "indexKey" "end of object"
#line 1768 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5388 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 406: // meta: "object" META "randVal" "end of object"
#line 1771 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5396 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 407: // meta: "object" META "recordId" "end of object"
#line 1774 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5404 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 408: // meta: "object" META "searchHighlights" "end of object"
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5412 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 409: // meta: "object" META "searchScore" "end of object"
#line 1780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5420 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 410: // meta: "object" META "sortKey" "end of object"
#line 1783 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5428 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 411: // meta: "object" META "textScore" "end of object"
#line 1786 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5436 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 412: // trig: sin
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5442 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 413: // trig: cos
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5448 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 414: // trig: tan
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 415: // trig: sinh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5460 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 416: // trig: cosh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5466 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 417: // trig: tanh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 418: // trig: asin
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 419: // trig: acos
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5484 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 420: // trig: atan
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5490 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 421: // trig: atan2
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5496 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 422: // trig: asinh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 423: // trig: acosh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5508 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 424: // trig: atanh
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5514 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 425: // trig: degreesToRadians
#line 1792 "/opt/dds/src/mongo/db/cst/grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5520 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 426: // trig: radiansToDegrees
#line 1792 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 427: // add: "object" ADD expressionArray "end of object"
#line 1796 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5535 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 428: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 429: // abs: "object" ABS singleArgExpression "end of object"
#line 1809 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 430: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1814 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5560 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 431: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1819 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5569 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 432: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1825 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5577 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 433: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1830 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5585 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 434: // ln: "object" LN singleArgExpression "end of object"
#line 1835 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5593 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 435: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1840 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5602 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 436: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1846 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5610 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 437: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1851 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 438: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1857 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 439: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1866 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 440: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1872 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5649 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 441: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1878 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5658 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 442: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1884 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5666 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 443: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1889 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5675 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 444: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1895 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5684 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 445: // sin: "object" SIN singleArgExpression "end of object"
#line 1901 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5692 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 446: // cos: "object" COS singleArgExpression "end of object"
#line 1906 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5700 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 447: // tan: "object" TAN singleArgExpression "end of object"
#line 1911 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5708 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 448: // sinh: "object" SINH singleArgExpression "end of object"
#line 1916 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5716 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 449: // cosh: "object" COSH singleArgExpression "end of object"
#line 1921 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5724 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 450: // tanh: "object" TANH singleArgExpression "end of object"
#line 1926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5732 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 451: // asin: "object" ASIN singleArgExpression "end of object"
#line 1931 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5740 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 452: // acos: "object" ACOS singleArgExpression "end of object"
#line 1936 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5748 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 453: // atan: "object" ATAN singleArgExpression "end of object"
#line 1941 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5756 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 454: // asinh: "object" ASINH singleArgExpression "end of object"
#line 1946 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 455: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 1951 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5772 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 456: // atanh: "object" ATANH singleArgExpression "end of object"
#line 1956 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 457: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 1961 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 458: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 1966 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5796 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 459: // boolExprs: and
#line 1972 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5802 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 460: // boolExprs: or
#line 1972 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 461: // boolExprs: not
#line 1972 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 462: // and: "object" AND expressionArray "end of object"
#line 1976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 463: // or: "object" OR expressionArray "end of object"
#line 1983 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5832 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 464: // not: "object" NOT "array" expression "end of array" "end of object"
#line 1990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5841 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 465: // arrayExps: arrayElemAt
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 466: // arrayExps: arrayToObject
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5853 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 467: // arrayExps: concatArrays
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5859 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 468: // arrayExps: filter
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5865 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 469: // arrayExps: first
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 470: // arrayExps: in
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5877 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 471: // arrayExps: indexOfArray
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5883 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 472: // arrayExps: isArray
#line 1997 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5889 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 473: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2001 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5898 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 474: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2008 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5906 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 475: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2014 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 5915 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 476: // asArg: %empty
#line 2021 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 5923 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 477: // asArg: "as argument" string
#line 2024 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5931 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 478: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2030 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 5940 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 479: // first: "object" FIRST expression "end of object"
#line 2037 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 5948 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 480: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2043 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5957 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 481: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2051 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5966 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 482: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2055 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5975 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 483: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2059 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5984 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 484: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2066 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5992 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 485: // stringExps: concat
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5998 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 486: // stringExps: dateFromString
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6004 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 487: // stringExps: dateToString
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6010 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 488: // stringExps: indexOfBytes
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6016 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 489: // stringExps: indexOfCP
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 490: // stringExps: ltrim
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6028 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 491: // stringExps: regexFind
#line 2072 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6034 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 492: // stringExps: regexFindAll
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6040 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 493: // stringExps: regexMatch
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6046 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 494: // stringExps: replaceOne
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6052 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 495: // stringExps: replaceAll
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6058 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 496: // stringExps: rtrim
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6064 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 497: // stringExps: split
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6070 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 498: // stringExps: strLenBytes
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6076 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 499: // stringExps: strLenCP
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6082 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 500: // stringExps: strcasecmp
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6088 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 501: // stringExps: substr
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6094 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 502: // stringExps: substrBytes
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6100 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 503: // stringExps: substrCP
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6106 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 504: // stringExps: toLower
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6112 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 505: // stringExps: trim
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6118 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 506: // stringExps: toUpper
#line 2074 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6124 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 507: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2078 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6133 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 508: // formatArg: %empty
#line 2085 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 509: // formatArg: "format argument" expression
#line 2088 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6149 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 510: // timezoneArg: %empty
#line 2094 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6157 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 511: // timezoneArg: "timezone argument" expression
#line 2097 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6165 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 512: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2105 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6175 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 513: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2114 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6185 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 514: // dateExps: dateFromParts
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6191 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 515: // dateExps: dateToParts
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 516: // dateExps: dayOfMonth
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 517: // dateExps: dayOfWeek
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6209 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 518: // dateExps: dayOfYear
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6215 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 519: // dateExps: hour
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 520: // dateExps: isoDayOfWeek
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6227 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 521: // dateExps: isoWeek
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6233 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 522: // dateExps: isoWeekYear
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6239 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 523: // dateExps: millisecond
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 524: // dateExps: minute
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 525: // dateExps: month
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6257 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 526: // dateExps: second
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6263 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 527: // dateExps: week
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6269 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 528: // dateExps: year
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6275 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 529: // hourArg: %empty
#line 2127 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6283 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 530: // hourArg: "hour argument" expression
#line 2130 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6291 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 531: // minuteArg: %empty
#line 2136 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6299 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 532: // minuteArg: "minute argument" expression
#line 2139 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6307 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 533: // secondArg: %empty
#line 2145 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6315 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 534: // secondArg: "second argument" expression
#line 2148 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6323 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 535: // millisecondArg: %empty
#line 2154 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6331 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 536: // millisecondArg: "millisecond argument" expression
#line 2157 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6339 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 537: // dayArg: %empty
#line 2163 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 538: // dayArg: "day argument" expression
#line 2166 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 539: // isoDayOfWeekArg: %empty
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 540: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2175 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6371 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 541: // isoWeekArg: %empty
#line 2181 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 542: // isoWeekArg: "ISO week argument" expression
#line 2184 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 543: // iso8601Arg: %empty
#line 2190 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6395 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 544: // iso8601Arg: "ISO 8601 argument" bool
#line 2193 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 545: // monthArg: %empty
#line 2199 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 546: // monthArg: "month argument" expression
#line 2202 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6419 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 547: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2209 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 548: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2215 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6439 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 549: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2223 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6449 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 550: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2231 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6457 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 551: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2234 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6466 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 552: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2238 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6474 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 553: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2244 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6483 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 554: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2248 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6492 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 555: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2252 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6500 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 556: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2258 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 557: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2262 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6518 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 558: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2266 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 559: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2272 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6535 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 560: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2276 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 561: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2280 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 562: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2286 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6561 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 563: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2290 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6570 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 564: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2294 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6578 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 565: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2300 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6587 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 566: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2304 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6596 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 567: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2308 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6604 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 568: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2314 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6613 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 569: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2318 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6622 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 570: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2322 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 571: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2328 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6639 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 572: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2332 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 573: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2336 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6656 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 574: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2342 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6665 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 575: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2346 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6674 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 576: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2350 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6682 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 577: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2356 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6691 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 578: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2360 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6700 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 579: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2364 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6708 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 580: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2370 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6717 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 581: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2374 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 582: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2378 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6734 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 583: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2384 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6743 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 584: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2388 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 585: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2392 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 586: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2398 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6769 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 587: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2402 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6778 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 588: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2406 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6786 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 589: // exprZeroToTwo: %empty
#line 2412 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6794 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 590: // exprZeroToTwo: expression
#line 2415 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6802 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 591: // exprZeroToTwo: expression expression
#line 2418 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6810 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 592: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2425 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6822 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 593: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2436 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6834 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 594: // charsArg: %empty
#line 2446 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 6842 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 595: // charsArg: "chars argument" expression
#line 2449 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6850 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 596: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6860 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 597: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2463 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6870 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 598: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2471 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6880 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 599: // optionsArg: %empty
#line 2479 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 6888 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 600: // optionsArg: "options argument" expression
#line 2482 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6896 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 601: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2487 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 6908 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 602: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2496 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6916 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 603: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2502 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6924 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 604: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2508 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6932 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 605: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2515 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 6943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 606: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2525 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 6954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 607: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2534 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6963 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 608: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2541 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6972 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 609: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2548 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 610: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2556 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6990 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 611: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2564 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 612: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2572 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7008 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 613: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2580 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7017 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 614: // toLower: "object" TO_LOWER expression "end of object"
#line 2587 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7025 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 615: // toUpper: "object" TO_UPPER expression "end of object"
#line 2593 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7033 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 616: // metaSortKeyword: "randVal"
#line 2599 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7041 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 617: // metaSortKeyword: "textScore"
#line 2602 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7049 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 618: // metaSort: "object" META metaSortKeyword "end of object"
#line 2608 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7057 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 619: // sortSpecs: "object" specList "end of object"
#line 2614 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7065 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 620: // specList: %empty
#line 2619 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7073 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 621: // specList: specList sortSpec
#line 2622 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7082 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 622: // oneOrNegOne: "1 (int)"
#line 2629 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7090 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 623: // oneOrNegOne: "-1 (int)"
#line 2632 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7098 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 624: // oneOrNegOne: "1 (long)"
#line 2635 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7106 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 625: // oneOrNegOne: "-1 (long)"
#line 2638 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7114 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 626: // oneOrNegOne: "1 (double)"
#line 2641 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7122 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 627: // oneOrNegOne: "-1 (double)"
#line 2644 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7130 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 628: // oneOrNegOne: "1 (decimal)"
#line 2647 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 629: // oneOrNegOne: "-1 (decimal)"
#line 2650 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7146 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 630: // sortFieldname: valueFieldname
#line 2655 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7154 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 631: // sortFieldname: "fieldname containing dotted path"
#line 2657 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 632: // sortSpec: sortFieldname metaSort
#line 2667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7174 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 633: // sortSpec: sortFieldname oneOrNegOne
#line 2669 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7182 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 634: // findProject: "object" findProjectFields "end of object"
#line 2675 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 635: // findProjectFields: %empty
#line 2694 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7211 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 636: // findProjectFields: findProjectFields findProjectField
#line 2697 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7220 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 637: // findProjectField: ID topLevelFindProjection
#line 2704 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7228 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 638: // findProjectField: projectionFieldname topLevelFindProjection
#line 2707 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7236 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 639: // topLevelFindProjection: findProjection
#line 2713 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7252 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 640: // findProjection: projectionCommon
#line 2727 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7258 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 641: // findProjection: findProjectionObject
#line 2728 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7264 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 642: // findProjection: aggregationOperatorWithoutSlice
#line 2729 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7270 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 643: // findProjection: findProjectionSlice
#line 2730 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7276 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 644: // findProjection: elemMatch
#line 2731 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7282 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 645: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2735 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7290 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 646: // findProjectionSlice: "object" "slice" num "end of object"
#line 2741 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 647: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2744 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7307 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 648: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2752 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7315 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 649: // findProjectionObjectFields: findProjectionObjectField
#line 2759 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7324 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 650: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2763 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7333 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 651: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2771 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7341 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 652: // findProjectionObjectField: projectionFieldname findProjection
#line 2774 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7349 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 653: // setExpression: allElementsTrue
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 654: // setExpression: anyElementTrue
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7361 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 655: // setExpression: setDifference
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 656: // setExpression: setEquals
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7373 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 657: // setExpression: setIntersection
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7379 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 658: // setExpression: setIsSubset
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7385 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 659: // setExpression: setUnion
#line 2781 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 660: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2785 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 661: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 662: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2797 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7416 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 663: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2805 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7428 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 664: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2816 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7440 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 665: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2826 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7449 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 666: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2834 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7461 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 667: // literalEscapes: const
#line 2844 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 668: // literalEscapes: literal
#line 2844 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7473 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 669: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2848 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7482 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 670: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2855 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7491 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 671: // value: simpleValue
#line 2862 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7497 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 672: // value: compoundValue
#line 2862 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7503 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 673: // compoundValue: valueArray
#line 2866 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7509 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 674: // compoundValue: valueObject
#line 2866 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7515 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 675: // valueArray: "array" values "end of array"
#line 2870 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 676: // values: %empty
#line 2876 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 7529 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 677: // values: values value
#line 2877 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7538 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 678: // valueObject: "object" valueFields "end of object"
#line 2884 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7546 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 679: // valueFields: %empty
#line 2890 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7554 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 680: // valueFields: valueFields valueField
#line 2893 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7563 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 681: // valueField: valueFieldname value
#line 2900 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7571 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 682: // valueFieldname: invariableUserFieldname
#line 2907 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7577 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 683: // valueFieldname: stageAsUserFieldname
#line 2908 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 684: // valueFieldname: argAsUserFieldname
#line 2909 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7589 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 685: // valueFieldname: aggExprAsUserFieldname
#line 2910 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7595 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 686: // valueFieldname: idAsUserFieldname
#line 2911 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7601 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 687: // valueFieldname: elemMatchAsUserFieldname
#line 2912 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7607 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 688: // compExprs: cmp
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7613 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 689: // compExprs: eq
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7619 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 690: // compExprs: gt
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7625 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 691: // compExprs: gte
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 692: // compExprs: lt
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7637 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 693: // compExprs: lte
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7643 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 694: // compExprs: ne
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7649 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 695: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2917 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7658 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 696: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2922 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7667 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 697: // gt: "object" GT exprFixedTwoArg "end of object"
#line 2927 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7676 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 698: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 2932 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7685 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 699: // lt: "object" LT exprFixedTwoArg "end of object"
#line 2937 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7694 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 700: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 2942 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7703 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 701: // ne: "object" NE exprFixedTwoArg "end of object"
#line 2947 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7712 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 702: // typeExpression: convert
#line 2953 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7718 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 703: // typeExpression: toBool
#line 2954 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7724 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 704: // typeExpression: toDate
#line 2955 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7730 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 705: // typeExpression: toDecimal
#line 2956 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7736 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 706: // typeExpression: toDouble
#line 2957 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7742 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 707: // typeExpression: toInt
#line 2958 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7748 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 708: // typeExpression: toLong
#line 2959 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7754 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 709: // typeExpression: toObjectId
#line 2960 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7760 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 710: // typeExpression: toString
#line 2961 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7766 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 711: // typeExpression: type
#line 2962 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7772 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 712: // onErrorArg: %empty
#line 2967 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 713: // onErrorArg: "onError argument" expression
#line 2970 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 714: // onNullArg: %empty
#line 2977 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7796 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 715: // onNullArg: "onNull argument" expression
#line 2980 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7804 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 716: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 2987 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 717: // toBool: "object" TO_BOOL expression "end of object"
#line 2996 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 718: // toDate: "object" TO_DATE expression "end of object"
#line 3001 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 719: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3006 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 720: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3011 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 721: // toInt: "object" TO_INT expression "end of object"
#line 3016 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 722: // toLong: "object" TO_LONG expression "end of object"
#line 3021 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 723: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3026 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 724: // toString: "object" TO_STRING expression "end of object"
#line 3031 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 725: // type: "object" TYPE expression "end of object"
#line 3036 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;


#line 7891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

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


  const short ParserGen::yypact_ninf_ = -1161;

  const short ParserGen::yytable_ninf_ = -540;

  const short
  ParserGen::yypact_[] =
  {
    -127,  -114,  -109,  -107,  -103,    61,   -95, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161,   120,    -9,   302,  2237,  1319,
     -84,  2285,  -109,   -65,   -61,  2285,   -59,     1, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
    4178, -1161,  4337, -1161, -1161, -1161,   -59,   -49, -1161, -1161,
   -1161, -1161, -1161,   -71,  4814, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161,  4973, -1161, -1161,  4973, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161,   288, -1161, -1161,    21, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161,    62, -1161, -1161,    88,   -95, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161,  2062, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161,    95, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,  1505, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161,    -8, -1161, -1161, -1161,  2309,  2285,
     265, -1161,  2588,  1877,  2747,  4496,  4496,  4496,   -47,   -46,
     -47,   -44,   -43,  4337,  4496,  4496,  4496,   -43,  4496,  4496,
     -43,   -42,   -41,   -40,   -59,  4496,  4496,   -35,   -59,   -59,
     -59,   -59,  4655,  4655,  4655,  4496,   -33,   -43,  4496,   -59,
    4337,  4496,   -43,   -43,  4655,   -43,   -32,   -31,   -24,  4496,
    4655,  4655,  4655,   -21,  4496,   -20,  4496,   -43,   -43,   -59,
     280,  4655,  4655,   -19,  4655,   -18,   -43,     6,   -47,    11,
    4496,   -59,   -59,   -59,   -59,   -59,    12,   -59,  4655,   -43,
      14,    20,   -43,    23,  4496,  4496,    25,    28,  4496,    29,
    4337,  4337,    30,    31,    36,    42,  4496,  4496,  4337,  4337,
    4337,  4337,  4337,  4337,  4337,  4337,  4337,  4337,   -59,    43,
    4337,  4655,  4655,  2589,    22,    87,  -109,   -29,  -109, -1161,
     145,  4973,  4973,  2413, -1161,   -94, -1161,  5113, -1161,  5113,
   -1161,    40,    92, -1161, -1161, -1161, -1161,  4178, -1161, -1161,
    4337, -1161, -1161, -1161, -1161, -1161,    44, -1161,    50,    53,
      63,  4337,    64,  4337,  4337,    65,    70,    73,    78,    82,
      83,    91,   100,   104, -1161, -1161,  4178,   117,   116,   124,
    4337,   149,   188,   190,   191,  2062,   192, -1161,   130, -1161,
     132,   196,   138,   147,   213,   151,   155,   156,  4337,   161,
     163,   234,   168,   169,   170,   174,   241,   179,   180,   181,
    4337,   182,   183,  4337,  4337,   186,   250,   189,   198,   262,
     200,   201,   266,   202,   204,  4178,   205,  4337,   206,   207,
     208,   275,   210,   211,   212,   214,   217,   218,   219,   220,
     221,   285,   224,   225,   289,   227,   229,  4337,   294,   233,
     243,  4337,   272,  4337,   276,  4337,   286,   330,   287,   290,
     291,   292,   343,  4337,   275,   356,   296,   297,   301,  4337,
    4337,   303,  4337,   304,   305,  4337,   311,   316,  4337,   317,
    4337,   320,   321,  4337,  4337,  4337,  4337,   325,   331,   334,
     335,   336,   339,   340,   344,   349,   351,   353,   358,   275,
    4337,   363,   357,   364,   365,   393,   366,   368, -1161, -1161,
   -1161, -1161,  4337, -1161, -1161,    22,   406,   370, -1161,  4178,
     293,  -116,  5253, -1161, -1161, -1161, -1161, -1161,   372,  2285,
     376, -1161, -1161, -1161, -1161, -1161, -1161,   377,  1691, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161,   -28, -1161,   379, -1161,
   -1161, -1161, -1161,   382, -1161,   385,  4337, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161,  2906,  3065,   386,  4337,
   -1161, -1161,  4337,  4337,   442,  4337,  4337,  4337,  4337, -1161,
   -1161,  4337, -1161, -1161,  4337, -1161, -1161, -1161,  4337, -1161,
   -1161,   265,   451, -1161, -1161, -1161, -1161,  4337, -1161, -1161,
   -1161,  4337, -1161, -1161,  4337,  4337, -1161,  4337, -1161, -1161,
    4337, -1161, -1161,  4337, -1161, -1161,   390, -1161,  4337, -1161,
   -1161, -1161,  4337,   445, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161,  4337, -1161, -1161,  4337, -1161, -1161,  4337,
    4337, -1161, -1161,  4337, -1161,   394, -1161,  4337, -1161,  4337,
   -1161, -1161, -1161,  4337,  4337,  4337,   447,  4337, -1161, -1161,
   -1161,  4337,  4337, -1161,  4337, -1161, -1161,  4337, -1161, -1161,
    4337, -1161,  4337, -1161, -1161,  4337,  4337,  4337,  4337, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161,   452,  4337, -1161,  4337, -1161, -1161,  4337, -1161, -1161,
   -1161, -1161,   265,   436, -1161, -1161,  2285, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161,  2285, -1161, -1161,  5113,  2485,
   -1161,  5113,   398, -1161,   399,   400,   403,   408,   411,   412,
     459,   407, -1161,  4337,    38,   472,   471,   472,   458,   458,
     458,   423, -1161,  4337,   458,  3224,  4337,  4337,   458,   458,
     458,   425,   427, -1161,  4337,   458,   458,   428,   458, -1161,
     430,   429,   475,   487,   488,   435,  4337,   458, -1161, -1161,
   -1161,  3224,   437,   438,  4337,  4337,  4337,   441,  4337,   443,
     458,   458, -1161,   265,   444,  2285,   -22,   640,   446, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
    4337,   480,   456, -1161,  4337,  4337,   489,   495,  4337,   458,
      22,   458,   458,  4337,   457,   460,   461,   462,   514,   465,
    3383,  4337,   467,   473,   470,   474,   476, -1161,   479,   484,
     493,   497,   500,   505,  3542, -1161,   506,  4337,   522,  4337,
    4337,   510,   512,   523,  3701,  3860,  4019,   490,   529,   531,
     496,   515,   533,   534,   535,   538,   540,   543, -1161, -1161,
     545,   546, -1161, -1161,   553, -1161,  4337,   569, -1161, -1161,
   -1161,  4337,   603,  4337,   608, -1161,   459, -1161,   561,   480,
   -1161,   563,   570,   571, -1161,  4337,   574, -1161,   579, -1161,
     583,   587,   590,   592,   594, -1161,   596,   599,   600, -1161,
     602,   604, -1161, -1161,  4337,   620,   647, -1161,   611,   612,
     614,   615,   617, -1161, -1161,   619,   625,   626, -1161,   627,
   -1161,   628,   629, -1161, -1161, -1161, -1161,  4337, -1161,  4337,
     659, -1161,  4337,   480,   633,   634, -1161, -1161, -1161,   642,
   -1161,   643, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161,   644,  4337,  4337, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161,   645, -1161,  4337,   458,
     689,   646, -1161,   651,   652, -1161, -1161,   653,   654,   656,
   -1161,   682,   489,   657, -1161, -1161,   662,   663, -1161,  4337,
     603, -1161, -1161, -1161,   664,   659,   665,   458, -1161,   666,
     667, -1161
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     635,     4,   620,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   383,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   634,     0,    70,    72,     0,    71,   137,   636,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   212,   227,   213,   228,   214,   215,   216,
     268,   197,   384,   619,   179,   198,   273,   274,   199,   180,
     181,   217,   275,   276,   229,   230,   277,   218,   219,   220,
     175,   200,   201,   202,   182,   183,   231,   232,   221,   222,
     203,   223,   204,   184,   177,   176,   205,   269,   233,   234,
     235,   237,   236,   206,   238,   224,   251,   252,   253,   254,
     255,   256,   259,   207,   239,   208,   129,   132,   133,   134,
     135,   131,   130,   242,   240,   241,   243,   244,   245,   209,
     258,   261,   186,   187,   188,   189,   190,   191,   246,   192,
     193,   248,   247,   210,   194,   225,   226,   631,   682,   683,
     684,   685,   686,   687,     0,   621,   630,     0,   319,   318,
     317,   315,   314,   313,   307,   306,   305,   311,   310,   309,
     304,   308,   312,   316,    25,    20,    21,    22,    23,    26,
      28,     0,    24,     9,     0,     7,   321,   320,   280,   281,
     282,   283,   284,   285,   286,   287,   676,   679,   288,   279,
     289,   290,   291,   292,   293,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   322,   323,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   340,   341,
     342,   335,   336,   337,   338,   339,   671,   104,   672,   673,
     674,   343,   377,   345,   118,   348,   355,   356,   347,   346,
     357,   365,   364,   386,   421,   387,   388,   389,   390,   391,
     392,   393,   394,   395,   396,   402,   397,   398,   399,   400,
     401,   412,   413,   414,   415,   416,   417,   418,   419,   420,
     422,   423,   424,   425,   426,   358,   459,   460,   461,   367,
     465,   466,   467,   468,   469,   470,   471,   472,   362,   485,
     486,   487,   366,   514,   515,   516,   517,   520,   518,   519,
     525,   527,   521,   522,   528,   526,   523,   524,   488,   489,
     490,   496,   505,   491,   492,   493,   494,   495,   497,   498,
     499,   500,   501,   502,   503,   504,   506,   363,   653,   654,
     655,   656,   657,   658,   659,   359,   667,   668,   360,   688,
     689,   690,   691,   692,   693,   694,   361,   702,   703,   704,
     705,   706,   707,   708,   709,   710,   711,   120,   127,   128,
     112,    90,    87,    88,    64,    63,    60,    59,    62,    56,
      55,    58,    48,    47,    50,    52,    51,    54,     0,    49,
      53,    57,    61,   640,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    65,    66,    67,   642,    68,
     637,   639,   644,   643,   641,   638,   629,   628,   627,   626,
     623,   622,   625,   624,     0,   632,   633,    18,     0,     0,
       0,     8,     0,     0,     0,     0,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,   122,     0,     0,     0,   385,
       0,     0,     0,     0,   649,     0,    27,     0,    29,     0,
      69,     0,     0,   675,   677,   678,   680,     0,   372,   344,
       0,   349,   374,   350,   354,   375,     0,   353,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   343,   343,     0,     0,     0,     0,
       0,   537,     0,     0,     0,     9,     0,   351,     0,   352,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   476,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   594,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   594,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   594,
       0,     0,     0,     0,     0,     0,     0,     0,   376,   380,
     381,   378,     0,   382,   121,     0,   124,   113,    89,     0,
       0,     0,     0,    91,    93,    94,    92,    95,     0,     0,
       0,   652,   651,   648,   650,   616,   617,     0,     0,    30,
      32,    33,    34,    35,    31,    17,     0,   681,     0,   429,
     452,   455,   427,     0,   462,     0,     0,   473,   474,   451,
     454,   453,   428,   456,   430,   695,     0,     0,     0,     0,
     446,   449,     0,     0,   529,     0,     0,     0,     0,   550,
     552,     0,   553,   555,     0,   559,   561,   457,     0,   696,
     432,     0,     0,   479,   433,   697,   698,     0,   562,   564,
     480,     0,   482,   483,     0,     0,   484,     0,   556,   558,
       0,   571,   573,     0,   574,   576,     0,   434,     0,   436,
     699,   700,     0,     0,   403,   404,   405,   406,   407,   408,
     409,   410,   411,     0,   583,   585,     0,   586,   588,     0,
       0,   565,   567,     0,   701,     0,   463,     0,   458,     0,
     602,   603,   604,     0,     0,     0,     0,     0,   580,   582,
     662,     0,     0,   665,     0,   445,   448,     0,   370,   371,
       0,   442,     0,   608,   609,     0,     0,     0,     0,   447,
     450,   717,   718,   719,   720,   721,   722,   614,   723,   724,
     615,     0,     0,   725,     0,   568,   570,     0,   577,   579,
     379,   123,     0,     0,   108,    96,     0,    90,   105,    98,
     100,   103,   102,   101,   645,     0,   646,   618,     0,     0,
      74,     0,     0,   373,     0,     0,     0,     0,     0,     0,
     712,     0,   538,     0,   535,   508,   543,   508,   510,   510,
     510,     0,   477,     0,   510,     0,   589,   589,   510,   510,
     510,     0,     0,   595,     0,   510,   510,     0,   510,   343,
       0,     0,   599,     0,     0,     0,     0,   510,   343,   343,
     343,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     510,   510,   125,     0,     0,     0,     0,     0,     0,    77,
      73,    75,    76,    19,   660,   661,   368,   507,   475,   669,
       0,   714,     0,   530,     0,     0,   531,   541,     0,   510,
       0,   510,   510,     0,     0,     0,     0,     0,     0,     0,
       0,   590,     0,     0,     0,     0,     0,   670,     0,     0,
       0,     0,     0,     0,     0,   464,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   126,   119,
       0,    91,    97,    99,     0,   713,     0,     0,   439,   540,
     536,     0,   545,     0,     0,   509,   712,   544,     0,   714,
     511,     0,     0,     0,   431,     0,     0,   369,     0,   591,
       0,     0,     0,     0,     0,   435,     0,     0,     0,   437,
       0,     0,   440,   600,     0,     0,     0,   441,     0,     0,
       0,     0,     0,   607,   610,     0,     0,     0,   443,     0,
     444,     0,     0,   107,   106,   647,   715,     0,   532,     0,
     533,   542,     0,   714,     0,     0,   551,   554,   560,     0,
     563,     0,   592,   593,   557,   572,   575,   596,   584,   587,
     566,   438,     0,     0,     0,   597,   581,   663,   664,   666,
     611,   612,   613,   598,   569,   578,     0,   546,     0,   510,
     535,     0,   549,     0,     0,   481,   601,     0,     0,     0,
     534,     0,   531,     0,   513,   478,     0,     0,   716,     0,
     545,   512,   606,   605,     0,   533,     0,   510,   547,     0,
       0,   548
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1161, -1161, -1161,   494,   695, -1161, -1161, -1161, -1161,    10,
   -1161, -1161, -1161, -1161, -1161, -1161,   119,  -954,  -604,   255,
     -16, -1161, -1161,  -255,   -17, -1161, -1161, -1161, -1161,  -242,
    -319, -1161, -1161, -1161,  -318, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161,   -13, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161,    -5, -1161,    -3, -1161,   -74, -1161, -1161,   -51,
     -38,   -34,   -25,     0,   -55,    13,   -64,    17,    26,    35,
      39,    56,   -14,    -1,   -15,     5,  -606,   605,  -637,   -72,
   -1161,  -172, -1161,  -359,   -60,   -83,   172, -1161,   -78,   699,
    4911,  4854, -1161, -1161, -1161,     4, -1161,  -811, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,  -267,
    -806, -1161, -1161, -1161, -1161,  -511,  -523,  -497, -1161, -1161,
   -1161, -1161,  -516, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,  -272, -1161,
   -1161,  -717, -1161, -1161, -1161, -1161,  -495, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,
   -1161,   670,  -530, -1161, -1161, -1161, -1161,   144, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161,  -501,
   -1161, -1161, -1161, -1161, -1161, -1161,   267, -1161, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161,  -394, -1160, -1161, -1161,
   -1161, -1161, -1161, -1161, -1161, -1161, -1161, -1161
  };

  const short
  ParserGen::yydefgoto_[] =
  {
      -1,     5,     7,    16,   747,    27,    28,    29,    30,  1000,
      31,    32,    33,    34,   498,   628,   829,   830,   463,  1008,
     630,   832,  1009,  1010,     9,    17,    79,    80,   442,   617,
     813,   814,  1001,  1077,  1002,   815,    81,   816,   817,    82,
      83,   616,    84,   218,    86,    87,   615,   806,   993,  1074,
      88,   219,   220,    97,    98,   221,   285,   286,   287,   288,
     289,   290,   291,   292,   293,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   305,   313,   504,   639,
     642,   678,   643,   315,   316,   655,   702,   317,   318,   645,
     646,   319,   613,   801,   802,   222,   223,   622,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   361,
     362,   882,   363,   364,   365,   366,   367,   368,   369,  1099,
    1104,   370,   371,   372,  1024,  1162,  1259,  1096,   864,  1097,
    1164,  1101,  1220,   373,   374,   375,   376,   377,   378,   379,
     380,   381,   382,   383,   384,   385,   386,   387,  1112,   388,
     389,   913,   390,   391,   392,  1128,   748,   393,   394,   395,
     396,   397,   398,   399,   400,   401,   402,   403,   404,   405,
     406,   827,   495,    13,    19,   496,   224,   225,    11,    18,
      99,   480,   481,   482,   483,   484,   623,   624,   407,   408,
     409,   410,   411,   412,   413,   414,   415,   416,   417,   307,
     308,   309,   502,   310,   503,   636,   226,   418,   419,   420,
     421,   422,   423,   424,   425,   426,  1091,  1157,   427,   428,
     429,   430,   431,   432,   433,   434,   435,   436
  };

  const short
  ParserGen::yytable_[] =
  {
     314,   634,    96,   438,    85,   249,   247,   245,   804,  1225,
     247,   245,    89,   439,    90,   479,    90,  1011,   479,   464,
     246,    91,   464,   831,   246,   831,   248,   856,   857,   472,
     248,   244,   472,   478,   825,   252,   478,   946,   470,   258,
     259,   470,   465,   997,     6,   465,   260,   231,   232,   233,
       8,   808,    10,   809,  1079,   466,    12,  1082,   466,   467,
     809,    14,   467,  1261,    15,  1094,  -539,  -539,   468,  1095,
      35,   468,   981,   256,   257,   227,   826,   749,   750,   261,
     262,   255,   277,     1,     2,     3,     4,   440,   263,   264,
     810,   821,   822,   469,   250,   811,   469,   810,   251,   265,
     253,   497,   811,   500,   499,   614,   471,   805,   625,   471,
     473,   311,   651,   473,   653,   654,   664,   665,   666,   474,
     835,   268,   474,   670,   839,   688,   700,   703,   475,   836,
     840,   475,   476,   841,   704,   476,   837,   715,   717,   737,
     741,   269,   859,   842,   844,   847,   644,   644,   644,   477,
     848,   279,   477,   849,   812,   644,   644,   644,   850,   644,
     644,   812,   851,   852,   743,   858,   644,   644,   863,   745,
     753,   853,   759,   679,   679,   679,   644,   242,   760,   644,
     854,   762,   644,   765,   855,   679,   768,   770,   773,   774,
     644,   679,   679,   679,   775,   644,   860,   644,  1011,   991,
     776,   790,   679,   679,   861,   679,   865,   866,   867,   868,
     869,   644,   870,   871,   906,   228,   229,   230,   872,   679,
     231,   232,   233,  1105,  1106,   644,   644,   873,  1109,   644,
     874,   875,  1114,  1115,  1116,   876,   877,   644,   644,  1120,
    1121,   879,  1123,   880,   234,   235,   236,   881,   883,   884,
     885,  1133,   679,   679,   886,   237,   238,   239,   887,   888,
     889,   890,   892,   893,  1146,  1147,   896,   897,   833,   898,
     833,    20,    21,    22,    23,    24,    25,    26,   899,   900,
     901,   902,   904,   903,   905,   907,   909,   910,   911,   912,
     914,   915,   916,  1166,   917,  1168,  1169,   918,   919,   920,
     921,   922,   923,   819,   924,   925,   926,   927,   995,   928,
      36,   930,    37,   931,   943,    38,    39,    40,    41,    42,
      43,    44,    45,   932,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,   240,   241,
     242,   243,   934,   258,   259,   939,   936,    70,   486,   487,
     260,   682,   685,   488,   489,   944,   938,   940,   722,   723,
     941,   942,   697,   947,   984,   724,   948,   949,   707,   710,
     713,   950,    71,   953,   955,   956,    72,   490,   491,   732,
     735,   958,   739,   261,   262,    73,   959,   961,   492,   493,
     963,   964,   263,   264,   831,   969,   756,   831,   725,   726,
     987,   970,  1124,   265,   971,   972,   973,   727,   728,   974,
     975,  1134,  1135,  1136,   976,    74,   632,    75,   729,   977,
     650,   978,   652,   979,   660,   268,   992,   663,   980,   793,
     796,   656,   621,   983,   985,   986,   988,   494,   989,   994,
     730,   996,  1004,  1271,   689,   269,  1006,  1007,  1013,   694,
     695,  1014,   699,   701,  1015,  1019,  1023,  1033,   692,  1041,
    1044,    76,  1056,  1050,   719,   720,  1073,  1068,  1083,  1084,
    1085,  1289,  1086,   742,   247,   245,  1092,    77,  1087,    78,
     744,  1088,  1089,  1090,  1167,  1098,   758,  1100,   246,   761,
      90,  1103,  1107,   766,   248,  1117,  1118,  1122,  1126,   631,
    1125,  1127,  1129,  1130,  1131,  1156,  1138,  1139,   771,   772,
    1143,  1161,  1145,  1163,  1149,  1154,   779,   780,   781,   782,
     783,   784,   785,   786,   787,   788,  1158,  1171,   791,  1175,
    1172,  1173,  1174,   479,   479,  1176,  1180,   464,   464,   479,
    1182,   479,  1181,   464,  1183,   464,  1184,   472,   472,  1185,
    1194,   478,   478,   472,  1186,   472,   470,   470,   838,  1177,
     465,   465,   470,  1187,   470,  1205,   465,  1188,   465,   843,
    1189,   845,   846,   466,   466,  1190,  1192,   467,   467,   466,
    1197,   466,  1198,   467,  1206,   467,   468,   468,   862,   807,
     799,   818,   468,  1199,   468,   247,   245,   621,   800,  1203,
      90,  1204,  1207,  1217,  1208,  1209,   878,   803,  1210,   246,
    1211,   469,   469,  1212,  1213,   248,  1214,   469,   891,   469,
     820,   894,   895,  1215,   471,   471,  1219,  1222,   473,   473,
     471,  1224,   471,  1226,   473,   908,   473,   474,   474,   833,
    1227,  1228,   833,   474,  1230,   474,   475,   475,  1231,  1243,
     476,   476,   475,  1232,   475,   929,   476,  1233,   476,   933,
    1234,   935,  1235,   937,  1236,   306,  1237,   477,   477,  1238,
    1239,   945,  1240,   477,  1241,   477,  1244,   951,   952,   443,
     954,  1245,  1246,   957,  1247,  1248,   960,  1249,   962,  1250,
    1258,   965,   966,   967,   968,  1251,  1252,  1253,  1254,  1255,
     228,   229,   230,  1262,  1263,   231,   232,   233,   982,  1152,
    1095,   254,  1264,  1265,  1266,  1269,  1273,  1279,   258,   259,
     990,  1274,  1275,  1276,  1277,   260,  1278,  1281,  1003,   234,
     235,   236,  1282,  1283,  1286,  1288,  1290,  1291,   834,   501,
     237,   238,   239,   629,  1081,  1076,   998,  1151,   767,  1153,
    1102,  1280,  1287,  1272,  1285,  1113,   485,   824,   261,   262,
     637,   437,  1223,     0,  1016,     0,     0,   263,   264,     0,
       0,     0,     0,     0,     0,     0,     0,  1020,   265,     0,
    1021,  1022,     0,  1025,  1026,  1027,  1028,   247,   245,  1029,
       0,     0,  1030,     0,   247,   245,  1031,  1032,     0,     0,
     268,   246,     0,     0,     0,  1034,     0,   248,   246,  1035,
       0,  1012,  1036,  1037,   248,  1038,     0,     0,  1039,  1005,
     269,  1040,     0,     0,     0,     0,  1042,     0,     0,     0,
    1043,     0,     0,   240,   241,   242,   243,     0,     0,     0,
       0,  1045,     0,     0,  1046,     0,     0,  1047,  1048,     0,
       0,  1049,     0,     0,     0,  1051,     0,  1052,     0,     0,
       0,  1053,  1054,  1055,     0,  1057,     0,     0,     0,  1058,
    1059,     0,  1060,     0,     0,  1061,     0,     0,  1062,     0,
    1063,     0,     0,  1064,  1065,  1066,  1067,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1069,     0,  1070,     0,     0,  1071,     0,     0,  1072,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     479,     0,     0,   479,   464,     0,     0,   464,     0,     0,
       0,     0,     0,     0,   472,     0,     0,   472,     0,     0,
       0,  1093,     0,   470,     0,     0,   470,   465,     0,     0,
     465,  1108,     0,  1110,  1111,  1111,     0,     0,     0,     0,
     466,     0,  1119,   466,   467,     0,     0,   467,     0,     0,
       0,   247,   245,   468,  1132,     0,   468,     0,     0,  1137,
     247,   245,  1140,  1141,  1142,   246,  1144,     0,     0,  1148,
       0,   248,     0,  1003,   246,     0,  1075,     0,   469,     0,
     248,   469,     0,     0,     0,  1078,     0,     0,  1155,     0,
       0,   471,  1159,  1160,   471,   473,  1165,     0,   473,     0,
       0,  1170,     0,     0,   474,     0,     0,   474,  1178,  1179,
       0,     0,     0,   475,     0,     0,   475,   476,     0,     0,
     476,     0,     0,     0,     0,  1193,     0,  1195,  1196,     0,
     247,   245,   247,   245,   477,     0,     0,   477,     0,     0,
       0,     0,     0,     0,   246,     0,   246,     0,     0,     0,
     248,     0,   248,     0,  1216,  1150,     0,     0,     0,  1218,
       0,  1221,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1229,     0,     0,     0,   306,     0,     0,
     641,   641,   641,     0,     0,     0,     0,     0,     0,   641,
     641,   641,  1242,   641,   641,     0,     0,     0,     0,     0,
     641,   641,     0,     0,     0,     0,     0,   677,   677,   677,
     641,     0,     0,   641,     0,  1256,   641,  1257,     0,   677,
    1260,     0,     0,     0,   641,   677,   677,   677,     0,   641,
       0,   641,     0,     0,     0,     0,   677,   677,     0,   677,
       0,  1267,  1268,     0,     0,   641,     0,     0,     0,     0,
       0,     0,     0,   677,     0,     0,  1270,     0,     0,   641,
     641,     0,     0,   641,     0,     0,     0,     0,     0,     0,
       0,   641,   641,     0,     0,     0,     0,  1284,     0,     0,
       0,     0,     0,     0,     0,     0,   677,   677,     0,   667,
       0,     0,     0,   671,   672,   673,   674,   676,   681,   684,
       0,   680,   683,   686,   691,     0,     0,     0,     0,   696,
       0,     0,   306,   698,     0,   706,   709,   712,     0,   708,
     711,   714,     0,     0,   721,     0,   731,   734,     0,   738,
     733,   736,     0,   740,     0,     0,     0,     0,     0,   751,
     752,   306,   754,   755,     0,     0,     0,   757,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   789,     0,     0,   792,   795,     0,     0,
     794,   797,     0,     0,     0,     0,     0,     0,     0,     0,
     306,     0,   100,   101,   102,   103,   104,   105,   106,    37,
     107,   108,    38,    39,    40,    41,    42,    43,    44,    45,
       0,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,   109,   110,   111,   112,   113,
       0,     0,   114,   115,     0,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,     0,
       0,     0,   130,   131,     0,     0,     0,   132,     0,   133,
     134,     0,   135,     0,   136,   137,   138,     0,     0,   139,
     140,   141,    73,   142,   306,   143,   144,   145,     0,     0,
       0,   146,   147,   148,   149,   150,   151,   152,   153,     0,
       0,     0,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,     0,   164,   165,   166,   167,     0,     0,   168,
     169,   170,   171,   172,   173,   174,     0,     0,   175,   176,
     177,   178,   179,   180,   181,   182,   183,     0,   184,   185,
     186,   187,   188,   189,   190,   191,   192,     0,     0,   193,
     194,   195,   196,   197,   198,   199,   200,   201,     0,     0,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,     0,   216,    78,   217,   505,   506,
     507,   508,   509,   510,   511,    37,   512,   513,    38,    39,
      40,    41,    42,    43,    44,    45,     0,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,   514,   515,   516,   517,   518,     0,     0,   519,   520,
       0,   521,   522,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   534,     0,     0,     0,   535,   536,
       0,     0,     0,   618,     0,     0,   537,     0,   538,     0,
     539,   540,   541,     0,     0,   542,   543,   544,   619,   545,
       0,   546,   547,   548,     0,     0,     0,   549,   550,   551,
     552,   553,   554,   555,   556,     0,     0,     0,   557,   558,
     559,   560,   561,   562,   563,   564,   565,   566,     0,   567,
     568,   569,   570,     0,     0,   571,   572,   573,   574,   575,
     576,   577,     0,     0,   578,   579,   580,   581,   582,   583,
     584,   585,   620,     0,   587,   588,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   589,   590,   591,   592,   593,
     594,   595,   596,   597,     0,     0,   598,   599,   600,   601,
     602,   603,   604,   605,   606,   607,   608,   609,   610,   611,
       0,   612,    94,    95,   505,   506,   507,   508,   509,   510,
     511,    37,   512,   513,    38,    39,    40,    41,    42,    43,
      44,    45,     0,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,   514,   515,   516,
     517,   518,     0,     0,   519,   520,     0,   521,   522,   523,
     524,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,     0,     0,     0,   535,   536,     0,     0,     0,     0,
       0,     0,   537,     0,   538,     0,   539,   540,   541,     0,
       0,   542,   543,   544,   619,   545,     0,   546,   547,   548,
       0,     0,     0,   549,   550,   551,   552,   553,   554,   555,
     556,     0,     0,     0,   557,   558,   559,   560,   561,   562,
     563,   564,   565,   566,     0,   567,   568,   569,   570,     0,
       0,   571,   572,   573,   574,   575,   576,   577,     0,     0,
     578,   579,   580,   581,   582,   583,   584,   585,   586,     0,
     587,   588,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   589,   590,   591,   592,   593,   594,   595,   596,   597,
       0,     0,   598,   599,   600,   601,   602,   603,   604,   605,
     606,   607,   608,   609,   610,   611,     0,   612,    94,    95,
     100,   101,   102,   103,   104,   105,   106,    37,   107,   108,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,   109,   110,   111,   112,   113,     0,     0,
     114,   115,     0,   116,   117,   118,   119,   120,   121,   122,
     123,   124,   125,   126,   127,   128,   129,     0,     0,     0,
     130,   131,     0,     0,     0,   132,     0,   635,   134,     0,
     135,     0,   136,   137,   138,     0,     0,   139,   140,   141,
      73,   142,     0,   143,   144,   145,     0,     0,     0,   146,
     147,   148,   149,   150,   151,   152,   153,     0,     0,     0,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
       0,   164,   165,   166,   167,     0,     0,   168,   169,   170,
     171,   172,   173,   174,     0,     0,   175,   176,   177,   178,
     179,   180,   181,   182,   183,     0,   184,   185,   186,   187,
     188,   189,   190,   191,   192,     0,     0,   193,   194,   195,
     196,   197,   198,   199,   200,   201,     0,     0,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,   213,
     214,   215,     0,   216,    78,   505,   506,   507,   508,   509,
     510,   511,     0,   512,   513,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   514,   515,
     516,   517,   518,     0,     0,   519,   520,     0,   521,   522,
     523,   524,   525,   526,   527,   528,   529,   530,   531,   532,
     533,   534,     0,     0,     0,   535,   536,     0,     0,     0,
       0,     0,     0,   537,     0,   538,     0,   539,   540,   541,
       0,     0,   542,   543,   544,     0,   545,     0,   546,   547,
     548,     0,     0,     0,   549,   550,   551,   552,   553,   554,
     555,   556,     0,     0,     0,   557,   558,   559,   560,   561,
     562,   563,   564,   565,   566,     0,   567,   568,   569,   570,
       0,     0,   571,   572,   573,   574,   575,   576,   577,     0,
       0,   578,   579,   580,   581,   582,   583,   584,   585,   586,
       0,   587,   588,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   589,   590,   591,   592,   593,   594,   595,   596,
     597,     0,     0,   598,   599,   600,   601,   602,   603,   604,
     605,   606,   607,   608,   609,   610,   611,    37,   612,     0,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    92,     0,    37,
       0,     0,    38,    39,    40,    41,    42,    43,    44,    45,
      93,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,   228,   229,   230,     0,     0,
     231,   232,   233,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   234,   235,   236,     0,     0,   626,
       0,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,   627,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,    94,    95,    38,    39,    40,    41,
      42,    43,    44,    45,     0,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   240,   241,
     242,   243,     0,   823,     0,    37,    94,    95,    38,    39,
      40,    41,    42,    43,    44,    45,   619,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1080,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   619,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
      94,    95,    38,    39,    40,    41,    42,    43,    44,    45,
       0,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,     0,     0,     0,     0,   256,
     257,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   228,   229,
     230,     0,     0,   231,   232,   233,     0,   633,     0,   798,
       0,     0,    94,    95,     0,     0,   258,   259,     0,     0,
       0,     0,    73,   260,     0,     0,     0,   234,   235,   236,
       0,     0,     0,     0,     0,     0,     0,     0,   237,   238,
     239,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,   263,   264,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    78,     0,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   240,   241,   242,   243,   282,   283,   284,   256,   257,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   228,   229,   230,
       0,     0,   231,   232,   233,     0,   638,     0,     0,     0,
       0,     0,     0,     0,     0,   258,   259,     0,     0,     0,
       0,     0,   260,     0,     0,     0,   234,   235,   236,     0,
       0,     0,     0,     0,     0,     0,     0,   237,   238,   239,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   265,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   311,   312,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   269,   270,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     240,   241,   242,   243,   282,   283,   284,   256,   257,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   228,   229,   230,     0,
       0,   231,   232,   233,     0,  1017,     0,     0,     0,     0,
       0,     0,     0,     0,   258,   259,     0,     0,     0,     0,
       0,   260,     0,     0,     0,   234,   235,   236,     0,     0,
       0,     0,     0,     0,     0,     0,   237,   238,   239,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   261,   262,     0,     0,     0,     0,
       0,     0,     0,   263,   264,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   311,   312,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   240,
     241,   242,   243,   282,   283,   284,   256,   257,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   228,   229,   230,     0,     0,
     231,   232,   233,     0,  1018,     0,     0,     0,     0,     0,
       0,     0,     0,   258,   259,     0,     0,     0,     0,     0,
     260,     0,     0,     0,   234,   235,   236,     0,     0,     0,
       0,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   265,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   311,   312,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   240,   241,
     242,   243,   282,   283,   284,   256,   257,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   228,   229,   230,     0,     0,   231,
     232,   233,     0,  1086,     0,     0,     0,     0,     0,     0,
       0,     0,   258,   259,     0,     0,     0,     0,     0,   260,
       0,     0,     0,   234,   235,   236,     0,     0,     0,     0,
       0,     0,     0,     0,   237,   238,   239,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   261,   262,     0,     0,     0,     0,     0,     0,
       0,   263,   264,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   311,   312,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   240,   241,   242,
     243,   282,   283,   284,   256,   257,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   228,   229,   230,     0,     0,   231,   232,
     233,     0,  1177,     0,     0,     0,     0,     0,     0,     0,
       0,   258,   259,     0,     0,     0,     0,     0,   260,     0,
       0,     0,   234,   235,   236,     0,     0,     0,     0,     0,
       0,     0,     0,   237,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   311,   312,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   240,   241,   242,   243,
     282,   283,   284,   256,   257,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   228,   229,   230,     0,     0,   231,   232,   233,
       0,  1191,     0,     0,     0,     0,     0,     0,     0,     0,
     258,   259,     0,     0,     0,     0,     0,   260,     0,     0,
       0,   234,   235,   236,     0,     0,     0,     0,     0,     0,
       0,     0,   237,   238,   239,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     261,   262,     0,     0,     0,     0,     0,     0,     0,   263,
     264,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     265,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     311,   312,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   268,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   240,   241,   242,   243,   282,
     283,   284,   256,   257,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   228,   229,   230,     0,     0,   231,   232,   233,     0,
    1200,     0,     0,     0,     0,     0,     0,     0,     0,   258,
     259,     0,     0,     0,     0,     0,   260,     0,     0,     0,
     234,   235,   236,     0,     0,     0,     0,     0,     0,     0,
       0,   237,   238,   239,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   265,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   311,
     312,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   269,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   240,   241,   242,   243,   282,   283,
     284,   256,   257,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     228,   229,   230,     0,     0,   231,   232,   233,     0,  1201,
       0,     0,     0,     0,     0,     0,     0,     0,   258,   259,
       0,     0,     0,     0,     0,   260,     0,     0,     0,   234,
     235,   236,     0,     0,     0,     0,     0,     0,     0,     0,
     237,   238,   239,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,   263,   264,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   311,   312,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     268,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   240,   241,   242,   243,   282,   283,   284,
     256,   257,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   228,
     229,   230,     0,     0,   231,   232,   233,     0,  1202,     0,
       0,     0,     0,     0,     0,     0,     0,   258,   259,     0,
       0,     0,     0,     0,   260,     0,     0,     0,   234,   235,
     236,     0,     0,     0,     0,     0,     0,     0,     0,   237,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   261,   262,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   265,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   311,   312,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   269,
     270,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   240,   241,   242,   243,   282,   283,   284,   256,
     257,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   228,   229,
     230,     0,     0,   231,   232,   233,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   258,   259,     0,     0,
       0,     0,     0,   260,     0,     0,     0,   234,   235,   236,
       0,     0,     0,     0,     0,     0,     0,     0,   237,   238,
     239,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,   263,   264,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   240,   241,   242,   243,   282,   283,   284,   256,   257,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   228,   229,   230,
       0,     0,   231,   232,   233,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   258,   259,     0,     0,     0,
       0,     0,   260,     0,     0,     0,   234,   235,   236,     0,
       0,     0,     0,     0,     0,     0,     0,   237,   238,   239,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   265,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   311,   312,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   269,   270,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     240,   241,   242,   243,   282,   283,   284,   256,   257,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   228,   229,   230,     0,
       0,   231,   232,   233,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   258,   259,     0,     0,     0,     0,
       0,   260,     0,     0,     0,   234,   235,   236,     0,     0,
       0,     0,     0,     0,     0,     0,   237,   238,   239,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   261,   262,     0,     0,     0,     0,
       0,     0,     0,   263,   264,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   640,   312,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   240,
     241,   242,   243,   282,   283,   284,   256,   257,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   228,   229,   230,     0,     0,
     231,   232,   233,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   258,   259,     0,     0,     0,     0,     0,
     260,     0,     0,     0,   234,   235,   236,     0,     0,     0,
       0,     0,     0,     0,     0,   237,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   265,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   640,   675,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   240,   241,
     242,   243,   282,   283,   284,   256,   257,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   228,   229,   230,     0,     0,   231,
     232,   233,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   258,   259,     0,     0,     0,     0,     0,   260,
       0,     0,     0,   234,   235,   236,     0,     0,     0,     0,
       0,     0,     0,     0,   237,   238,   239,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   261,   262,     0,     0,     0,     0,     0,     0,
       0,   263,   264,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   441,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   240,   241,   242,
     243,   282,   283,   284,   444,   445,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   446,   447,   448,     0,     0,   449,   450,
     451,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   258,   259,     0,     0,     0,     0,     0,   260,     0,
       0,     0,   452,   453,   454,     0,     0,     0,     0,     0,
       0,     0,     0,   455,   456,   457,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   311,   458,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   269,   444,   445,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   459,   460,   461,   462,
     282,   283,   284,   446,   447,   448,     0,     0,   449,   450,
     451,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   258,   259,     0,     0,     0,     0,     0,   260,     0,
       0,     0,   452,   453,   454,     0,     0,     0,     0,     0,
       0,     0,     0,   455,   456,   457,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   311,   828,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   269,     0,     0,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   459,   460,   461,   462,
     282,   283,   284,   228,   229,   230,     0,     0,   231,   232,
     233,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   258,   259,     0,     0,     0,     0,     0,   260,     0,
       0,     0,   234,   235,   236,     0,     0,     0,     0,   647,
     647,   647,     0,   237,   238,   239,     0,     0,   647,   647,
     647,     0,   647,   647,     0,     0,     0,     0,     0,   647,
     647,   261,   262,     0,     0,     0,     0,     0,     0,   647,
     263,   264,   647,     0,     0,   647,     0,     0,     0,     0,
       0,   265,     0,   647,     0,     0,     0,     0,   647,     0,
     647,   999,     0,     0,     0,     0,     0,   648,   649,     0,
       0,     0,     0,   268,   647,   657,   658,   659,     0,   661,
     662,     0,     0,     0,     0,     0,   668,   669,   647,   647,
       0,     0,   647,   269,     0,     0,   687,     0,     0,   690,
     647,   647,   693,     0,     0,     0,   240,   241,   242,   243,
     705,     0,     0,     0,     0,   716,     0,   718,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   746,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   763,   764,     0,     0,   769,
       0,     0,     0,     0,     0,     0,     0,   777,   778
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,   502,    18,    77,    17,    22,    21,    21,   614,  1169,
      25,    25,    17,    77,    17,    93,    19,   828,    96,    93,
      21,    17,    96,   627,    25,   629,    21,   664,   665,    93,
      25,    21,    96,    93,   128,    25,    96,   754,    93,    88,
      89,    96,    93,   159,   158,    96,    95,    75,    76,    77,
     159,    80,   159,    82,  1008,    93,   159,  1011,    96,    93,
      82,     0,    96,  1223,   159,    27,    28,    29,    93,    31,
      79,    96,   789,    51,    52,   159,   170,   572,   573,   128,
     129,    80,   198,   210,   211,   212,   213,   158,   137,   138,
     119,   621,   622,    93,   159,   124,    96,   119,   159,   148,
     159,    80,   124,    15,    42,    10,    93,    20,   116,    96,
      93,   158,   158,    96,   158,   158,   158,   158,   158,    93,
      80,   170,    96,   158,    80,   158,   158,   158,    93,    37,
      80,    96,    93,    80,   158,    96,   637,   158,   158,   158,
     158,   190,    25,    80,    80,    80,   505,   506,   507,    93,
      80,   200,    96,    80,   183,   514,   515,   516,    80,   518,
     519,   183,    80,    80,   158,   666,   525,   526,    19,   158,
     158,    80,   158,   532,   533,   534,   535,   205,   158,   538,
      80,   158,   541,   158,    80,   544,   158,   158,   158,   158,
     549,   550,   551,   552,   158,   554,    80,   556,  1009,   805,
     158,   158,   561,   562,    80,   564,    18,    17,    17,    17,
      80,   570,    80,    17,   715,    70,    71,    72,    80,   578,
      75,    76,    77,  1029,  1030,   584,   585,    80,  1034,   588,
      17,    80,  1038,  1039,  1040,    80,    80,   596,   597,  1045,
    1046,    80,  1048,    80,    99,   100,   101,    13,    80,    80,
      80,  1057,   611,   612,    80,   110,   111,   112,    17,    80,
      80,    80,    80,    80,  1070,  1071,    80,    17,   627,    80,
     629,   151,   152,   153,   154,   155,   156,   157,    80,    17,
      80,    80,    80,    17,    80,    80,    80,    80,    80,    14,
      80,    80,    80,  1099,    80,  1101,  1102,    80,    80,    80,
      80,    80,    17,   158,    80,    80,    17,    80,   809,    80,
       8,    17,    10,    80,    22,    13,    14,    15,    16,    17,
      18,    19,    20,    80,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,   203,   204,
     205,   206,    80,    88,    89,    25,    80,    55,    70,    71,
      95,   533,   534,    75,    76,    22,    80,    80,    88,    89,
      80,    80,   544,    17,    17,    95,    80,    80,   550,   551,
     552,    80,    80,    80,    80,    80,    84,    99,   100,   561,
     562,    80,   564,   128,   129,    93,    80,    80,   110,   111,
      80,    80,   137,   138,  1008,    80,   578,  1011,   128,   129,
      17,    80,  1049,   148,    80,    80,    80,   137,   138,    80,
      80,  1058,  1059,  1060,    80,   123,   500,   125,   148,    80,
     508,    80,   510,    80,   517,   170,    30,   520,    80,   611,
     612,   513,   458,    80,    80,    80,    80,   159,    80,    79,
     170,   158,    80,  1259,   537,   190,    80,    80,    79,   542,
     543,    79,   545,   546,    79,    79,    24,    16,   540,    79,
      25,   169,    25,    79,   557,   558,    40,    25,    80,    80,
      80,  1287,    79,   566,   499,   499,    79,   185,    80,   187,
     568,    80,    80,    34,  1100,    23,   579,    26,   499,   582,
     503,    43,    79,   586,   499,    80,    79,    79,    79,   499,
      80,    36,    25,    25,    79,    35,    79,    79,   590,   591,
      79,    32,    79,    28,    80,    79,   598,   599,   600,   601,
     602,   603,   604,   605,   606,   607,    80,    80,   610,    25,
      80,    80,    80,   621,   622,    80,    79,   621,   622,   627,
      80,   629,    79,   627,    80,   629,    80,   621,   622,    80,
      38,   621,   622,   627,    80,   629,   621,   622,   640,    79,
     621,   622,   627,    80,   629,    79,   627,    80,   629,   651,
      80,   653,   654,   621,   622,    80,    80,   621,   622,   627,
      80,   629,    80,   627,    79,   629,   621,   622,   670,   616,
     613,   618,   627,    80,   629,   620,   620,   623,   613,    80,
     613,    80,    79,    44,    80,    80,   688,   613,    80,   620,
      80,   621,   622,    80,    79,   620,    80,   627,   700,   629,
     620,   703,   704,    80,   621,   622,    33,    29,   621,   622,
     627,    80,   629,    80,   627,   717,   629,   621,   622,  1008,
      80,    80,  1011,   627,    80,   629,   621,   622,    79,    39,
     621,   622,   627,    80,   629,   737,   627,    80,   629,   741,
      80,   743,    80,   745,    80,    70,    80,   621,   622,    80,
      80,   753,    80,   627,    80,   629,    39,   759,   760,    84,
     762,    80,    80,   765,    80,    80,   768,    80,   770,    80,
      41,   773,   774,   775,   776,    80,    80,    80,    80,    80,
      70,    71,    72,    80,    80,    75,    76,    77,   790,    79,
      31,    26,    80,    80,    80,    80,    80,    45,    88,    89,
     802,    80,    80,    80,    80,    95,    80,    80,   812,    99,
     100,   101,    80,    80,    80,    80,    80,    80,   629,   255,
     110,   111,   112,   498,  1009,   997,   811,  1076,   586,  1077,
    1027,  1272,  1285,  1260,  1280,  1037,    96,   623,   128,   129,
     503,    76,  1166,    -1,   846,    -1,    -1,   137,   138,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   859,   148,    -1,
     862,   863,    -1,   865,   866,   867,   868,   812,   812,   871,
      -1,    -1,   874,    -1,   819,   819,   878,   881,    -1,    -1,
     170,   812,    -1,    -1,    -1,   887,    -1,   812,   819,   891,
      -1,   836,   894,   895,   819,   897,    -1,    -1,   900,   819,
     190,   903,    -1,    -1,    -1,    -1,   908,    -1,    -1,    -1,
     912,    -1,    -1,   203,   204,   205,   206,    -1,    -1,    -1,
      -1,   923,    -1,    -1,   926,    -1,    -1,   929,   930,    -1,
      -1,   933,    -1,    -1,    -1,   937,    -1,   939,    -1,    -1,
      -1,   943,   944,   945,    -1,   947,    -1,    -1,    -1,   951,
     952,    -1,   954,    -1,    -1,   957,    -1,    -1,   960,    -1,
     962,    -1,    -1,   965,   966,   967,   968,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     982,    -1,   984,    -1,    -1,   987,    -1,    -1,   992,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1008,    -1,    -1,  1011,  1008,    -1,    -1,  1011,    -1,    -1,
      -1,    -1,    -1,    -1,  1008,    -1,    -1,  1011,    -1,    -1,
      -1,  1023,    -1,  1008,    -1,    -1,  1011,  1008,    -1,    -1,
    1011,  1033,    -1,  1035,  1036,  1037,    -1,    -1,    -1,    -1,
    1008,    -1,  1044,  1011,  1008,    -1,    -1,  1011,    -1,    -1,
      -1,   996,   996,  1008,  1056,    -1,  1011,    -1,    -1,  1061,
    1005,  1005,  1064,  1065,  1066,   996,  1068,    -1,    -1,  1073,
      -1,   996,    -1,  1077,  1005,    -1,   996,    -1,  1008,    -1,
    1005,  1011,    -1,    -1,    -1,  1005,    -1,    -1,  1090,    -1,
      -1,  1008,  1094,  1095,  1011,  1008,  1098,    -1,  1011,    -1,
      -1,  1103,    -1,    -1,  1008,    -1,    -1,  1011,  1110,  1111,
      -1,    -1,    -1,  1008,    -1,    -1,  1011,  1008,    -1,    -1,
    1011,    -1,    -1,    -1,    -1,  1127,    -1,  1129,  1130,    -1,
    1075,  1075,  1077,  1077,  1008,    -1,    -1,  1011,    -1,    -1,
      -1,    -1,    -1,    -1,  1075,    -1,  1077,    -1,    -1,    -1,
    1075,    -1,  1077,    -1,  1156,  1075,    -1,    -1,    -1,  1161,
      -1,  1163,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1175,    -1,    -1,    -1,   502,    -1,    -1,
     505,   506,   507,    -1,    -1,    -1,    -1,    -1,    -1,   514,
     515,   516,  1194,   518,   519,    -1,    -1,    -1,    -1,    -1,
     525,   526,    -1,    -1,    -1,    -1,    -1,   532,   533,   534,
     535,    -1,    -1,   538,    -1,  1217,   541,  1219,    -1,   544,
    1222,    -1,    -1,    -1,   549,   550,   551,   552,    -1,   554,
      -1,   556,    -1,    -1,    -1,    -1,   561,   562,    -1,   564,
      -1,  1243,  1244,    -1,    -1,   570,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   578,    -1,    -1,  1258,    -1,    -1,   584,
     585,    -1,    -1,   588,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   596,   597,    -1,    -1,    -1,    -1,  1279,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   611,   612,    -1,   524,
      -1,    -1,    -1,   528,   529,   530,   531,   532,   533,   534,
      -1,   532,   533,   534,   539,    -1,    -1,    -1,    -1,   544,
      -1,    -1,   637,   544,    -1,   550,   551,   552,    -1,   550,
     551,   552,    -1,    -1,   559,    -1,   561,   562,    -1,   564,
     561,   562,    -1,   564,    -1,    -1,    -1,    -1,    -1,   574,
     575,   666,   577,   578,    -1,    -1,    -1,   578,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   608,    -1,    -1,   611,   612,    -1,    -1,
     611,   612,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     715,    -1,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    -1,    53,    54,    -1,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    73,    74,    -1,    -1,    -1,    78,    -1,    80,
      81,    -1,    83,    -1,    85,    86,    87,    -1,    -1,    90,
      91,    92,    93,    94,   809,    96,    97,    98,    -1,    -1,
      -1,   102,   103,   104,   105,   106,   107,   108,   109,    -1,
      -1,    -1,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,    -1,   124,   125,   126,   127,    -1,    -1,   130,
     131,   132,   133,   134,   135,   136,    -1,    -1,   139,   140,
     141,   142,   143,   144,   145,   146,   147,    -1,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,   160,
     161,   162,   163,   164,   165,   166,   167,   168,    -1,    -1,
     171,   172,   173,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,   184,    -1,   186,   187,   188,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    -1,    -1,    -1,    73,    74,
      -1,    -1,    -1,    78,    -1,    -1,    81,    -1,    83,    -1,
      85,    86,    87,    -1,    -1,    90,    91,    92,    93,    94,
      -1,    96,    97,    98,    -1,    -1,    -1,   102,   103,   104,
     105,   106,   107,   108,   109,    -1,    -1,    -1,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,    -1,   124,
     125,   126,   127,    -1,    -1,   130,   131,   132,   133,   134,
     135,   136,    -1,    -1,   139,   140,   141,   142,   143,   144,
     145,   146,   147,    -1,   149,   150,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   160,   161,   162,   163,   164,
     165,   166,   167,   168,    -1,    -1,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
      -1,   186,   187,   188,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    -1,    -1,    53,    54,    -1,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    -1,    -1,    -1,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    81,    -1,    83,    -1,    85,    86,    87,    -1,
      -1,    90,    91,    92,    93,    94,    -1,    96,    97,    98,
      -1,    -1,    -1,   102,   103,   104,   105,   106,   107,   108,
     109,    -1,    -1,    -1,   113,   114,   115,   116,   117,   118,
     119,   120,   121,   122,    -1,   124,   125,   126,   127,    -1,
      -1,   130,   131,   132,   133,   134,   135,   136,    -1,    -1,
     139,   140,   141,   142,   143,   144,   145,   146,   147,    -1,
     149,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   160,   161,   162,   163,   164,   165,   166,   167,   168,
      -1,    -1,   171,   172,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,    -1,   186,   187,   188,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    -1,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      73,    74,    -1,    -1,    -1,    78,    -1,    80,    81,    -1,
      83,    -1,    85,    86,    87,    -1,    -1,    90,    91,    92,
      93,    94,    -1,    96,    97,    98,    -1,    -1,    -1,   102,
     103,   104,   105,   106,   107,   108,   109,    -1,    -1,    -1,
     113,   114,   115,   116,   117,   118,   119,   120,   121,   122,
      -1,   124,   125,   126,   127,    -1,    -1,   130,   131,   132,
     133,   134,   135,   136,    -1,    -1,   139,   140,   141,   142,
     143,   144,   145,   146,   147,    -1,   149,   150,   151,   152,
     153,   154,   155,   156,   157,    -1,    -1,   160,   161,   162,
     163,   164,   165,   166,   167,   168,    -1,    -1,   171,   172,
     173,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,    -1,   186,   187,     3,     4,     5,     6,     7,
       8,     9,    -1,    11,    12,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    47,
      48,    49,    50,    -1,    -1,    53,    54,    -1,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    -1,    -1,    -1,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    81,    -1,    83,    -1,    85,    86,    87,
      -1,    -1,    90,    91,    92,    -1,    94,    -1,    96,    97,
      98,    -1,    -1,    -1,   102,   103,   104,   105,   106,   107,
     108,   109,    -1,    -1,    -1,   113,   114,   115,   116,   117,
     118,   119,   120,   121,   122,    -1,   124,   125,   126,   127,
      -1,    -1,   130,   131,   132,   133,   134,   135,   136,    -1,
      -1,   139,   140,   141,   142,   143,   144,   145,   146,   147,
      -1,   149,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   160,   161,   162,   163,   164,   165,   166,   167,
     168,    -1,    -1,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   180,   181,   182,   183,   184,    10,   186,    -1,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    80,    -1,    10,
      -1,    -1,    13,    14,    15,    16,    17,    18,    19,    20,
      93,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    70,    71,    72,    -1,    -1,
      75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    99,   100,   101,    -1,    -1,    80,
      -1,    -1,    -1,    -1,    -1,   110,   111,   112,    -1,    -1,
      -1,    -1,    93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    10,   187,   188,    13,    14,    15,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   203,   204,
     205,   206,    -1,    80,    -1,    10,   187,   188,    13,    14,
      15,    16,    17,    18,    19,    20,    93,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    93,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    10,
     187,   188,    13,    14,    15,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    -1,    -1,    -1,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,    80,
      -1,    -1,   187,   188,    -1,    -1,    88,    89,    -1,    -1,
      -1,    -1,    93,    95,    -1,    -1,    -1,    99,   100,   101,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,   111,
     112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,   138,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   158,   159,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   187,    -1,   190,   191,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,
      -1,    -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,    -1,
      -1,    -1,    95,    -1,    -1,    -1,    99,   100,   101,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,   111,   112,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   128,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,   138,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   158,   159,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   190,   191,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    88,    89,    -1,    -1,    -1,    -1,
      -1,    95,    -1,    -1,    -1,    99,   100,   101,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   110,   111,   112,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,   138,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   158,   159,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,
      75,    76,    77,    -1,    79,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      95,    -1,    -1,    -1,    99,   100,   101,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   110,   111,   112,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   128,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   158,   159,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,
      -1,    -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   110,   111,   112,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   158,   159,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,
      -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   110,   111,   112,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   158,   159,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   190,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,    51,    52,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,    77,
      -1,    79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,
      -1,    99,   100,   101,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   110,   111,   112,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,
     138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     158,   159,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   190,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    70,    71,    72,    -1,    -1,    75,    76,    77,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,
      99,   100,   101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   110,   111,   112,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,   138,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   158,
     159,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   170,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   190,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      70,    71,    72,    -1,    -1,    75,    76,    77,    -1,    79,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,    99,
     100,   101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     110,   111,   112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,   138,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   158,   159,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     170,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     190,   191,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,
      71,    72,    -1,    -1,    75,    76,    77,    -1,    79,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    95,    -1,    -1,    -1,    99,   100,
     101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,
     111,   112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   137,   138,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   158,   159,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   170,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   190,
     191,   192,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,    51,
      52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,
      72,    -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    95,    -1,    -1,    -1,    99,   100,   101,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,   111,
     112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,   138,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   158,   159,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   190,   191,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,
      -1,    -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,    -1,
      -1,    -1,    95,    -1,    -1,    -1,    99,   100,   101,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,   111,   112,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   128,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,   138,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   158,   159,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   190,   191,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,    51,    52,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,
      -1,    75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    88,    89,    -1,    -1,    -1,    -1,
      -1,    95,    -1,    -1,    -1,    99,   100,   101,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   110,   111,   112,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,   138,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   158,   159,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,
      75,    76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      95,    -1,    -1,    -1,    99,   100,   101,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   110,   111,   112,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   128,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   158,   159,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,    51,    52,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,
      76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,
      -1,    -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   110,   111,   112,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   159,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,
      -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   110,   111,   112,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   158,   159,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   190,    51,    52,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,
      -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   110,   111,   112,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   158,   159,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   190,    -1,    -1,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,    70,    71,    72,    -1,    -1,    75,    76,
      77,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    95,    -1,
      -1,    -1,    99,   100,   101,    -1,    -1,    -1,    -1,   505,
     506,   507,    -1,   110,   111,   112,    -1,    -1,   514,   515,
     516,    -1,   518,   519,    -1,    -1,    -1,    -1,    -1,   525,
     526,   128,   129,    -1,    -1,    -1,    -1,    -1,    -1,   535,
     137,   138,   538,    -1,    -1,   541,    -1,    -1,    -1,    -1,
      -1,   148,    -1,   549,    -1,    -1,    -1,    -1,   554,    -1,
     556,   158,    -1,    -1,    -1,    -1,    -1,   506,   507,    -1,
      -1,    -1,    -1,   170,   570,   514,   515,   516,    -1,   518,
     519,    -1,    -1,    -1,    -1,    -1,   525,   526,   584,   585,
      -1,    -1,   588,   190,    -1,    -1,   535,    -1,    -1,   538,
     596,   597,   541,    -1,    -1,    -1,   203,   204,   205,   206,
     549,    -1,    -1,    -1,    -1,   554,    -1,   556,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   570,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   584,   585,    -1,    -1,   588,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   596,   597
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   210,   211,   212,   213,   215,   158,   216,   159,   238,
     159,   422,   159,   417,     0,   159,   217,   239,   423,   418,
     151,   152,   153,   154,   155,   156,   157,   219,   220,   221,
     222,   224,   225,   226,   227,    79,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    80,    84,    93,   123,   125,   169,   185,   187,   240,
     241,   250,   253,   254,   256,   257,   258,   259,   264,   266,
     268,   309,    80,    93,   187,   188,   234,   267,   268,   424,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      73,    74,    78,    80,    81,    83,    85,    86,    87,    90,
      91,    92,    94,    96,    97,    98,   102,   103,   104,   105,
     106,   107,   108,   109,   113,   114,   115,   116,   117,   118,
     119,   120,   121,   122,   124,   125,   126,   127,   130,   131,
     132,   133,   134,   135,   136,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   171,   172,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   186,   188,   257,   265,
     266,   269,   309,   310,   420,   421,   450,   159,    70,    71,
      72,    75,    76,    77,    99,   100,   101,   110,   111,   112,
     203,   204,   205,   206,   223,   286,   287,   288,   289,   238,
     159,   159,   223,   159,   218,    80,    51,    52,    88,    89,
      95,   128,   129,   137,   138,   148,   158,   159,   170,   190,
     191,   192,   193,   194,   195,   196,   197,   198,   199,   200,
     201,   202,   207,   208,   209,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   443,   444,   445,
     447,   158,   159,   291,   293,   297,   298,   301,   302,   305,
     312,   313,   314,   315,   316,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   356,   357,   358,   359,   360,   361,   362,
     365,   366,   367,   377,   378,   379,   380,   381,   382,   383,
     384,   385,   386,   387,   388,   389,   390,   391,   393,   394,
     396,   397,   398,   401,   402,   403,   404,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   432,   433,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   451,   452,
     453,   454,   455,   456,   457,   458,   459,   462,   463,   464,
     465,   466,   467,   468,   469,   470,   471,   218,   270,   280,
     158,   159,   242,   291,    51,    52,    70,    71,    72,    75,
      76,    77,    99,   100,   101,   110,   111,   112,   159,   203,
     204,   205,   206,   232,   270,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   298,   302,
     425,   426,   427,   428,   429,   425,    70,    71,    75,    76,
      99,   100,   110,   111,   159,   416,   419,    80,   228,    42,
      15,   217,   446,   448,   292,     3,     4,     5,     6,     7,
       8,     9,    11,    12,    46,    47,    48,    49,    50,    53,
      54,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    73,    74,    81,    83,    85,
      86,    87,    90,    91,    92,    94,    96,    97,    98,   102,
     103,   104,   105,   106,   107,   108,   109,   113,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   124,   125,   126,
     127,   130,   131,   132,   133,   134,   135,   136,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   149,   150,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   171,   172,
     173,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   186,   306,    10,   260,   255,   243,    78,    93,
     147,   234,   311,   430,   431,   116,    80,    93,   229,   233,
     234,   223,   270,    79,   443,    80,   449,   450,    79,   293,
     158,   291,   294,   296,   297,   303,   304,   305,   304,   304,
     302,   158,   302,   158,   158,   299,   293,   304,   304,   304,
     299,   304,   304,   299,   158,   158,   158,   218,   304,   304,
     158,   218,   218,   218,   218,   159,   218,   291,   295,   297,
     303,   218,   295,   303,   218,   295,   303,   304,   158,   299,
     304,   218,   293,   304,   299,   299,   218,   295,   303,   299,
     158,   299,   300,   158,   158,   304,   218,   295,   303,   218,
     295,   303,   218,   295,   303,   158,   304,   158,   304,   299,
     299,   218,    88,    89,    95,   128,   129,   137,   138,   148,
     170,   218,   295,   303,   218,   295,   303,   158,   218,   295,
     303,   158,   299,   158,   302,   158,   304,   218,   400,   400,
     400,   218,   218,   158,   218,   218,   295,   303,   299,   158,
     158,   299,   158,   304,   304,   158,   299,   300,   158,   304,
     158,   293,   293,   158,   158,   158,   158,   304,   304,   293,
     293,   293,   293,   293,   293,   293,   293,   293,   293,   218,
     158,   293,   218,   295,   303,   218,   295,   303,    80,   257,
     266,   307,   308,   309,   290,    20,   261,   238,    80,    82,
     119,   124,   183,   244,   245,   249,   251,   252,   238,   158,
     223,   426,   426,    80,   431,   128,   170,   415,   159,   230,
     231,   232,   235,   297,   230,    80,    37,   443,   293,    80,
      80,    80,    80,   293,    80,   293,   293,    80,    80,    80,
      80,    80,    80,    80,    80,    80,   292,   292,   443,    25,
      80,    80,   293,    19,   372,    18,    17,    17,    17,    80,
      80,    17,    80,    80,    17,    80,    80,    80,   293,    80,
      80,    13,   355,    80,    80,    80,    80,    17,    80,    80,
      80,   293,    80,    80,   293,   293,    80,    17,    80,    80,
      17,    80,    80,    17,    80,    80,   443,    80,   293,    80,
      80,    80,    14,   395,    80,    80,    80,    80,    80,    80,
      80,    80,    80,    17,    80,    80,    17,    80,    80,   293,
      17,    80,    80,   293,    80,   293,    80,   293,    80,    25,
      80,    80,    80,    22,    22,   293,   395,    17,    80,    80,
      80,   293,   293,    80,   293,    80,    80,   293,    80,    80,
     293,    80,   293,    80,    80,   293,   293,   293,   293,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    80,    80,
      80,   395,   293,    80,    17,    80,    80,    17,    80,    80,
     293,   290,    30,   262,    79,   443,   158,   159,   278,   158,
     223,   246,   248,   270,    80,   223,    80,    80,   233,   236,
     237,   311,   288,    79,    79,    79,   293,    79,    79,    79,
     293,   293,   293,    24,   368,   293,   293,   293,   293,   293,
     293,   293,   270,    16,   293,   293,   293,   293,   293,   293,
     293,    79,   293,   293,    25,   293,   293,   293,   293,   293,
      79,   293,   293,   293,   293,   293,    25,   293,   293,   293,
     293,   293,   293,   293,   293,   293,   293,   293,    25,   293,
     293,   293,   270,    40,   263,   223,   243,   247,   223,   231,
      80,   237,   231,    80,    80,    80,    79,    80,    80,    80,
      34,   460,    79,   293,    27,    31,   371,   373,    23,   363,
      26,   375,   363,    43,   364,   364,   364,    79,   293,   364,
     293,   293,   392,   392,   364,   364,   364,    80,    79,   293,
     364,   364,    79,   364,   292,    80,    79,    36,   399,    25,
      25,    79,   293,   364,   292,   292,   292,   293,    79,    79,
     293,   293,   293,    79,   293,    79,   364,   364,   270,    80,
     223,   244,    79,   248,    79,   293,    35,   461,    80,   293,
     293,    32,   369,    28,   374,   293,   364,   290,   364,   364,
     293,    80,    80,    80,    80,    25,    80,    79,   293,   293,
      79,    79,    80,    80,    80,    80,    80,    80,    80,    80,
      80,    79,    80,   293,    38,   293,   293,    80,    80,    80,
      79,    79,    79,    80,    80,    79,    79,    79,    80,    80,
      80,    80,    80,    79,    80,    80,   293,    44,   293,    33,
     376,   293,    29,   460,    80,   461,    80,    80,    80,   293,
      80,    79,    80,    80,    80,    80,    80,    80,    80,    80,
      80,    80,   293,    39,    39,    80,    80,    80,    80,    80,
      80,    80,    80,    80,    80,    80,   293,   293,    41,   370,
     293,   461,    80,    80,    80,    80,    80,   293,   293,    80,
     293,   364,   371,    80,    80,    80,    80,    80,    80,    45,
     369,    80,    80,    80,   293,   376,    80,   370,    80,   364,
      80,    80
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   214,   215,   215,   215,   215,   216,   217,   217,   218,
     219,   219,   219,   219,   219,   219,   219,   220,   221,   222,
     223,   223,   223,   223,   224,   225,   226,   227,   228,   228,
     229,   229,   230,   231,   231,   231,   232,   232,   232,   232,
     232,   232,   232,   232,   232,   232,   232,   232,   232,   232,
     232,   232,   232,   232,   232,   232,   232,   232,   232,   232,
     232,   232,   232,   232,   232,   232,   232,   232,   232,   233,
     234,   234,   234,   235,   236,   236,   237,   237,   238,   239,
     239,   240,   240,   240,   240,   240,   240,   241,   242,   242,
     243,   243,   244,   244,   244,   244,   245,   246,   247,   247,
     248,   248,   249,   249,   250,   251,   251,   252,   253,   254,
     254,   254,   255,   255,   256,   256,   256,   257,   258,   259,
     260,   260,   261,   261,   262,   262,   263,   264,   264,   265,
     265,   265,   265,   265,   265,   265,   266,   267,   268,   268,
     268,   268,   268,   268,   268,   268,   268,   268,   268,   268,
     268,   268,   268,   268,   268,   268,   268,   268,   268,   268,
     268,   268,   268,   268,   268,   268,   268,   268,   268,   268,
     268,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   269,
     269,   269,   269,   269,   269,   269,   269,   269,   269,   270,
     270,   270,   270,   270,   270,   270,   270,   270,   270,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   286,   286,   286,   287,   287,
     287,   287,   288,   288,   288,   288,   289,   289,   289,   289,
     290,   290,   291,   291,   291,   291,   291,   291,   291,   291,
     291,   291,   291,   291,   291,   291,   291,   291,   291,   291,
     291,   291,   291,   292,   292,   293,   293,   293,   293,   294,
     294,   295,   295,   296,   296,   297,   297,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   299,   300,
     301,   301,   302,   303,   304,   304,   305,   306,   306,   307,
     308,   308,   308,   309,   310,   311,   312,   312,   312,   312,
     312,   312,   312,   312,   312,   312,   312,   312,   312,   312,
     312,   312,   312,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   314,   314,   314,   314,   314,   314,   314,   314,
     314,   314,   314,   314,   314,   314,   314,   315,   316,   317,
     318,   319,   320,   321,   322,   323,   324,   325,   326,   327,
     328,   329,   330,   331,   332,   333,   334,   335,   336,   337,
     338,   339,   340,   341,   342,   343,   344,   345,   346,   347,
     347,   347,   348,   349,   350,   351,   351,   351,   351,   351,
     351,   351,   351,   352,   353,   354,   355,   355,   356,   357,
     358,   359,   359,   359,   360,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   362,   363,   363,
     364,   364,   365,   366,   367,   367,   367,   367,   367,   367,
     367,   367,   367,   367,   367,   367,   367,   367,   367,   368,
     368,   369,   369,   370,   370,   371,   371,   372,   372,   373,
     373,   374,   374,   375,   375,   376,   376,   377,   377,   378,
     379,   379,   379,   380,   380,   380,   381,   381,   381,   382,
     382,   382,   383,   383,   383,   384,   384,   384,   385,   385,
     385,   386,   386,   386,   387,   387,   387,   388,   388,   388,
     389,   389,   389,   390,   390,   390,   391,   391,   391,   392,
     392,   392,   393,   394,   395,   395,   396,   397,   398,   399,
     399,   400,   401,   402,   403,   404,   405,   406,   407,   408,
     409,   410,   411,   412,   413,   414,   415,   415,   416,   417,
     418,   418,   419,   419,   419,   419,   419,   419,   419,   419,
     420,   420,   421,   421,   422,   423,   423,   424,   424,   425,
     426,   426,   426,   426,   426,   427,   428,   428,   429,   430,
     430,   431,   431,   432,   432,   432,   432,   432,   432,   432,
     433,   434,   435,   436,   437,   438,   439,   440,   440,   441,
     442,   443,   443,   444,   444,   445,   446,   446,   447,   448,
     448,   449,   450,   450,   450,   450,   450,   450,   451,   451,
     451,   451,   451,   451,   451,   452,   453,   454,   455,   456,
     457,   458,   459,   459,   459,   459,   459,   459,   459,   459,
     459,   459,   460,   460,   461,   461,   462,   463,   464,   465,
     466,   467,   468,   469,   470,   471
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
       1,     1,     1,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     4,     5,
       4,     4,     3,     3,     1,     1,     3,     0,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     7,     4,     4,     4,     7,     4,     7,     8,     7,
       7,     7,     4,     7,     7,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     1,
       1,     1,     4,     4,     6,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     4,     6,     0,     2,    10,     4,
       4,     9,     4,     4,     4,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     6,     0,     2,
       0,     2,    11,    10,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       2,     0,     2,     0,     2,     0,     2,     0,     2,     0,
       2,     0,     2,     0,     2,     0,     2,    14,    16,     9,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     0,
       1,     2,     8,     8,     0,     2,     8,     8,     8,     0,
       2,     7,     4,     4,     4,    11,    11,     7,     4,     4,
       7,     8,     8,     8,     4,     4,     1,     1,     4,     3,
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     3,     0,     2,     2,     2,     1,
       1,     1,     1,     1,     1,     4,     4,     7,     3,     1,
       2,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       6,     6,     4,     8,     8,     4,     8,     1,     1,     6,
       6,     1,     1,     1,     1,     3,     0,     2,     3,     0,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     4,     4,     4,     4,
       4,     4,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     2,     0,     2,    11,     4,     4,     4,
       4,     4,     4,     4,     4,     4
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
  "INDEX_OF_ARRAY", "INDEX_OF_BYTES", "INDEX_OF_CP", "\"-1 (int)\"",
  "\"1 (int)\"", "\"zero (int)\"", "IS_ARRAY", "ISO_DAY_OF_WEEK",
  "ISO_WEEK", "ISO_WEEK_YEAR", "LITERAL", "LN", "LOG", "LOGTEN",
  "\"-1 (long)\"", "\"1 (long)\"", "\"zero (long)\"", "LT", "LTE", "LTRIM",
  "META", "MILLISECOND", "MINUTE", "MOD", "MONTH", "MULTIPLY", "NE", "NOR",
  "NOT", "OR", "POW", "RADIANS_TO_DEGREES", "\"randVal\"", "\"recordId\"",
  "REGEX_FIND", "REGEX_FIND_ALL", "REGEX_MATCH", "REPLACE_ALL",
  "REPLACE_ONE", "ROUND", "RTRIM", "\"searchHighlights\"",
  "\"searchScore\"", "SECOND", "\"setDifference\"", "\"setEquals\"",
  "\"setIntersection\"", "\"setIsSubset\"", "\"setUnion\"", "SIN", "SINH",
  "\"slice\"", "\"sortKey\"", "SPLIT", "SQRT",
  "STAGE_INHIBIT_OPTIMIZATION", "STAGE_LIMIT", "STAGE_MATCH",
  "STAGE_PROJECT", "STAGE_SAMPLE", "STAGE_SKIP", "STAGE_UNION_WITH",
  "\"array\"", "\"object\"", "STR_CASE_CMP", "STR_LEN_BYTES", "STR_LEN_CP",
  "SUBSTR", "SUBSTR_BYTES", "SUBSTR_CP", "SUBTRACT", "TAN", "TANH", "TEXT",
  "\"textScore\"", "TO_BOOL", "TO_DATE", "TO_DECIMAL", "TO_DOUBLE",
  "TO_INT", "TO_LONG", "TO_LOWER", "TO_OBJECT_ID", "TO_STRING", "TO_UPPER",
  "TRIM", "TRUNC", "TYPE", "WEEK", "WHERE", "YEAR", "\"fieldname\"",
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
  "cosineDistance", "pow", "round", "sqrt", "subtract", "trunc", "sin",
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
       0,   418,   418,   421,   424,   427,   434,   440,   441,   449,
     452,   452,   452,   452,   452,   452,   452,   455,   465,   471,
     481,   481,   481,   481,   485,   490,   495,   501,   520,   523,
     530,   533,   539,   553,   554,   555,   559,   560,   561,   562,
     563,   564,   565,   566,   567,   568,   569,   570,   573,   576,
     579,   582,   585,   588,   591,   594,   597,   600,   603,   606,
     609,   612,   615,   618,   621,   624,   625,   626,   627,   632,
     641,   652,   653,   668,   675,   679,   687,   690,   696,   702,
     705,   712,   713,   716,   717,   718,   719,   722,   731,   732,
     738,   741,   749,   749,   749,   749,   753,   759,   765,   766,
     773,   773,   777,   786,   796,   802,   807,   816,   826,   834,
     835,   836,   839,   842,   849,   849,   849,   852,   858,   864,
     883,   886,   891,   894,   899,   902,   907,   913,   914,   920,
     923,   926,   929,   932,   935,   938,   944,   950,   966,   969,
     972,   975,   978,   981,   984,   987,   990,   993,   996,   999,
    1002,  1005,  1008,  1011,  1014,  1017,  1020,  1023,  1026,  1029,
    1032,  1035,  1038,  1041,  1044,  1047,  1050,  1053,  1056,  1059,
    1062,  1070,  1073,  1076,  1079,  1082,  1085,  1088,  1091,  1094,
    1097,  1100,  1103,  1106,  1109,  1112,  1115,  1118,  1121,  1124,
    1127,  1130,  1133,  1136,  1139,  1142,  1145,  1148,  1151,  1154,
    1157,  1160,  1163,  1166,  1169,  1172,  1175,  1178,  1181,  1184,
    1187,  1190,  1193,  1196,  1199,  1202,  1205,  1208,  1211,  1214,
    1217,  1220,  1223,  1226,  1229,  1232,  1235,  1238,  1241,  1244,
    1247,  1250,  1253,  1256,  1259,  1262,  1265,  1268,  1271,  1274,
    1277,  1280,  1283,  1286,  1289,  1292,  1295,  1298,  1301,  1304,
    1307,  1310,  1313,  1316,  1319,  1322,  1325,  1328,  1331,  1334,
    1337,  1340,  1343,  1346,  1349,  1352,  1355,  1358,  1361,  1364,
    1367,  1370,  1373,  1376,  1379,  1382,  1385,  1388,  1391,  1398,
    1403,  1406,  1409,  1412,  1415,  1418,  1421,  1424,  1427,  1433,
    1447,  1461,  1467,  1473,  1479,  1485,  1491,  1497,  1503,  1509,
    1515,  1521,  1527,  1533,  1539,  1542,  1545,  1548,  1554,  1557,
    1560,  1563,  1569,  1572,  1575,  1578,  1584,  1587,  1590,  1593,
    1599,  1602,  1608,  1609,  1610,  1611,  1612,  1613,  1614,  1615,
    1616,  1617,  1618,  1619,  1620,  1621,  1622,  1623,  1624,  1625,
    1626,  1627,  1628,  1635,  1636,  1643,  1643,  1643,  1643,  1647,
    1647,  1651,  1651,  1655,  1655,  1659,  1659,  1663,  1663,  1663,
    1663,  1663,  1663,  1663,  1664,  1664,  1664,  1664,  1669,  1676,
    1682,  1686,  1695,  1702,  1707,  1707,  1712,  1718,  1721,  1728,
    1735,  1735,  1735,  1739,  1745,  1751,  1757,  1757,  1757,  1757,
    1757,  1757,  1757,  1757,  1757,  1757,  1757,  1757,  1757,  1758,
    1758,  1758,  1758,  1762,  1765,  1768,  1771,  1774,  1777,  1780,
    1783,  1786,  1791,  1791,  1791,  1791,  1791,  1791,  1791,  1791,
    1791,  1791,  1791,  1791,  1791,  1792,  1792,  1796,  1803,  1809,
    1814,  1819,  1825,  1830,  1835,  1840,  1846,  1851,  1857,  1866,
    1872,  1878,  1884,  1889,  1895,  1901,  1906,  1911,  1916,  1921,
    1926,  1931,  1936,  1941,  1946,  1951,  1956,  1961,  1966,  1972,
    1972,  1972,  1976,  1983,  1990,  1997,  1997,  1997,  1997,  1997,
    1997,  1997,  1997,  2001,  2008,  2014,  2021,  2024,  2030,  2037,
    2043,  2050,  2055,  2059,  2066,  2072,  2072,  2072,  2072,  2072,
    2072,  2072,  2073,  2073,  2073,  2073,  2073,  2073,  2073,  2073,
    2074,  2074,  2074,  2074,  2074,  2074,  2074,  2078,  2085,  2088,
    2094,  2097,  2104,  2113,  2122,  2122,  2122,  2122,  2122,  2122,
    2122,  2122,  2122,  2123,  2123,  2123,  2123,  2123,  2123,  2127,
    2130,  2136,  2139,  2145,  2148,  2154,  2157,  2163,  2166,  2172,
    2175,  2181,  2184,  2190,  2193,  2199,  2202,  2208,  2214,  2223,
    2231,  2234,  2238,  2244,  2248,  2252,  2258,  2262,  2266,  2272,
    2276,  2280,  2286,  2290,  2294,  2300,  2304,  2308,  2314,  2318,
    2322,  2328,  2332,  2336,  2342,  2346,  2350,  2356,  2360,  2364,
    2370,  2374,  2378,  2384,  2388,  2392,  2398,  2402,  2406,  2412,
    2415,  2418,  2424,  2435,  2446,  2449,  2455,  2463,  2471,  2479,
    2482,  2487,  2496,  2502,  2508,  2514,  2524,  2534,  2541,  2548,
    2555,  2563,  2571,  2579,  2587,  2593,  2599,  2602,  2608,  2614,
    2619,  2622,  2629,  2632,  2635,  2638,  2641,  2644,  2647,  2650,
    2655,  2657,  2667,  2669,  2675,  2694,  2697,  2704,  2707,  2713,
    2727,  2728,  2729,  2730,  2731,  2735,  2741,  2744,  2752,  2759,
    2763,  2771,  2774,  2780,  2780,  2780,  2780,  2780,  2780,  2781,
    2785,  2791,  2797,  2804,  2815,  2826,  2833,  2844,  2844,  2848,
    2855,  2862,  2862,  2866,  2866,  2870,  2876,  2877,  2884,  2890,
    2893,  2900,  2907,  2908,  2909,  2910,  2911,  2912,  2915,  2915,
    2915,  2915,  2915,  2915,  2915,  2917,  2922,  2927,  2932,  2937,
    2942,  2947,  2953,  2954,  2955,  2956,  2957,  2958,  2959,  2960,
    2961,  2962,  2967,  2970,  2977,  2980,  2986,  2996,  3001,  3006,
    3011,  3016,  3021,  3026,  3031,  3036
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
#line 10207 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

#line 3040 "/opt/dds/src/mongo/db/cst/grammar.yy"

