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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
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
#line 423 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2323 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 426 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2331 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 429 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2339 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 432 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2347 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 439 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2355 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 445 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 2361 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 446 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2369 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 454 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2375 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2381 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2393 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2405 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 15: // stage: project
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 457 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2417 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 460 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 470 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 476 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2450 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 20: // num: int
#line 486 "/opt/dds/src/mongo/db/cst/grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2456 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 21: // num: long
#line 486 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 22: // num: double
#line 486 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2468 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 486 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2474 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 490 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2482 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 495 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2490 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 500 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2498 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 506 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2519 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 525 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2527 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 528 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2536 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 535 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2544 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 538 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2552 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 544 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2568 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 558 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2574 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 559 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2580 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 560 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2586 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 564 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2592 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 565 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2598 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 566 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2604 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 567 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2610 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 568 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2616 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 569 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2622 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 570 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2628 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 571 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2634 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 572 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2640 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 573 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2646 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 574 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2652 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 575 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2660 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 578 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2668 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 581 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2676 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 584 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2684 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 587 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2692 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2700 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 593 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2708 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 596 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2716 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 599 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2724 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 602 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2732 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 605 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2740 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 608 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2748 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 611 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2756 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 614 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 617 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2772 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 620 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2780 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 623 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 626 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2796 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2802 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2808 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 631 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 632 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2820 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 637 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 646 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2846 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 657 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2852 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 658 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 2868 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 673 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2876 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 680 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2885 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 684 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2894 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 692 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2902 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 695 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2910 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 701 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2918 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 707 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2926 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 710 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 717 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2941 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 718 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2947 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 721 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2953 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 722 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2959 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 723 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2965 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 724 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 727 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2979 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 736 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2985 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 737 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2993 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 743 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 3001 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 746 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 3010 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 754 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3016 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 754 "/opt/dds/src/mongo/db/cst/grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 754 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3028 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 754 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3034 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 758 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3042 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 764 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3050 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 770 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 3056 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 771 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3065 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 778 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3071 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 778 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3077 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 782 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3091 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3103 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 801 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3111 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 807 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3119 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 812 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3130 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 821 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3141 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 831 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3151 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 839 "/opt/dds/src/mongo/db/cst/grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3157 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 840 "/opt/dds/src/mongo/db/cst/grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3163 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 841 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3169 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 844 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3177 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 847 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3186 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 854 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3192 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 854 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3198 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 854 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3204 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 857 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3212 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 863 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3220 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 875 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3236 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 888 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3244 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 891 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3252 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 896 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3260 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 899 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3268 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 904 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3276 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 907 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3284 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 912 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3292 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 918 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3298 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 919 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 925 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3312 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 928 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3320 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 931 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3328 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 934 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3336 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 937 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3344 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 940 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3352 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 943 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3360 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 949 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3368 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 955 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 3383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 971 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 974 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 977 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 980 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 983 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 986 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3431 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 989 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3439 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 992 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 995 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3455 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 998 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3463 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 1001 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3471 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 1004 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3479 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1007 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3487 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1010 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3495 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1013 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3503 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1016 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1019 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3519 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1022 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3527 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1025 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3535 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1028 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3543 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1031 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3551 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1034 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3559 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1037 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3567 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1040 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3575 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1043 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1049 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3599 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1052 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3607 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1055 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1058 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3623 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1061 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1064 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3639 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1067 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3647 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1075 "/opt/dds/src/mongo/db/cst/grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3655 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1078 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3663 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1081 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3671 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1084 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3679 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1087 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3687 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1090 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3695 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1093 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3703 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1096 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3711 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1099 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3719 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1102 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3727 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1105 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3735 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1108 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3743 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1111 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3751 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1114 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3759 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1117 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3767 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1120 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3775 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1123 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3783 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1126 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3791 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1129 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3799 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1132 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3807 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1135 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1138 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1141 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1144 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1147 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1150 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1153 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1156 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1159 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1162 "/opt/dds/src/mongo/db/cst/grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1165 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1168 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1171 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1174 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1177 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1180 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1183 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1186 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3951 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1189 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3959 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1192 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3967 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1195 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3975 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1198 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3983 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1201 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 3991 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1204 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 3999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1207 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 4007 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1210 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 4015 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1213 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 4023 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1216 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1219 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4039 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1222 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4047 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1225 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1228 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4063 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1231 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4071 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1234 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4079 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1237 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4087 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1240 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4095 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1243 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4103 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1246 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4111 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1249 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4119 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1252 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4127 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1255 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4135 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1258 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4143 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1261 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4151 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1264 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4159 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1267 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1270 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4175 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1273 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4183 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1276 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4191 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1279 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4199 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1282 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4207 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1285 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4215 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1288 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4223 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1291 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4231 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1294 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4239 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1297 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4247 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1300 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4255 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1303 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4263 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1306 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4271 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1309 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4279 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1312 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4287 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1315 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4295 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1318 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1321 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1324 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1327 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4327 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1330 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4335 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1333 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4343 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1336 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4351 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1339 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1342 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1345 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4375 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1348 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4383 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1351 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1354 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1357 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4407 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1360 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1363 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1366 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4431 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1369 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4439 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1372 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1375 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4455 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1378 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4463 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1381 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4471 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1384 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4479 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1387 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4487 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1390 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4495 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1393 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4503 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1396 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4511 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 279: // aggExprAsUserFieldname: COSINE_DISTANCE_SPARSE_VEC
#line 1399 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistanceSparseVec"};
    }
#line 4519 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 280: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE
#line 1402 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistance"};
    }
#line 4527 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 281: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE
#line 1405 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistance"};
    }
#line 4535 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 282: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE_SPARSE_VEC
#line 1408 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistanceSparseVec"};
    }
#line 4543 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 283: // aggExprAsUserFieldname: NORMALIZE_VECTOR
#line 1411 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$normalizeVector"};
    }
#line 4551 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 284: // string: "string"
#line 1418 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4559 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 285: // string: "geoNearDistance"
#line 1423 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4567 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 286: // string: "geoNearPoint"
#line 1426 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4575 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 287: // string: "indexKey"
#line 1429 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4583 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 288: // string: "randVal"
#line 1432 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 289: // string: "recordId"
#line 1435 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4599 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 290: // string: "searchHighlights"
#line 1438 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4607 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 291: // string: "searchScore"
#line 1441 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 292: // string: "sortKey"
#line 1444 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4623 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 293: // string: "textScore"
#line 1447 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 294: // aggregationFieldPath: "$-prefixed string"
#line 1453 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4647 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 295: // variable: "$$-prefixed string"
#line 1467 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 4663 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 296: // binary: "BinData"
#line 1481 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4671 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 297: // undefined: "undefined"
#line 1487 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4679 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 298: // objectId: "ObjectID"
#line 1493 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4687 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 299: // date: "Date"
#line 1499 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4695 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 300: // null: "null"
#line 1505 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4703 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 301: // regex: "regex"
#line 1511 "/opt/dds/src/mongo/db/cst/grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4711 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 302: // dbPointer: "dbPointer"
#line 1517 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4719 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 303: // javascript: "Code"
#line 1523 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4727 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 304: // symbol: "Symbol"
#line 1529 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4735 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 305: // javascriptWScope: "CodeWScope"
#line 1535 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4743 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 306: // timestamp: "Timestamp"
#line 1541 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4751 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 307: // minKey: "minKey"
#line 1547 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4759 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 308: // maxKey: "maxKey"
#line 1553 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4767 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 309: // int: "arbitrary integer"
#line 1559 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4775 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 310: // int: "zero (int)"
#line 1562 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4783 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 311: // int: "1 (int)"
#line 1565 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4791 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 312: // int: "-1 (int)"
#line 1568 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4799 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 313: // long: "arbitrary long"
#line 1574 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4807 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 314: // long: "zero (long)"
#line 1577 "/opt/dds/src/mongo/db/cst/grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 315: // long: "1 (long)"
#line 1580 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 316: // long: "-1 (long)"
#line 1583 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 317: // double: "arbitrary double"
#line 1589 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 318: // double: "zero (double)"
#line 1592 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 319: // double: "1 (double)"
#line 1595 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 320: // double: "-1 (double)"
#line 1598 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 321: // decimal: "arbitrary decimal"
#line 1604 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 322: // decimal: "zero (decimal)"
#line 1607 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 323: // decimal: "1 (decimal)"
#line 1610 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 324: // decimal: "-1 (decimal)"
#line 1613 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 325: // bool: "true"
#line 1619 "/opt/dds/src/mongo/db/cst/grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 326: // bool: "false"
#line 1622 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 327: // simpleValue: string
#line 1628 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4917 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 328: // simpleValue: aggregationFieldPath
#line 1629 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4923 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 329: // simpleValue: variable
#line 1630 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4929 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 330: // simpleValue: binary
#line 1631 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 331: // simpleValue: undefined
#line 1632 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4941 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 332: // simpleValue: objectId
#line 1633 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4947 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 333: // simpleValue: date
#line 1634 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4953 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 334: // simpleValue: null
#line 1635 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4959 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 335: // simpleValue: regex
#line 1636 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4965 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 336: // simpleValue: dbPointer
#line 1637 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 337: // simpleValue: javascript
#line 1638 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4977 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 338: // simpleValue: symbol
#line 1639 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4983 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 339: // simpleValue: javascriptWScope
#line 1640 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4989 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 340: // simpleValue: int
#line 1641 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4995 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 341: // simpleValue: long
#line 1642 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5001 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 342: // simpleValue: double
#line 1643 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5007 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 343: // simpleValue: decimal
#line 1644 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5013 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 344: // simpleValue: bool
#line 1645 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 345: // simpleValue: timestamp
#line 1646 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5025 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 346: // simpleValue: minKey
#line 1647 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5031 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 347: // simpleValue: maxKey
#line 1648 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 348: // expressions: %empty
#line 1655 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 5043 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 349: // expressions: expressions expression
#line 1656 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 5052 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 350: // expression: simpleValue
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5058 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 351: // expression: expressionObject
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5064 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 352: // expression: expressionArray
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5070 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 353: // expression: aggregationOperator
#line 1663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5076 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 354: // nonArrayExpression: simpleValue
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5082 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 355: // nonArrayExpression: nonArrayCompoundExpression
#line 1667 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5088 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 356: // nonArrayNonObjExpression: simpleValue
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5094 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 357: // nonArrayNonObjExpression: aggregationOperator
#line 1671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5100 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 358: // nonArrayCompoundExpression: expressionObject
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5106 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 359: // nonArrayCompoundExpression: aggregationOperator
#line 1675 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5112 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 360: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1679 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5118 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 361: // aggregationOperator: slice
#line 1679 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5124 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 362: // aggregationOperatorWithoutSlice: maths
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5130 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 363: // aggregationOperatorWithoutSlice: boolExprs
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5136 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: literalEscapes
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5142 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: compExprs
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5148 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: typeExpression
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5154 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: stringExps
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5160 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 368: // aggregationOperatorWithoutSlice: setExpression
#line 1683 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5166 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 369: // aggregationOperatorWithoutSlice: trig
#line 1684 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5172 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 370: // aggregationOperatorWithoutSlice: meta
#line 1684 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5178 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 371: // aggregationOperatorWithoutSlice: dateExps
#line 1684 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5184 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 372: // aggregationOperatorWithoutSlice: arrayExps
#line 1684 "/opt/dds/src/mongo/db/cst/grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5190 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 373: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1689 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5198 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 374: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1696 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5206 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 375: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1702 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5215 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 376: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1706 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5224 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 377: // expressionArray: "array" expressions "end of array"
#line 1715 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5232 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 378: // expressionSingletonArray: "array" expression "end of array"
#line 1722 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5240 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 379: // singleArgExpression: nonArrayExpression
#line 1727 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5246 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 380: // singleArgExpression: expressionSingletonArray
#line 1727 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5252 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 381: // expressionObject: "object" expressionFields "end of object"
#line 1732 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5260 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 382: // expressionFields: %empty
#line 1738 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5268 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 383: // expressionFields: expressionFields expressionField
#line 1741 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 384: // expressionField: expressionFieldname expression
#line 1748 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5285 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 385: // expressionFieldname: invariableUserFieldname
#line 1755 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5291 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 386: // expressionFieldname: argAsUserFieldname
#line 1755 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5297 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 387: // expressionFieldname: idAsUserFieldname
#line 1755 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5303 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 388: // idAsUserFieldname: ID
#line 1759 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5311 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 389: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1765 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5319 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 390: // idAsProjectionPath: ID
#line 1771 "/opt/dds/src/mongo/db/cst/grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5327 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 391: // maths: add
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5333 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 392: // maths: abs
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5339 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 393: // maths: ceil
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5345 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 394: // maths: divide
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5351 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 395: // maths: exponent
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5357 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 396: // maths: floor
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5363 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 397: // maths: ln
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5369 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 398: // maths: log
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5375 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 399: // maths: logten
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5381 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 400: // maths: mod
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5387 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 401: // maths: multiply
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5393 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 402: // maths: pow
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5399 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 403: // maths: round
#line 1777 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5405 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 404: // maths: sqrt
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5411 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 405: // maths: subtract
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5417 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 406: // maths: trunc
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5423 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 407: // maths: cosineDistance
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 408: // maths: cosineDistanceSparseVec
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5435 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 409: // maths: innerProductDistance
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5441 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 410: // maths: euclideanDistance
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5447 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 411: // maths: normalizeVector
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5453 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 412: // maths: euclideanDistanceSparseVec
#line 1778 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5459 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 413: // meta: "object" META "geoNearDistance" "end of object"
#line 1782 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5467 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 414: // meta: "object" META "geoNearPoint" "end of object"
#line 1785 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5475 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 415: // meta: "object" META "indexKey" "end of object"
#line 1788 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5483 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 416: // meta: "object" META "randVal" "end of object"
#line 1791 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5491 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 417: // meta: "object" META "recordId" "end of object"
#line 1794 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5499 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 418: // meta: "object" META "searchHighlights" "end of object"
#line 1797 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5507 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 419: // meta: "object" META "searchScore" "end of object"
#line 1800 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5515 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 420: // meta: "object" META "sortKey" "end of object"
#line 1803 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5523 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 421: // meta: "object" META "textScore" "end of object"
#line 1806 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5531 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 422: // trig: sin
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5537 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 423: // trig: cos
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5543 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 424: // trig: tan
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5549 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 425: // trig: sinh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5555 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 426: // trig: cosh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5561 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 427: // trig: tanh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5567 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 428: // trig: asin
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5573 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 429: // trig: acos
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 430: // trig: atan
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5585 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 431: // trig: atan2
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5591 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 432: // trig: asinh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5597 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 433: // trig: acosh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5603 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 434: // trig: atanh
#line 1811 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5609 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 435: // trig: degreesToRadians
#line 1812 "/opt/dds/src/mongo/db/cst/grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5615 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 436: // trig: radiansToDegrees
#line 1812 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 437: // add: "object" ADD expressionArray "end of object"
#line 1816 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 438: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1823 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5639 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 439: // abs: "object" ABS singleArgExpression "end of object"
#line 1829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5647 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 440: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1834 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5655 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 441: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1839 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5664 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 442: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1845 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5672 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 443: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1850 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5680 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 444: // ln: "object" LN singleArgExpression "end of object"
#line 1855 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5688 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 445: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1860 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5697 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 446: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1866 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5705 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 447: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1871 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5714 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 448: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1877 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 449: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1886 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5735 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 450: // cosineDistanceSparseVec: "object" COSINE_DISTANCE_SPARSE_VEC "array" expression expression "end of array" "end of object"
#line 1892 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistanceSparseVec,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5744 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 451: // innerProductDistance: "object" INNERPRODUCT_DISTANCE "array" expression expression "end of array" "end of object"
#line 1898 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5753 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 452: // euclideanDistance: "object" EUCLIDEAN_DISTANCE "array" expression expression "end of array" "end of object"
#line 1904 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5762 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 453: // euclideanDistanceSparseVec: "object" EUCLIDEAN_DISTANCE_SPARSE_VEC "array" expression expression "end of array" "end of object"
#line 1910 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistanceSparseVec,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5771 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 454: // normalizeVector: "object" NORMALIZE_VECTOR singleArgExpression "end of object"
#line 1916 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::normalizeVector, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5779 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 455: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1921 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 456: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1927 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5797 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 457: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1933 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5805 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 458: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1938 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5814 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 459: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1944 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5823 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 460: // sin: "object" SIN singleArgExpression "end of object"
#line 1950 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5831 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 461: // cos: "object" COS singleArgExpression "end of object"
#line 1955 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 462: // tan: "object" TAN singleArgExpression "end of object"
#line 1960 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 463: // sinh: "object" SINH singleArgExpression "end of object"
#line 1965 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5855 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 464: // cosh: "object" COSH singleArgExpression "end of object"
#line 1970 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 465: // tanh: "object" TANH singleArgExpression "end of object"
#line 1975 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5871 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 466: // asin: "object" ASIN singleArgExpression "end of object"
#line 1980 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5879 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 467: // acos: "object" ACOS singleArgExpression "end of object"
#line 1985 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 468: // atan: "object" ATAN singleArgExpression "end of object"
#line 1990 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5895 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 469: // asinh: "object" ASINH singleArgExpression "end of object"
#line 1995 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5903 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 470: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 2000 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 471: // atanh: "object" ATANH singleArgExpression "end of object"
#line 2005 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 472: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 2010 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 473: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 2015 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 474: // boolExprs: and
#line 2021 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5941 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 475: // boolExprs: or
#line 2021 "/opt/dds/src/mongo/db/cst/grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5947 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 476: // boolExprs: not
#line 2021 "/opt/dds/src/mongo/db/cst/grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5953 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 477: // and: "object" AND expressionArray "end of object"
#line 2025 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5962 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 478: // or: "object" OR expressionArray "end of object"
#line 2032 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5971 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 479: // not: "object" NOT "array" expression "end of array" "end of object"
#line 2039 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5980 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 480: // arrayExps: arrayElemAt
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5986 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 481: // arrayExps: arrayToObject
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5992 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 482: // arrayExps: concatArrays
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5998 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 483: // arrayExps: filter
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6004 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 484: // arrayExps: first
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6010 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 485: // arrayExps: in
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6016 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 486: // arrayExps: indexOfArray
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6022 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 487: // arrayExps: isArray
#line 2046 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6028 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 488: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6037 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 489: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2057 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6045 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 490: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2063 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6054 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 491: // asArg: %empty
#line 2070 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 6062 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 492: // asArg: "as argument" string
#line 2073 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6070 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 493: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2079 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 6079 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 494: // first: "object" FIRST expression "end of object"
#line 2086 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 6087 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 495: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2092 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6096 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 496: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2100 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6105 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 497: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2104 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6114 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 498: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2108 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6123 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 499: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2115 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6131 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 500: // stringExps: concat
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6137 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 501: // stringExps: dateFromString
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6143 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 502: // stringExps: dateToString
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6149 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 503: // stringExps: indexOfBytes
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6155 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 504: // stringExps: indexOfCP
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6161 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 505: // stringExps: ltrim
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6167 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 506: // stringExps: regexFind
#line 2121 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6173 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 507: // stringExps: regexFindAll
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6179 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 508: // stringExps: regexMatch
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6185 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 509: // stringExps: replaceOne
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6191 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 510: // stringExps: replaceAll
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6197 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 511: // stringExps: rtrim
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6203 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 512: // stringExps: split
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6209 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 513: // stringExps: strLenBytes
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6215 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 514: // stringExps: strLenCP
#line 2122 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 515: // stringExps: strcasecmp
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6227 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 516: // stringExps: substr
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6233 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 517: // stringExps: substrBytes
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6239 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 518: // stringExps: substrCP
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 519: // stringExps: toLower
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6251 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 520: // stringExps: trim
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6257 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 521: // stringExps: toUpper
#line 2123 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6263 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 522: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2127 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6272 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 523: // formatArg: %empty
#line 2134 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6280 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 524: // formatArg: "format argument" expression
#line 2137 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6288 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 525: // timezoneArg: %empty
#line 2143 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6296 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 526: // timezoneArg: "timezone argument" expression
#line 2146 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6304 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 527: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2154 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6314 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 528: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2163 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6324 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 529: // dateExps: dateFromParts
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6330 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 530: // dateExps: dateToParts
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6336 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 531: // dateExps: dayOfMonth
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 532: // dateExps: dayOfWeek
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6348 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 533: // dateExps: dayOfYear
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6354 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 534: // dateExps: hour
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6360 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 535: // dateExps: isoDayOfWeek
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6366 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 536: // dateExps: isoWeek
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6372 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 537: // dateExps: isoWeekYear
#line 2171 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6378 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 538: // dateExps: millisecond
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6384 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 539: // dateExps: minute
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6390 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 540: // dateExps: month
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6396 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 541: // dateExps: second
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6402 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 542: // dateExps: week
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6408 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 543: // dateExps: year
#line 2172 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6414 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 544: // hourArg: %empty
#line 2176 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6422 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 545: // hourArg: "hour argument" expression
#line 2179 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6430 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 546: // minuteArg: %empty
#line 2185 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6438 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 547: // minuteArg: "minute argument" expression
#line 2188 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 548: // secondArg: %empty
#line 2194 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 549: // secondArg: "second argument" expression
#line 2197 "/opt/dds/src/mongo/db/cst/grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6462 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 550: // millisecondArg: %empty
#line 2203 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6470 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 551: // millisecondArg: "millisecond argument" expression
#line 2206 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6478 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 552: // dayArg: %empty
#line 2212 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6486 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 553: // dayArg: "day argument" expression
#line 2215 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 554: // isoDayOfWeekArg: %empty
#line 2221 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6502 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 555: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2224 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6510 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 556: // isoWeekArg: %empty
#line 2230 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6518 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 557: // isoWeekArg: "ISO week argument" expression
#line 2233 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6526 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 558: // iso8601Arg: %empty
#line 2239 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6534 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 559: // iso8601Arg: "ISO 8601 argument" bool
#line 2242 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6542 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 560: // monthArg: %empty
#line 2248 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6550 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 561: // monthArg: "month argument" expression
#line 2251 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6558 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 562: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2258 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6568 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 563: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2264 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6578 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 564: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2272 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6588 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 565: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2280 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6596 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 566: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2283 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6605 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 567: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2287 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6613 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 568: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2293 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6622 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 569: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2297 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6631 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 570: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2301 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6639 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 571: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2307 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 572: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2311 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6657 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 573: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2315 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6665 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 574: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2321 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6674 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 575: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2325 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6683 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 576: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2329 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6691 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 577: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2335 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6700 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 578: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2339 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6709 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 579: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2343 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6717 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 580: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2349 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6726 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 581: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2353 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6735 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 582: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2357 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6743 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 583: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2363 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 584: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2367 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6761 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 585: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2371 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6769 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 586: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2377 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6778 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 587: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2381 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6787 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 588: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2385 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6795 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 589: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2391 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6804 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 590: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2395 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6813 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 591: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2399 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6821 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 592: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2405 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6830 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 593: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2409 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6839 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 594: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2413 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6847 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 595: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2419 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6856 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 596: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2423 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6865 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 597: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2427 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6873 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 598: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2433 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6882 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 599: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2437 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6891 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 600: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2441 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6899 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 601: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2447 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6908 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 602: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2451 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6917 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 603: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2455 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6925 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 604: // exprZeroToTwo: %empty
#line 2461 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6933 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 605: // exprZeroToTwo: expression
#line 2464 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6941 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 606: // exprZeroToTwo: expression expression
#line 2467 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6949 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 607: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2474 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6961 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 608: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2485 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 6973 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 609: // charsArg: %empty
#line 2495 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 6981 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 610: // charsArg: "chars argument" expression
#line 2498 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6989 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 611: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2504 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6999 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 612: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2512 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7009 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 613: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2520 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7019 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 614: // optionsArg: %empty
#line 2528 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 7027 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 615: // optionsArg: "options argument" expression
#line 2531 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7035 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 616: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2536 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 7047 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 617: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2545 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7055 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 618: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2551 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7063 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 619: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2557 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7071 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 620: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2564 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7082 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 621: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2574 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7093 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 622: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2583 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7102 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 623: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2590 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7111 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 624: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2597 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7120 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 625: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2605 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7129 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 626: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2613 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7138 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 627: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2621 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7147 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 628: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2629 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7156 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 629: // toLower: "object" TO_LOWER expression "end of object"
#line 2636 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7164 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 630: // toUpper: "object" TO_UPPER expression "end of object"
#line 2642 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7172 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 631: // metaSortKeyword: "randVal"
#line 2648 "/opt/dds/src/mongo/db/cst/grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7180 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 632: // metaSortKeyword: "textScore"
#line 2651 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7188 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 633: // metaSort: "object" META metaSortKeyword "end of object"
#line 2657 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7196 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 634: // sortSpecs: "object" specList "end of object"
#line 2663 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7204 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 635: // specList: %empty
#line 2668 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7212 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 636: // specList: specList sortSpec
#line 2671 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7221 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 637: // oneOrNegOne: "1 (int)"
#line 2678 "/opt/dds/src/mongo/db/cst/grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7229 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 638: // oneOrNegOne: "-1 (int)"
#line 2681 "/opt/dds/src/mongo/db/cst/grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7237 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 639: // oneOrNegOne: "1 (long)"
#line 2684 "/opt/dds/src/mongo/db/cst/grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7245 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 640: // oneOrNegOne: "-1 (long)"
#line 2687 "/opt/dds/src/mongo/db/cst/grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7253 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 641: // oneOrNegOne: "1 (double)"
#line 2690 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7261 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 642: // oneOrNegOne: "-1 (double)"
#line 2693 "/opt/dds/src/mongo/db/cst/grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7269 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 643: // oneOrNegOne: "1 (decimal)"
#line 2696 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7277 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 644: // oneOrNegOne: "-1 (decimal)"
#line 2699 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7285 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 645: // sortFieldname: valueFieldname
#line 2704 "/opt/dds/src/mongo/db/cst/grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7293 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 646: // sortFieldname: "fieldname containing dotted path"
#line 2706 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7305 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 647: // sortSpec: sortFieldname metaSort
#line 2716 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7313 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 648: // sortSpec: sortFieldname oneOrNegOne
#line 2718 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7321 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 649: // findProject: "object" findProjectFields "end of object"
#line 2724 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7342 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 650: // findProjectFields: %empty
#line 2743 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7350 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 651: // findProjectFields: findProjectFields findProjectField
#line 2746 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7359 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 652: // findProjectField: ID topLevelFindProjection
#line 2753 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7367 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 653: // findProjectField: projectionFieldname topLevelFindProjection
#line 2756 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7375 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 654: // topLevelFindProjection: findProjection
#line 2762 "/opt/dds/src/mongo/db/cst/grammar.yy"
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
#line 7391 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 655: // findProjection: projectionCommon
#line 2776 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7397 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 656: // findProjection: findProjectionObject
#line 2777 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7403 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 657: // findProjection: aggregationOperatorWithoutSlice
#line 2778 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7409 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 658: // findProjection: findProjectionSlice
#line 2779 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7415 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 659: // findProjection: elemMatch
#line 2780 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7421 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 660: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2784 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7429 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 661: // findProjectionSlice: "object" "slice" num "end of object"
#line 2790 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7437 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 662: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2793 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7446 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 663: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2801 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7454 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 664: // findProjectionObjectFields: findProjectionObjectField
#line 2808 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7463 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 665: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2812 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7472 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 666: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2820 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7480 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 667: // findProjectionObjectField: projectionFieldname findProjection
#line 2823 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7488 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 668: // setExpression: allElementsTrue
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7494 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 669: // setExpression: anyElementTrue
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7500 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 670: // setExpression: setDifference
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7506 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 671: // setExpression: setEquals
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7512 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 672: // setExpression: setIntersection
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7518 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 673: // setExpression: setIsSubset
#line 2829 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7524 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 674: // setExpression: setUnion
#line 2830 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7530 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 675: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2834 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7538 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 676: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2840 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7546 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 677: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2846 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7555 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 678: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2854 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7567 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 679: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2865 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7579 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 680: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2875 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7588 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 681: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2883 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7600 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 682: // literalEscapes: const
#line 2893 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7606 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 683: // literalEscapes: literal
#line 2893 "/opt/dds/src/mongo/db/cst/grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7612 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 684: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2897 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7621 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 685: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2904 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7630 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 686: // value: simpleValue
#line 2911 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7636 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 687: // value: compoundValue
#line 2911 "/opt/dds/src/mongo/db/cst/grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7642 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 688: // compoundValue: valueArray
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7648 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 689: // compoundValue: valueObject
#line 2915 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7654 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 690: // valueArray: "array" values "end of array"
#line 2919 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7662 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 691: // values: %empty
#line 2925 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { }
#line 7668 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 692: // values: values value
#line 2926 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7677 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 693: // valueObject: "object" valueFields "end of object"
#line 2933 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7685 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 694: // valueFields: %empty
#line 2939 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7693 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 695: // valueFields: valueFields valueField
#line 2942 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7702 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 696: // valueField: valueFieldname value
#line 2949 "/opt/dds/src/mongo/db/cst/grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7710 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 697: // valueFieldname: invariableUserFieldname
#line 2956 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7716 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 698: // valueFieldname: stageAsUserFieldname
#line 2957 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7722 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 699: // valueFieldname: argAsUserFieldname
#line 2958 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7728 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 700: // valueFieldname: aggExprAsUserFieldname
#line 2959 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7734 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 701: // valueFieldname: idAsUserFieldname
#line 2960 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7740 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 702: // valueFieldname: elemMatchAsUserFieldname
#line 2961 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7746 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 703: // compExprs: cmp
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7752 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 704: // compExprs: eq
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7758 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 705: // compExprs: gt
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7764 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 706: // compExprs: gte
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7770 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 707: // compExprs: lt
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7776 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 708: // compExprs: lte
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7782 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 709: // compExprs: ne
#line 2964 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7788 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 710: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2966 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7797 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 711: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2971 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7806 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 712: // gt: "object" GT exprFixedTwoArg "end of object"
#line 2976 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7815 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 713: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 2981 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7824 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 714: // lt: "object" LT exprFixedTwoArg "end of object"
#line 2986 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7833 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 715: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 2991 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7842 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 716: // ne: "object" NE exprFixedTwoArg "end of object"
#line 2996 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7851 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 717: // typeExpression: convert
#line 3002 "/opt/dds/src/mongo/db/cst/grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7857 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 718: // typeExpression: toBool
#line 3003 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7863 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 719: // typeExpression: toDate
#line 3004 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7869 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 720: // typeExpression: toDecimal
#line 3005 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7875 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 721: // typeExpression: toDouble
#line 3006 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7881 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 722: // typeExpression: toInt
#line 3007 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7887 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 723: // typeExpression: toLong
#line 3008 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7893 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 724: // typeExpression: toObjectId
#line 3009 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7899 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 725: // typeExpression: toString
#line 3010 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7905 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 726: // typeExpression: type
#line 3011 "/opt/dds/src/mongo/db/cst/grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7911 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 727: // onErrorArg: %empty
#line 3016 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7919 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 728: // onErrorArg: "onError argument" expression
#line 3019 "/opt/dds/src/mongo/db/cst/grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7927 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 729: // onNullArg: %empty
#line 3026 "/opt/dds/src/mongo/db/cst/grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7935 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 730: // onNullArg: "onNull argument" expression
#line 3029 "/opt/dds/src/mongo/db/cst/grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7943 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 731: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 3036 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7954 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 732: // toBool: "object" TO_BOOL expression "end of object"
#line 3045 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7962 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 733: // toDate: "object" TO_DATE expression "end of object"
#line 3050 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7970 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 734: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3055 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7978 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 735: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3060 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7986 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 736: // toInt: "object" TO_INT expression "end of object"
#line 3065 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7994 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 737: // toLong: "object" TO_LONG expression "end of object"
#line 3070 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8002 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 738: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3075 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8010 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 739: // toString: "object" TO_STRING expression "end of object"
#line 3080 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8018 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;

  case 740: // type: "object" TYPE expression "end of object"
#line 3085 "/opt/dds/src/mongo/db/cst/grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8026 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"
    break;


#line 8030 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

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


  const short ParserGen::yypact_ninf_ = -1192;

  const short ParserGen::yytable_ninf_ = -555;

  const short
  ParserGen::yypact_[] =
  {
     -75,  -136,  -113,  -111,  -107,    61,   -99, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192,   117,    -8,   294,  2306,  1363,
     -97,  2356,  -113,   -94,   -88,  2356,   -86,     4, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
    4307, -1192,  4471, -1192, -1192, -1192,   -86,   -42, -1192, -1192,
   -1192, -1192, -1192,   -73,  4963, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,  5127, -1192, -1192,  5127, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,   182,
   -1192, -1192,    14, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,    57, -1192, -1192,    88,
     -99, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192,  2126, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192,    96, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,  1554, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192,    -3, -1192, -1192, -1192,  2381,  2356,
     208, -1192,  2667,  1936,  2831,  4635,  4635,  4635,   -59,   -54,
     -59,   -53,   -48,  4471,  4635,  4635,  4635,   -48,  4635,  4635,
     -48,   -43,   -40,   -39,   -86,  4635,  4635,   -36,   -35,   -86,
     -86,   -86,   -86,  4799,  4799,  4799,  4635,   -33,   -48,   -32,
     -31,  4635,   -86,  4471,  4635,   -48,   -48,  4799,   -48,   -29,
     -28,   -26,   -19,  4635,  4799,  4799,  4799,   -18,  4635,    -9,
    4635,   -48,   -48,   -86,    94,  4799,  4799,    -7,  4799,    -4,
     -48,  4635,     1,   -59,     2,  4635,   -86,   -86,   -86,   -86,
     -86,     3,   -86,  4799,   -48,     9,    13,   -48,    15,  4635,
    4635,    16,    19,  4635,    30,  4471,  4471,    31,    32,    37,
      40,  4635,  4635,  4471,  4471,  4471,  4471,  4471,  4471,  4471,
    4471,  4471,  4471,   -86,    42,  4471,  4799,  4799,  2668,    -5,
      87,  -113,   -50,  -113, -1192,  2552,  5127,  5127,  2487, -1192,
    -131, -1192,  5272, -1192,  5272, -1192,    66,    84, -1192, -1192,
   -1192, -1192,  4307, -1192, -1192,  4471, -1192, -1192, -1192, -1192,
   -1192,    71, -1192,    74,    76,    77,  4471,   125,  4471,  4471,
     126,   133,   136,   137,   138,   141,   143,   144,   148, -1192,
   -1192,  4307,   150,   151,   152,  4471,  4471,   149,   159,   214,
     217,  2126,   218, -1192,   158, -1192,   160,   223,   161,   162,
     229,   168,   169,   170,  4471,   171,  4471,  4471,   174,   247,
     180,   181,   183,   185,   246,   186,   187,   189,  4471,   199,
     200,  4471,  4471,  4471,   201,   266,   203,   207,   273,   210,
     211,   276,   213,   220,  4307,   222,  4471,   224,   259,   263,
     281,   264,   267,   271,   272,   274,   275,   277,   278,   285,
     330,   289,   290,   337,   295,   297,  4471,   340,   298,   299,
    4471,   301,   308,  4471,   310,  4471,   311,   368,   316,   321,
     323,   383,   384,  4471,   281,   345,   326,   327,   328,  4471,
    4471,   333,  4471,   334,   335,  4471,   336,   338,  4471,   339,
    4471,   342,   346,  4471,  4471,  4471,  4471,   354,   355,   356,
     359,   360,   362,   363,   364,   367,   369,   371,   373,   281,
    4471,   374,   401,   375,   376,   409,   377,   379, -1192, -1192,
   -1192, -1192,  4471, -1192, -1192,    -5,   268,   381, -1192,  4307,
     303,  -143,   296, -1192, -1192, -1192, -1192, -1192,   386,  2356,
     388, -1192, -1192, -1192, -1192, -1192, -1192,   389,  1745, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,     6, -1192,   382, -1192,
   -1192, -1192, -1192,   392, -1192,   393,  4471, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,  2995,  3159,   394,  4471,
   -1192, -1192,  4471,  4471,  4471,   410,  4471,  4471,  4471,  4471,
   -1192, -1192,  4471, -1192, -1192,  4471, -1192, -1192, -1192,  4471,
   -1192,  4471,  4471, -1192,   208,   448, -1192, -1192, -1192, -1192,
    4471, -1192, -1192, -1192,  4471, -1192, -1192,  4471,  4471,  4471,
   -1192,  4471, -1192, -1192,  4471, -1192, -1192,  4471, -1192, -1192,
     395, -1192,  4471, -1192, -1192, -1192,  4471,   451, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192,  4471, -1192, -1192,
    4471, -1192, -1192,  4471,  4471, -1192, -1192,  4471, -1192, -1192,
     397, -1192,  4471, -1192,  4471, -1192, -1192, -1192,  4471,  4471,
    4471,   453,  4471, -1192, -1192, -1192,  4471,  4471, -1192,  4471,
   -1192, -1192,  4471, -1192, -1192,  4471, -1192,  4471, -1192, -1192,
    4471,  4471,  4471,  4471, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,   454,  4471, -1192,  4471,
   -1192, -1192,  4471, -1192, -1192, -1192, -1192,   208,   440, -1192,
   -1192,  2356, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
    2356, -1192, -1192,  5272,  2562, -1192,  5272,   402, -1192,   404,
     406,   412,   413,   414,   415,   456,   417,   419, -1192,  4471,
      85,   459,   467,   459,   468,   468,   468,   432,   433,   435,
   -1192,  4471,   468,  3323,  4471,  4471,   436,   468,   468,   468,
     437,   443, -1192,  4471,   468,   468,   444,   468, -1192,   445,
     447,   481,   500,   504,   450,  4471,   468, -1192, -1192, -1192,
    3323,   452,   455,  4471,  4471,  4471,   458,  4471,   460,   468,
     468, -1192,   208,   473,  2356,   -21,  5416,   475, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,  4471,
     496,   477,   482, -1192,  4471,  4471,   507,   528,  4471,   468,
      -5,   468,   468,  4471,   483,   484,   485,   486,   494,   498,
     537,   503,  3487,  4471,   497,   508,   509,   511,   514,   519,
   -1192,   520,   524,   526,   541,   544,   549,  3651, -1192,   555,
    4471,   571,  4471,  4471,   556,   557,   558,  3815,  3979,  4143,
     561,   562,   563,   565,   568,   572,   573,   574,   575,   576,
     577, -1192, -1192,   579,   580, -1192, -1192,   582, -1192,  4471,
     598, -1192, -1192, -1192, -1192,  4471,   620,  4471,   631, -1192,
     456, -1192,   586,   496, -1192,   587,   591,   593, -1192, -1192,
   -1192,  4471,   595, -1192,   602, -1192,   605,   611, -1192,   613,
     615,   617, -1192,   618,   619,   621, -1192,   622,   623, -1192,
   -1192,  4471,   644,   666, -1192,   625,   628,   630,   633,   634,
   -1192, -1192,   636,   638,   645, -1192,   648, -1192,   649,   651,
   -1192, -1192, -1192, -1192,  4471, -1192,  4471,   671, -1192,  4471,
     496,   655,   656, -1192, -1192, -1192,   658, -1192,   659, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,   662,
    4471,  4471, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,   663, -1192,  4471,   468,   694,   664, -1192,
     667,   670, -1192, -1192,   672,   673,   674, -1192,   686,   507,
     676, -1192, -1192,   677,   678, -1192,  4471,   620, -1192, -1192,
   -1192,   679,   671,   680,   468, -1192,   681,   682, -1192
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     650,     4,   635,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   388,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   649,     0,    70,    72,     0,    71,   137,   651,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   279,   212,   227,   213,   228,   214,   215,
     216,   268,   197,   389,   634,   179,   281,   282,   198,   273,
     274,   199,   180,   181,   217,   275,   276,   229,   230,   280,
     277,   218,   219,   220,   175,   200,   201,   202,   182,   183,
     231,   232,   221,   222,   203,   223,   204,   184,   283,   177,
     176,   205,   269,   233,   234,   235,   237,   236,   206,   238,
     224,   251,   252,   253,   254,   255,   256,   259,   207,   239,
     208,   129,   132,   133,   134,   135,   131,   130,   242,   240,
     241,   243,   244,   245,   209,   258,   261,   186,   187,   188,
     189,   190,   191,   246,   192,   193,   248,   247,   210,   194,
     225,   226,   646,   697,   698,   699,   700,   701,   702,     0,
     636,   645,     0,   324,   323,   322,   320,   319,   318,   312,
     311,   310,   316,   315,   314,   309,   313,   317,   321,    25,
      20,    21,    22,    23,    26,    28,     0,    24,     9,     0,
       7,   326,   325,   285,   286,   287,   288,   289,   290,   291,
     292,   691,   694,   293,   284,   294,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   305,   306,   307,   308,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   345,   346,   347,   340,   341,   342,   343,
     344,   686,   104,   687,   688,   689,   348,   382,   350,   118,
     353,   360,   361,   352,   351,   362,   370,   369,   391,   431,
     392,   393,   394,   395,   396,   397,   398,   399,   400,   401,
     407,   408,   409,   410,   412,   411,   402,   403,   404,   405,
     406,   422,   423,   424,   425,   426,   427,   428,   429,   430,
     432,   433,   434,   435,   436,   363,   474,   475,   476,   372,
     480,   481,   482,   483,   484,   485,   486,   487,   367,   500,
     501,   502,   371,   529,   530,   531,   532,   535,   533,   534,
     540,   542,   536,   537,   543,   541,   538,   539,   503,   504,
     505,   511,   520,   506,   507,   508,   509,   510,   512,   513,
     514,   515,   516,   517,   518,   519,   521,   368,   668,   669,
     670,   671,   672,   673,   674,   364,   682,   683,   365,   703,
     704,   705,   706,   707,   708,   709,   366,   717,   718,   719,
     720,   721,   722,   723,   724,   725,   726,   120,   127,   128,
     112,    90,    87,    88,    64,    63,    60,    59,    62,    56,
      55,    58,    48,    47,    50,    52,    51,    54,     0,    49,
      53,    57,    61,   655,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    65,    66,    67,   657,    68,
     652,   654,   659,   658,   656,   653,   644,   643,   642,   641,
     638,   637,   640,   639,     0,   647,   648,    18,     0,     0,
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
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     122,     0,     0,     0,   390,     0,     0,     0,     0,   664,
       0,    27,     0,    29,     0,    69,     0,     0,   690,   692,
     693,   695,     0,   377,   349,     0,   354,   379,   355,   359,
     380,     0,   358,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   348,
     348,     0,     0,     0,     0,     0,     0,   552,     0,     0,
       0,     9,     0,   356,     0,   357,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   491,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     609,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   609,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   609,
       0,     0,     0,     0,     0,     0,     0,     0,   381,   385,
     386,   383,     0,   387,   121,     0,   124,   113,    89,     0,
       0,     0,     0,    91,    93,    94,    92,    95,     0,     0,
       0,   667,   666,   663,   665,   631,   632,     0,     0,    30,
      32,    33,    34,    35,    31,    17,     0,   696,     0,   439,
     467,   470,   437,     0,   477,     0,     0,   488,   489,   466,
     469,   468,   438,   471,   440,   710,     0,     0,     0,     0,
     461,   464,     0,     0,     0,   544,     0,     0,     0,     0,
     565,   567,     0,   568,   570,     0,   574,   576,   472,     0,
     711,     0,     0,   442,     0,     0,   494,   443,   712,   713,
       0,   577,   579,   495,     0,   497,   498,     0,     0,     0,
     499,     0,   571,   573,     0,   586,   588,     0,   589,   591,
       0,   444,     0,   446,   714,   715,     0,     0,   413,   414,
     415,   416,   417,   418,   419,   420,   421,     0,   598,   600,
       0,   601,   603,     0,     0,   580,   582,     0,   716,   454,
       0,   478,     0,   473,     0,   617,   618,   619,     0,     0,
       0,     0,     0,   595,   597,   677,     0,     0,   680,     0,
     460,   463,     0,   375,   376,     0,   457,     0,   623,   624,
       0,     0,     0,     0,   462,   465,   732,   733,   734,   735,
     736,   737,   629,   738,   739,   630,     0,     0,   740,     0,
     583,   585,     0,   592,   594,   384,   123,     0,     0,   108,
      96,     0,    90,   105,    98,   100,   103,   102,   101,   660,
       0,   661,   633,     0,     0,    74,     0,     0,   378,     0,
       0,     0,     0,     0,     0,   727,     0,     0,   553,     0,
     550,   523,   558,   523,   525,   525,   525,     0,     0,     0,
     492,     0,   525,     0,   604,   604,     0,   525,   525,   525,
       0,     0,   610,     0,   525,   525,     0,   525,   348,     0,
       0,   614,     0,     0,     0,     0,   525,   348,   348,   348,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   525,
     525,   125,     0,     0,     0,     0,     0,     0,    77,    73,
      75,    76,    19,   675,   676,   373,   522,   490,   684,     0,
     729,     0,     0,   545,     0,     0,   546,   556,     0,   525,
       0,   525,   525,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   605,     0,     0,     0,     0,     0,     0,
     685,     0,     0,     0,     0,     0,     0,     0,   479,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   126,   119,     0,    91,    97,    99,     0,   728,     0,
       0,   449,   450,   555,   551,     0,   560,     0,     0,   524,
     727,   559,     0,   729,   526,     0,     0,     0,   441,   452,
     453,     0,     0,   374,     0,   606,     0,     0,   451,     0,
       0,     0,   445,     0,     0,     0,   447,     0,     0,   455,
     615,     0,     0,     0,   456,     0,     0,     0,     0,     0,
     622,   625,     0,     0,     0,   458,     0,   459,     0,     0,
     107,   106,   662,   730,     0,   547,     0,   548,   557,     0,
     729,     0,     0,   566,   569,   575,     0,   578,     0,   607,
     608,   572,   587,   590,   611,   599,   602,   581,   448,     0,
       0,     0,   612,   596,   678,   679,   681,   626,   627,   628,
     613,   584,   593,     0,   561,     0,   525,   550,     0,   564,
       0,     0,   496,   616,     0,     0,     0,   549,     0,   546,
       0,   528,   493,     0,     0,   731,     0,   560,   527,   621,
     620,     0,   548,     0,   525,   562,     0,     0,   563
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1192, -1192, -1192,   492,   730, -1192, -1192, -1192, -1192,    12,
   -1192, -1192, -1192, -1192, -1192, -1192,   121,  -970,  -608,   258,
     -15, -1192, -1192,  -267,     0, -1192, -1192, -1192, -1192,  -254,
    -336, -1192, -1192, -1192,  -335, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,   -12, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192,   -10, -1192,   -13, -1192,   -68, -1192, -1192,   -51,
     -38,   -34,   -25,   -16,   -85,    29,   -64,    33,    43,    53,
      91,   105,   -11,     5,    -6,    27,  -628,   650,  -656,   -72,
   -1192,   -56, -1192,  -355,   -76,   353,   172, -1192,   -55,  -180,
    5106,  5009, -1192, -1192, -1192,    -1, -1192,  -830, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192,  -283,  -981, -1192, -1192, -1192, -1192,
    -537,  -547,  -523, -1192, -1192, -1192, -1192,  -541, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,  -288, -1192, -1192,  -720, -1192, -1192, -1192,
   -1192,  -548, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,   683,  -539, -1192, -1192,
   -1192, -1192,   140, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192,  -469, -1192, -1192, -1192, -1192, -1192,
   -1192,   269, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192,  -420, -1191, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192
  };

  const short
  ParserGen::yydefgoto_[] =
  {
      -1,     5,     7,    16,   767,    27,    28,    29,    30,  1025,
      31,    32,    33,    34,   508,   643,   849,   850,   473,  1033,
     645,   852,  1034,  1035,     9,    17,    79,    80,   452,   632,
     833,   834,  1026,  1106,  1027,   835,    81,   836,   837,    82,
      83,   631,    84,   223,    86,    87,   630,   826,  1018,  1103,
      88,   224,   225,    97,    98,   226,   290,   291,   292,   293,
     294,   295,   296,   297,   298,   299,   300,   301,   302,   303,
     304,   305,   306,   307,   308,   309,   310,   318,   514,   654,
     657,   694,   658,   320,   321,   670,   720,   322,   323,   660,
     661,   324,   628,   821,   822,   227,   228,   637,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   340,   341,   342,   343,   344,   345,   346,
     347,   348,   349,   350,   351,   352,   353,   354,   355,   356,
     357,   358,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   905,   373,   374,   375,
     376,   377,   378,   379,  1129,  1134,   380,   381,   382,  1050,
    1196,  1296,  1126,   885,  1127,  1198,  1131,  1257,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,  1144,   398,   399,   937,   400,   401,   402,
    1161,   768,   403,   404,   405,   406,   407,   408,   409,   410,
     411,   412,   413,   414,   415,   416,   847,   505,    13,    19,
     506,   229,   230,    11,    18,    99,   490,   491,   492,   493,
     494,   638,   639,   417,   418,   419,   420,   421,   422,   423,
     424,   425,   426,   427,   312,   313,   314,   512,   315,   513,
     651,   231,   428,   429,   430,   431,   432,   433,   434,   435,
     436,  1120,  1190,   437,   438,   439,   440,   441,   442,   443,
     444,   445,   446
  };

  const short
  ParserGen::yytable_[] =
  {
     319,   824,   845,    96,    90,    85,    90,    89,   480,   448,
     250,   480,  1262,   449,   250,   252,    91,   488,  1036,   252,
     488,  1022,   254,   876,   877,   474,   251,     6,   474,   482,
     251,   828,   482,   249,   851,   829,   851,   257,   489,   769,
     770,   489,   475,   649,   846,   475,   261,   262,   253,   263,
     264,     8,   253,    10,   971,   476,   265,    12,   476,   477,
     282,    14,   477,  1108,   829,    15,  1111,   232,   478,  1298,
     255,   478,    35,   830,  1135,  1136,   256,   479,   258,   831,
     479,  1141,   236,   237,   238,   260,  1147,  1148,  1149,  1006,
     450,   266,   267,  1153,  1154,   507,  1156,   841,   842,   509,
     268,   269,   830,   510,   316,  1166,   629,   825,   831,   666,
     668,   270,  1124,  -554,  -554,   669,  1125,   640,  1179,  1180,
     679,   856,   481,   680,   681,   481,   483,   685,   686,   483,
     704,   706,   707,   273,   718,   721,   484,   722,   832,   484,
       1,     2,     3,     4,   723,   734,   485,   855,  1200,   485,
    1202,  1203,   859,   274,   736,   860,   756,   861,   862,   760,
     659,   659,   659,   284,   763,   765,   773,   832,   884,   659,
     659,   659,   779,   659,   659,   879,   780,   886,   782,   785,
     659,   659,   788,   857,   486,   741,   742,   486,   695,   695,
     695,   659,   743,   790,   793,   794,   659,  1016,   487,   659,
     795,   487,   695,   796,  1036,   810,   864,   867,   659,   695,
     695,   695,   878,   659,   868,   659,   247,   869,   870,   871,
     695,   695,   872,   695,   873,   874,   659,   744,   745,   875,
     659,   887,   880,   881,   888,   889,   746,   747,   695,   890,
     892,   891,   893,   894,   659,   659,   895,   748,   659,   896,
     897,   898,   900,   496,   497,   903,   659,   659,   498,   499,
     904,   906,   907,   910,   908,   930,   909,   911,   912,   749,
     913,   695,   695,    20,    21,    22,    23,    24,    25,    26,
     915,   916,   920,   921,   922,   500,   501,   853,   923,   853,
     924,   925,   926,   927,   928,   936,   502,   503,  1017,   263,
     264,   929,    36,   931,    37,   933,   265,    38,    39,    40,
      41,    42,    43,    44,    45,  1308,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
     934,   266,   267,  1326,   935,   938,   504,   947,   939,    70,
     268,   269,   940,   941,   950,   942,   943,   954,   944,   945,
    1020,   270,   972,   696,   699,   702,   946,   233,   234,   235,
     948,   949,   236,   237,   238,    71,   951,   716,   952,   955,
     956,    72,   958,   273,   727,   730,   733,   263,   264,   959,
      73,   961,   963,   964,   265,   752,   755,   965,   759,   239,
     240,   241,   966,   274,   967,   968,   969,   973,   974,   975,
     242,   243,   244,   777,   978,   980,   981,   983,  1009,   984,
     986,    74,  1157,   988,    75,   851,  1012,   989,   851,   266,
     267,  1167,  1168,  1169,  1049,   994,   995,   996,   268,   269,
     997,   998,   647,   999,  1000,  1001,   814,   817,  1002,   270,
    1003,   671,  1004,   636,  1005,  1008,  1010,  1011,  1013,  1024,
    1014,  1019,  1038,   665,  1061,   667,  1021,  1029,    76,  1031,
    1032,   273,  1039,  1040,  1044,  1070,  1073,  1079,  1085,  1097,
    1102,   710,  1128,  1112,    77,  1113,    78,  1114,   698,   701,
    1119,   274,  1115,  1130,  1116,  1117,  1118,  1121,   250,  1122,
      90,   715,  1201,   252,   245,   246,   247,   248,   726,   729,
     732,  1133,  1137,  1138,   251,  1139,  1146,  1160,  1150,   751,
     754,   646,   758,  1151,  1155,  1162,  1158,  1159,   764,  1163,
    1164,  1189,  1171,   791,   792,  1172,   253,   776,  1176,  1195,
    1178,   799,   800,   801,   802,   803,   804,   805,   806,   807,
     808,   480,   480,   811,  1182,  1187,  1197,   480,  1191,   480,
     488,   488,  1211,  1192,  1205,  1206,  1207,  1208,   474,   474,
     813,   816,   482,   482,   474,  1209,   474,  1216,   482,  1210,
     482,   489,   489,   858,  1212,   475,   475,   489,  1217,   489,
    1218,   475,  1219,   475,   863,  1220,   865,   866,   476,   476,
    1221,  1222,   477,   477,   476,  1223,   476,  1224,   477,  1231,
     477,   478,   478,   882,   883,    90,   819,   478,   820,   478,
     479,   479,  1225,   636,   250,  1226,   479,   823,   479,   252,
    1227,   827,   899,   838,   901,   902,  1229,  1234,  1235,  1236,
     251,  1213,  1254,  1240,  1241,  1242,   914,   840,  1243,   917,
     918,   919,  1244,  1256,  1245,  1246,  1247,  1248,  1249,  1250,
    1259,  1251,   253,  1252,   932,   481,   481,  1261,  1263,   483,
     483,   481,  1264,   481,  1265,   483,  1267,   483,   853,   484,
     484,   853,  1268,  1280,   953,   484,  1269,   484,   957,   485,
     485,   960,  1270,   962,  1271,   485,  1272,   485,  1273,  1274,
    1275,   970,  1276,  1277,  1278,  1281,  1282,   976,   977,  1283,
     979,  1284,  1295,   982,  1285,  1286,   985,  1287,   987,  1288,
     311,   990,   991,   992,   993,  1125,  1289,   486,   486,  1290,
    1291,  1316,  1292,   486,   453,   486,  1299,  1300,  1007,  1301,
    1302,   487,   487,  1303,  1306,  1310,  1023,   487,  1311,   487,
    1015,  1312,   511,  1313,  1314,  1315,   259,  1318,  1319,  1320,
    1323,  1325,  1327,  1328,  1028,   854,   644,  1110,  1105,  1184,
    1132,  1186,  1317,   787,  1309,  1324,  1322,  1145,   844,   495,
    1260,     0,   652,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1041,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   447,  1045,     0,     0,
    1046,  1047,  1048,     0,  1051,  1052,  1053,  1054,     0,     0,
    1055,   250,     0,  1056,     0,     0,   252,  1057,   250,  1058,
    1059,     0,     0,   252,     0,     0,  1060,   251,  1062,     0,
       0,     0,  1063,     0,   251,  1064,  1065,  1066,     0,  1067,
    1037,  1030,  1068,     0,     0,  1069,     0,     0,     0,   253,
    1071,     0,     0,     0,  1072,     0,   253,     0,     0,     0,
       0,     0,     0,     0,     0,  1074,     0,     0,  1075,     0,
     675,  1076,  1077,   678,     0,  1078,     0,     0,     0,     0,
    1080,     0,  1081,     0,     0,     0,  1082,  1083,  1084,     0,
    1086,   705,     0,     0,  1087,  1088,     0,  1089,   712,   713,
    1090,   717,   719,  1091,     0,  1092,     0,     0,  1093,  1094,
    1095,  1096,     0,     0,   738,   739,     0,     0,     0,     0,
       0,     0,     0,   761,     0,  1098,     0,  1099,     0,     0,
    1100,     0,     0,     0,     0,     0,     0,   778,   480,  1101,
     781,   480,     0,     0,   786,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   474,     0,     0,   474,   482,
       0,     0,   482,     0,     0,     0,     0,  1123,   489,     0,
       0,   489,   475,     0,     0,   475,     0,     0,     0,  1140,
       0,  1142,  1143,  1143,     0,   476,     0,     0,   476,   477,
       0,  1152,   477,     0,     0,     0,     0,     0,   478,     0,
     250,   478,     0,  1165,     0,   252,     0,   479,  1170,   250,
     479,  1173,  1174,  1175,   252,  1177,   251,     0,     0,     0,
       0,     0,     0,  1104,  1181,   251,     0,     0,  1028,     0,
       0,     0,  1107,     0,     0,     0,     0,  1188,   253,     0,
       0,     0,  1193,  1194,     0,     0,  1199,   253,     0,     0,
       0,  1204,   481,     0,     0,   481,   483,     0,     0,   483,
    1214,  1215,     0,     0,     0,     0,   484,     0,     0,   484,
       0,     0,     0,     0,     0,     0,   485,     0,  1230,   485,
    1232,  1233,     0,   250,     0,   250,     0,     0,   252,     0,
     252,     0,     0,     0,     0,     0,     0,     0,     0,   251,
       0,   251,     0,     0,     0,     0,  1183,  1253,     0,     0,
       0,     0,     0,  1255,   486,  1258,     0,   486,     0,     0,
       0,   253,     0,   253,     0,     0,     0,     0,   487,  1266,
       0,   487,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1279,
       0,     0,   311,     0,     0,   656,   656,   656,     0,     0,
       0,     0,     0,     0,   656,   656,   656,     0,   656,   656,
       0,     0,  1293,     0,  1294,   656,   656,  1297,     0,     0,
       0,     0,     0,   693,   693,   693,   656,     0,     0,     0,
       0,   656,     0,     0,   656,     0,     0,   693,  1304,  1305,
       0,     0,     0,   656,   693,   693,   693,     0,   656,     0,
     656,     0,     0,  1307,     0,   693,   693,     0,   693,     0,
       0,   656,     0,     0,     0,   656,     0,     0,     0,     0,
       0,     0,     0,   693,  1321,     0,     0,     0,     0,   656,
     656,     0,     0,   656,     0,     0,     0,     0,     0,     0,
       0,   656,   656,     0,   682,     0,     0,     0,     0,   687,
     688,   689,   690,   692,   697,   700,   693,   693,     0,     0,
       0,     0,   709,     0,     0,     0,     0,   714,     0,     0,
       0,     0,     0,     0,   725,   728,   731,     0,     0,     0,
       0,     0,   311,   740,     0,   750,   753,     0,   757,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   771,
     772,     0,   774,   775,     0,     0,     0,     0,     0,     0,
       0,   311,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   809,     0,     0,   812,   815,     0,     0,
       0,     0,     0,     0,     0,     0,   100,   101,   102,   103,
     104,   105,   106,    37,   107,   108,    38,    39,    40,    41,
      42,    43,    44,    45,   311,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,   109,
     110,   111,   112,   113,     0,     0,   114,   115,     0,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,   130,     0,     0,     0,   131,   132,     0,
       0,     0,   133,     0,   134,   135,   136,   137,     0,   138,
       0,   139,   140,   141,     0,     0,   142,   143,   144,    73,
     145,     0,   146,   147,   148,   149,     0,     0,     0,   150,
     151,   152,   153,   154,   155,   156,   157,     0,     0,   311,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
       0,   168,   169,   170,   171,   172,     0,     0,   173,   174,
     175,   176,   177,   178,   179,     0,     0,   180,   181,   182,
     183,   184,   185,   186,   187,   188,     0,   189,   190,   191,
     192,   193,   194,   195,   196,   197,     0,     0,   198,   199,
     200,   201,   202,   203,   204,   205,   206,     0,     0,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   217,
     218,   219,   220,     0,   221,    78,   222,   515,   516,   517,
     518,   519,   520,   521,    37,   522,   523,    38,    39,    40,
      41,    42,    43,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
     524,   525,   526,   527,   528,     0,     0,   529,   530,     0,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,   543,   544,   545,     0,     0,     0,   546,   547,
       0,     0,     0,   633,     0,     0,   548,   549,   550,     0,
     551,     0,   552,   553,   554,     0,     0,   555,   556,   557,
     634,   558,     0,   559,   560,   561,   562,     0,     0,     0,
     563,   564,   565,   566,   567,   568,   569,   570,     0,     0,
       0,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,     0,   581,   582,   583,   584,   585,     0,     0,   586,
     587,   588,   589,   590,   591,   592,     0,     0,   593,   594,
     595,   596,   597,   598,   599,   600,   635,     0,   602,   603,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   604,
     605,   606,   607,   608,   609,   610,   611,   612,     0,     0,
     613,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,     0,   627,    94,    95,   515,   516,
     517,   518,   519,   520,   521,    37,   522,   523,    38,    39,
      40,    41,    42,    43,    44,    45,     0,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,   524,   525,   526,   527,   528,     0,     0,   529,   530,
       0,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,   543,   544,   545,     0,     0,     0,   546,
     547,     0,     0,     0,     0,     0,     0,   548,   549,   550,
       0,   551,     0,   552,   553,   554,     0,     0,   555,   556,
     557,   634,   558,     0,   559,   560,   561,   562,     0,     0,
       0,   563,   564,   565,   566,   567,   568,   569,   570,     0,
       0,     0,   571,   572,   573,   574,   575,   576,   577,   578,
     579,   580,     0,   581,   582,   583,   584,   585,     0,     0,
     586,   587,   588,   589,   590,   591,   592,     0,     0,   593,
     594,   595,   596,   597,   598,   599,   600,   601,     0,   602,
     603,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     604,   605,   606,   607,   608,   609,   610,   611,   612,     0,
       0,   613,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,     0,   627,    94,    95,   100,
     101,   102,   103,   104,   105,   106,    37,   107,   108,    38,
      39,    40,    41,    42,    43,    44,    45,     0,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,   109,   110,   111,   112,   113,     0,     0,   114,
     115,     0,   116,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,   129,   130,     0,     0,     0,
     131,   132,     0,     0,     0,   133,     0,   650,   135,   136,
     137,     0,   138,     0,   139,   140,   141,     0,     0,   142,
     143,   144,    73,   145,     0,   146,   147,   148,   149,     0,
       0,     0,   150,   151,   152,   153,   154,   155,   156,   157,
       0,     0,     0,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,     0,   168,   169,   170,   171,   172,     0,
       0,   173,   174,   175,   176,   177,   178,   179,     0,     0,
     180,   181,   182,   183,   184,   185,   186,   187,   188,     0,
     189,   190,   191,   192,   193,   194,   195,   196,   197,     0,
       0,   198,   199,   200,   201,   202,   203,   204,   205,   206,
       0,     0,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,   219,   220,     0,   221,    78,   515,
     516,   517,   518,   519,   520,   521,     0,   522,   523,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   524,   525,   526,   527,   528,     0,     0,   529,
     530,     0,   531,   532,   533,   534,   535,   536,   537,   538,
     539,   540,   541,   542,   543,   544,   545,     0,     0,     0,
     546,   547,     0,     0,     0,     0,     0,     0,   548,   549,
     550,     0,   551,     0,   552,   553,   554,     0,     0,   555,
     556,   557,     0,   558,     0,   559,   560,   561,   562,     0,
       0,     0,   563,   564,   565,   566,   567,   568,   569,   570,
       0,     0,     0,   571,   572,   573,   574,   575,   576,   577,
     578,   579,   580,     0,   581,   582,   583,   584,   585,     0,
       0,   586,   587,   588,   589,   590,   591,   592,     0,     0,
     593,   594,   595,   596,   597,   598,   599,   600,   601,     0,
     602,   603,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   604,   605,   606,   607,   608,   609,   610,   611,   612,
       0,     0,   613,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,    37,   627,     0,    38,
      39,    40,    41,    42,    43,    44,    45,     0,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    92,     0,     0,
       0,    37,     0,     0,    38,    39,    40,    41,    42,    43,
      44,    45,    93,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,   233,   234,   235,
       0,     0,   236,   237,   238,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   239,
     240,   241,   641,     0,     0,     0,     0,     0,     0,     0,
     242,   243,   244,     0,     0,     0,     0,   642,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,    94,    95,
      38,    39,    40,    41,    42,    43,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   245,   246,   247,   248,   843,     0,
       0,     0,    37,    94,    95,    38,    39,    40,    41,    42,
      43,    44,    45,   634,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   233,   234,   235,     0,     0,   236,   237,
     238,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1109,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   239,   240,   241,   634,     0,
       0,     0,     0,     0,     0,     0,   242,   243,   244,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,    94,
      95,    38,    39,    40,    41,    42,    43,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,     0,   839,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   233,   234,
     235,     0,     0,   236,   237,   238,     0,   648,     0,   818,
       0,     0,     0,     0,    94,    95,     0,     0,   263,   264,
     245,   246,   247,   248,    73,   265,     0,     0,     0,     0,
     239,   240,   241,     0,     0,     0,     0,     0,     0,     0,
       0,   242,   243,   244,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,   268,
     269,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     271,   272,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   273,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      78,     0,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   245,   246,   247,   248,   287,
     288,   289,   261,   262,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   233,   234,   235,     0,     0,   236,   237,   238,
       0,   653,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,   265,
       0,     0,     0,     0,   239,   240,   241,     0,     0,     0,
       0,     0,     0,     0,     0,   242,   243,   244,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,   268,   269,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   270,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   316,   317,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   273,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   245,
     246,   247,   248,   287,   288,   289,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   233,   234,   235,     0,
       0,   236,   237,   238,     0,  1042,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,   265,     0,     0,     0,     0,   239,   240,
     241,     0,     0,     0,     0,     0,     0,     0,     0,   242,
     243,   244,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,   268,   269,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   316,   317,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     273,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   245,   246,   247,   248,   287,   288,   289,
     261,   262,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     233,   234,   235,     0,     0,   236,   237,   238,     0,  1043,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,   265,     0,     0,
       0,     0,   239,   240,   241,     0,     0,     0,     0,     0,
       0,     0,     0,   242,   243,   244,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,   268,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   316,   317,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   273,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   245,   246,   247,
     248,   287,   288,   289,   261,   262,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   233,   234,   235,     0,     0,   236,
     237,   238,     0,  1115,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,   239,   240,   241,     0,
       0,     0,     0,     0,     0,     0,     0,   242,   243,   244,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,   268,   269,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   316,   317,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   273,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   245,   246,   247,   248,   287,   288,   289,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   233,   234,
     235,     0,     0,   236,   237,   238,     0,  1213,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,   265,     0,     0,     0,     0,
     239,   240,   241,     0,     0,     0,     0,     0,     0,     0,
       0,   242,   243,   244,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,   268,
     269,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     316,   317,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   273,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   245,   246,   247,   248,   287,
     288,   289,   261,   262,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   233,   234,   235,     0,     0,   236,   237,   238,
       0,  1228,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,   265,
       0,     0,     0,     0,   239,   240,   241,     0,     0,     0,
       0,     0,     0,     0,     0,   242,   243,   244,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,   268,   269,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   270,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   316,   317,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   273,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   245,
     246,   247,   248,   287,   288,   289,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   233,   234,   235,     0,
       0,   236,   237,   238,     0,  1237,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,   265,     0,     0,     0,     0,   239,   240,
     241,     0,     0,     0,     0,     0,     0,     0,     0,   242,
     243,   244,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,   268,   269,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   316,   317,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     273,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   245,   246,   247,   248,   287,   288,   289,
     261,   262,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     233,   234,   235,     0,     0,   236,   237,   238,     0,  1238,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,   265,     0,     0,
       0,     0,   239,   240,   241,     0,     0,     0,     0,     0,
       0,     0,     0,   242,   243,   244,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,   268,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   316,   317,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   273,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   245,   246,   247,
     248,   287,   288,   289,   261,   262,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   233,   234,   235,     0,     0,   236,
     237,   238,     0,  1239,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,   239,   240,   241,     0,
       0,     0,     0,     0,     0,     0,     0,   242,   243,   244,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,   268,   269,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   316,   317,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   273,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   245,   246,   247,   248,   287,   288,   289,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   233,   234,
     235,     0,     0,   236,   237,   238,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,   265,     0,     0,     0,     0,
     239,   240,   241,     0,     0,     0,     0,     0,     0,     0,
       0,   242,   243,   244,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,   268,
     269,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     271,   272,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   273,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   245,   246,   247,   248,   287,
     288,   289,   261,   262,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   233,   234,   235,     0,     0,   236,   237,   238,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   263,   264,     0,     0,     0,     0,     0,   265,
       0,     0,     0,     0,   239,   240,   241,     0,     0,     0,
       0,     0,     0,     0,     0,   242,   243,   244,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   266,   267,     0,     0,     0,     0,
       0,     0,     0,   268,   269,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   270,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   316,   317,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   273,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   245,
     246,   247,   248,   287,   288,   289,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   233,   234,   235,     0,
       0,   236,   237,   238,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,     0,     0,
       0,     0,     0,   265,     0,     0,     0,     0,   239,   240,
     241,     0,     0,     0,     0,     0,     0,     0,     0,   242,
     243,   244,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   266,   267,
       0,     0,     0,     0,     0,     0,     0,   268,   269,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   655,   317,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     273,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   245,   246,   247,   248,   287,   288,   289,
     261,   262,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     233,   234,   235,     0,     0,   236,   237,   238,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     263,   264,     0,     0,     0,     0,     0,   265,     0,     0,
       0,     0,   239,   240,   241,     0,     0,     0,     0,     0,
       0,     0,     0,   242,   243,   244,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,     0,     0,     0,     0,     0,     0,
       0,   268,   269,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   655,   691,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   273,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   245,   246,   247,
     248,   287,   288,   289,   261,   262,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   233,   234,   235,     0,     0,   236,
     237,   238,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,   265,     0,     0,     0,     0,   239,   240,   241,     0,
       0,     0,     0,     0,     0,     0,     0,   242,   243,   244,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,     0,     0,
       0,     0,     0,     0,     0,   268,   269,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   451,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   273,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   245,   246,   247,   248,   287,   288,   289,   454,   455,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   456,   457,
     458,     0,     0,   459,   460,   461,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
       0,     0,     0,     0,     0,   265,     0,     0,     0,     0,
     462,   463,   464,     0,     0,     0,     0,     0,     0,     0,
       0,   465,   466,   467,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,     0,     0,     0,     0,     0,     0,     0,   268,
     269,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     316,   468,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   273,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   274,   454,   455,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   469,   470,   471,   472,   287,
     288,   289,     0,   456,   457,   458,     0,     0,   459,   460,
     461,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,     0,     0,     0,     0,     0,
     265,     0,     0,     0,     0,   462,   463,   464,     0,     0,
       0,     0,     0,     0,     0,     0,   465,   466,   467,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   266,   267,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   270,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   316,   848,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   273,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   274,     0,     0,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     469,   470,   471,   472,   287,   288,   289,   233,   234,   235,
       0,     0,   236,   237,   238,     0,  1185,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   263,   264,     0,
       0,     0,     0,     0,   265,     0,     0,     0,     0,   239,
     240,   241,     0,     0,   662,   662,   662,     0,     0,     0,
     242,   243,   244,   662,   662,   662,     0,   662,   662,     0,
       0,     0,     0,     0,   662,   662,     0,     0,     0,   266,
     267,     0,     0,     0,     0,   662,     0,     0,   268,   269,
     662,     0,     0,   662,     0,     0,     0,     0,     0,   270,
       0,     0,   662,     0,     0,     0,     0,   662,     0,   662,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     662,   273,     0,     0,   662,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   662,   662,
       0,   274,   662,     0,     0,     0,     0,     0,     0,     0,
     662,   662,   663,   664,   245,   246,   247,   248,     0,     0,
     672,   673,   674,     0,   676,   677,     0,     0,     0,     0,
       0,   683,   684,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   703,     0,     0,     0,     0,   708,     0,     0,
     711,     0,     0,     0,     0,     0,     0,     0,     0,   724,
       0,     0,     0,     0,   735,     0,   737,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   762,     0,     0,
       0,   766,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   783,   784,     0,     0,   789,
       0,     0,     0,     0,     0,     0,     0,   797,   798
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,   629,   133,    18,    17,    17,    19,    17,    93,    77,
      21,    96,  1203,    77,    25,    21,    17,    93,   848,    25,
      96,   164,    22,   679,   680,    93,    21,   163,    96,    93,
      25,    81,    96,    21,   642,    85,   644,    25,    93,   587,
     588,    96,    93,   512,   175,    96,    51,    52,    21,    91,
      92,   164,    25,   164,   774,    93,    98,   164,    96,    93,
     203,     0,    96,  1033,    85,   164,  1036,   164,    93,  1260,
     164,    96,    80,   123,  1055,  1056,   164,    93,   164,   129,
      96,  1062,    76,    77,    78,    81,  1067,  1068,  1069,   809,
     163,   133,   134,  1074,  1075,    81,  1077,   636,   637,    42,
     142,   143,   123,    15,   163,  1086,    10,    20,   129,   163,
     163,   153,    27,    28,    29,   163,    31,   120,  1099,  1100,
     163,    37,    93,   163,   163,    96,    93,   163,   163,    96,
     163,   163,   163,   175,   163,   163,    93,   163,   188,    96,
     215,   216,   217,   218,   163,   163,    93,    81,  1129,    96,
    1131,  1132,    81,   195,   163,    81,   163,    81,    81,   163,
     515,   516,   517,   205,   163,   163,   163,   188,    19,   524,
     525,   526,   163,   528,   529,    25,   163,    18,   163,   163,
     535,   536,   163,   652,    93,    91,    92,    96,   543,   544,
     545,   546,    98,   163,   163,   163,   551,   825,    93,   554,
     163,    96,   557,   163,  1034,   163,    81,    81,   563,   564,
     565,   566,   681,   568,    81,   570,   210,    81,    81,    81,
     575,   576,    81,   578,    81,    81,   581,   133,   134,    81,
     585,    17,    81,    81,    17,    17,   142,   143,   593,    81,
      17,    81,    81,    81,   599,   600,    17,   153,   603,    81,
      81,    81,    81,    71,    72,    81,   611,   612,    76,    77,
      13,    81,    81,    17,    81,   734,    81,    81,    81,   175,
      81,   626,   627,   156,   157,   158,   159,   160,   161,   162,
      81,    81,    81,    17,    81,   103,   104,   642,    81,   644,
      17,    81,    81,    17,    81,    14,   114,   115,    30,    91,
      92,    81,     8,    81,    10,    81,    98,    13,    14,    15,
      16,    17,    18,    19,    20,  1296,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      81,   133,   134,  1324,    81,    81,   164,    17,    81,    55,
     142,   143,    81,    81,    17,    81,    81,    17,    81,    81,
     829,   153,    17,   543,   544,   545,    81,    71,    72,    73,
      81,    81,    76,    77,    78,    81,    81,   557,    81,    81,
      81,    87,    81,   175,   564,   565,   566,    91,    92,    81,
      96,    81,    81,    25,    98,   575,   576,    81,   578,   103,
     104,   105,    81,   195,    81,    22,    22,    81,    81,    81,
     114,   115,   116,   593,    81,    81,    81,    81,    17,    81,
      81,   127,  1078,    81,   130,  1033,    17,    81,  1036,   133,
     134,  1087,  1088,  1089,    24,    81,    81,    81,   142,   143,
      81,    81,   510,    81,    81,    81,   626,   627,    81,   153,
      81,   523,    81,   468,    81,    81,    81,    81,    81,   163,
      81,    80,    80,   518,    16,   520,   163,    81,   174,    81,
      81,   175,    80,    80,    80,    80,    25,    80,    25,    25,
      40,   553,    23,    81,   190,    81,   192,    81,   544,   545,
      34,   195,    80,    26,    81,    81,    81,    80,   509,    80,
     513,   557,  1130,   509,   208,   209,   210,   211,   564,   565,
     566,    43,    80,    80,   509,    80,    80,    36,    81,   575,
     576,   509,   578,    80,    80,    25,    81,    80,   583,    25,
      80,    35,    80,   605,   606,    80,   509,   593,    80,    32,
      80,   613,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   636,   637,   625,    81,    80,    28,   642,    81,   644,
     636,   637,    25,    81,    81,    81,    81,    81,   636,   637,
     626,   627,   636,   637,   642,    81,   644,    80,   642,    81,
     644,   636,   637,   655,    81,   636,   637,   642,    80,   644,
      81,   642,    81,   644,   666,    81,   668,   669,   636,   637,
      81,    81,   636,   637,   642,    81,   644,    81,   642,    38,
     644,   636,   637,   685,   686,   628,   628,   642,   628,   644,
     636,   637,    81,   638,   635,    81,   642,   628,   644,   635,
      81,   631,   704,   633,   706,   707,    81,    81,    81,    81,
     635,    80,    44,    81,    81,    80,   718,   635,    80,   721,
     722,   723,    80,    33,    81,    81,    81,    81,    81,    80,
      29,    81,   635,    81,   736,   636,   637,    81,    81,   636,
     637,   642,    81,   644,    81,   642,    81,   644,  1033,   636,
     637,  1036,    80,    39,   756,   642,    81,   644,   760,   636,
     637,   763,    81,   765,    81,   642,    81,   644,    81,    81,
      81,   773,    81,    81,    81,    39,    81,   779,   780,    81,
     782,    81,    41,   785,    81,    81,   788,    81,   790,    81,
      70,   793,   794,   795,   796,    31,    81,   636,   637,    81,
      81,    45,    81,   642,    84,   644,    81,    81,   810,    81,
      81,   636,   637,    81,    81,    81,   831,   642,    81,   644,
     822,    81,   260,    81,    81,    81,    26,    81,    81,    81,
      81,    81,    81,    81,   832,   644,   508,  1034,  1022,  1105,
    1053,  1106,  1309,   601,  1297,  1322,  1317,  1065,   638,    96,
    1200,    -1,   513,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   866,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    76,   879,    -1,    -1,
     882,   883,   884,    -1,   886,   887,   888,   889,    -1,    -1,
     892,   832,    -1,   895,    -1,    -1,   832,   899,   839,   901,
     902,    -1,    -1,   839,    -1,    -1,   904,   832,   910,    -1,
      -1,    -1,   914,    -1,   839,   917,   918,   919,    -1,   921,
     856,   839,   924,    -1,    -1,   927,    -1,    -1,    -1,   832,
     932,    -1,    -1,    -1,   936,    -1,   839,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   947,    -1,    -1,   950,    -1,
     527,   953,   954,   530,    -1,   957,    -1,    -1,    -1,    -1,
     962,    -1,   964,    -1,    -1,    -1,   968,   969,   970,    -1,
     972,   548,    -1,    -1,   976,   977,    -1,   979,   555,   556,
     982,   558,   559,   985,    -1,   987,    -1,    -1,   990,   991,
     992,   993,    -1,    -1,   571,   572,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   580,    -1,  1007,    -1,  1009,    -1,    -1,
    1012,    -1,    -1,    -1,    -1,    -1,    -1,   594,  1033,  1017,
     597,  1036,    -1,    -1,   601,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1033,    -1,    -1,  1036,  1033,
      -1,    -1,  1036,    -1,    -1,    -1,    -1,  1049,  1033,    -1,
      -1,  1036,  1033,    -1,    -1,  1036,    -1,    -1,    -1,  1061,
      -1,  1063,  1064,  1065,    -1,  1033,    -1,    -1,  1036,  1033,
      -1,  1073,  1036,    -1,    -1,    -1,    -1,    -1,  1033,    -1,
    1021,  1036,    -1,  1085,    -1,  1021,    -1,  1033,  1090,  1030,
    1036,  1093,  1094,  1095,  1030,  1097,  1021,    -1,    -1,    -1,
      -1,    -1,    -1,  1021,  1102,  1030,    -1,    -1,  1106,    -1,
      -1,    -1,  1030,    -1,    -1,    -1,    -1,  1119,  1021,    -1,
      -1,    -1,  1124,  1125,    -1,    -1,  1128,  1030,    -1,    -1,
      -1,  1133,  1033,    -1,    -1,  1036,  1033,    -1,    -1,  1036,
    1142,  1143,    -1,    -1,    -1,    -1,  1033,    -1,    -1,  1036,
      -1,    -1,    -1,    -1,    -1,    -1,  1033,    -1,  1160,  1036,
    1162,  1163,    -1,  1104,    -1,  1106,    -1,    -1,  1104,    -1,
    1106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1104,
      -1,  1106,    -1,    -1,    -1,    -1,  1104,  1189,    -1,    -1,
      -1,    -1,    -1,  1195,  1033,  1197,    -1,  1036,    -1,    -1,
      -1,  1104,    -1,  1106,    -1,    -1,    -1,    -1,  1033,  1211,
      -1,  1036,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1231,
      -1,    -1,   512,    -1,    -1,   515,   516,   517,    -1,    -1,
      -1,    -1,    -1,    -1,   524,   525,   526,    -1,   528,   529,
      -1,    -1,  1254,    -1,  1256,   535,   536,  1259,    -1,    -1,
      -1,    -1,    -1,   543,   544,   545,   546,    -1,    -1,    -1,
      -1,   551,    -1,    -1,   554,    -1,    -1,   557,  1280,  1281,
      -1,    -1,    -1,   563,   564,   565,   566,    -1,   568,    -1,
     570,    -1,    -1,  1295,    -1,   575,   576,    -1,   578,    -1,
      -1,   581,    -1,    -1,    -1,   585,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   593,  1316,    -1,    -1,    -1,    -1,   599,
     600,    -1,    -1,   603,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   611,   612,    -1,   534,    -1,    -1,    -1,    -1,   539,
     540,   541,   542,   543,   544,   545,   626,   627,    -1,    -1,
      -1,    -1,   552,    -1,    -1,    -1,    -1,   557,    -1,    -1,
      -1,    -1,    -1,    -1,   564,   565,   566,    -1,    -1,    -1,
      -1,    -1,   652,   573,    -1,   575,   576,    -1,   578,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   589,
     590,    -1,   592,   593,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   681,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   623,    -1,    -1,   626,   627,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,     4,     5,     6,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,   734,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    -1,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    70,    -1,    -1,    -1,    74,    75,    -1,
      -1,    -1,    79,    -1,    81,    82,    83,    84,    -1,    86,
      -1,    88,    89,    90,    -1,    -1,    93,    94,    95,    96,
      97,    -1,    99,   100,   101,   102,    -1,    -1,    -1,   106,
     107,   108,   109,   110,   111,   112,   113,    -1,    -1,   829,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
      -1,   128,   129,   130,   131,   132,    -1,    -1,   135,   136,
     137,   138,   139,   140,   141,    -1,    -1,   144,   145,   146,
     147,   148,   149,   150,   151,   152,    -1,   154,   155,   156,
     157,   158,   159,   160,   161,   162,    -1,    -1,   165,   166,
     167,   168,   169,   170,   171,   172,   173,    -1,    -1,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,    -1,   191,   192,   193,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    -1,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    -1,    -1,    -1,    74,    75,
      -1,    -1,    -1,    79,    -1,    -1,    82,    83,    84,    -1,
      86,    -1,    88,    89,    90,    -1,    -1,    93,    94,    95,
      96,    97,    -1,    99,   100,   101,   102,    -1,    -1,    -1,
     106,   107,   108,   109,   110,   111,   112,   113,    -1,    -1,
      -1,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,    -1,   128,   129,   130,   131,   132,    -1,    -1,   135,
     136,   137,   138,   139,   140,   141,    -1,    -1,   144,   145,
     146,   147,   148,   149,   150,   151,   152,    -1,   154,   155,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   165,
     166,   167,   168,   169,   170,   171,   172,   173,    -1,    -1,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,    -1,   191,   192,   193,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    -1,    -1,    -1,    74,
      75,    -1,    -1,    -1,    -1,    -1,    -1,    82,    83,    84,
      -1,    86,    -1,    88,    89,    90,    -1,    -1,    93,    94,
      95,    96,    97,    -1,    99,   100,   101,   102,    -1,    -1,
      -1,   106,   107,   108,   109,   110,   111,   112,   113,    -1,
      -1,    -1,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,    -1,   128,   129,   130,   131,   132,    -1,    -1,
     135,   136,   137,   138,   139,   140,   141,    -1,    -1,   144,
     145,   146,   147,   148,   149,   150,   151,   152,    -1,   154,
     155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     165,   166,   167,   168,   169,   170,   171,   172,   173,    -1,
      -1,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,    -1,   191,   192,   193,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    -1,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    -1,    -1,    -1,
      74,    75,    -1,    -1,    -1,    79,    -1,    81,    82,    83,
      84,    -1,    86,    -1,    88,    89,    90,    -1,    -1,    93,
      94,    95,    96,    97,    -1,    99,   100,   101,   102,    -1,
      -1,    -1,   106,   107,   108,   109,   110,   111,   112,   113,
      -1,    -1,    -1,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,    -1,   128,   129,   130,   131,   132,    -1,
      -1,   135,   136,   137,   138,   139,   140,   141,    -1,    -1,
     144,   145,   146,   147,   148,   149,   150,   151,   152,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,    -1,
      -1,   165,   166,   167,   168,   169,   170,   171,   172,   173,
      -1,    -1,   176,   177,   178,   179,   180,   181,   182,   183,
     184,   185,   186,   187,   188,   189,    -1,   191,   192,     3,
       4,     5,     6,     7,     8,     9,    -1,    11,    12,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    47,    48,    49,    50,    -1,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    -1,    -1,    -1,
      74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    82,    83,
      84,    -1,    86,    -1,    88,    89,    90,    -1,    -1,    93,
      94,    95,    -1,    97,    -1,    99,   100,   101,   102,    -1,
      -1,    -1,   106,   107,   108,   109,   110,   111,   112,   113,
      -1,    -1,    -1,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,    -1,   128,   129,   130,   131,   132,    -1,
      -1,   135,   136,   137,   138,   139,   140,   141,    -1,    -1,
     144,   145,   146,   147,   148,   149,   150,   151,   152,    -1,
     154,   155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   165,   166,   167,   168,   169,   170,   171,   172,   173,
      -1,    -1,   176,   177,   178,   179,   180,   181,   182,   183,
     184,   185,   186,   187,   188,   189,    10,   191,    -1,    13,
      14,    15,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    81,    -1,    -1,
      -1,    10,    -1,    -1,    13,    14,    15,    16,    17,    18,
      19,    20,    96,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    71,    72,    73,
      -1,    -1,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   103,
     104,   105,    81,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     114,   115,   116,    -1,    -1,    -1,    -1,    96,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    10,   192,   193,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   208,   209,   210,   211,    81,    -1,
      -1,    -1,    10,   192,   193,    13,    14,    15,    16,    17,
      18,    19,    20,    96,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,
      78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    81,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   103,   104,   105,    96,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   114,   115,   116,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    10,   192,
     193,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,   163,    -1,    -1,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    80,    -1,    81,
      -1,    -1,    -1,    -1,   192,   193,    -1,    -1,    91,    92,
     208,   209,   210,   211,    96,    98,    -1,    -1,    -1,    -1,
     103,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   115,   116,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,   134,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,
     143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     163,   164,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     192,    -1,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,   103,   104,   105,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   114,   115,   116,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   133,   134,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   142,   143,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   163,   164,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,   103,   104,
     105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,
     115,   116,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   133,   134,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,   143,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   163,   164,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    80,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,   103,   104,   105,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   114,   115,   116,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   133,   134,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   142,   143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   163,   164,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,   103,   104,   105,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,   115,   116,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   133,   134,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   142,   143,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   163,   164,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
     103,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   115,   116,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,   134,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,
     143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     163,   164,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,   103,   104,   105,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   114,   115,   116,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   133,   134,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   142,   143,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   163,   164,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,   103,   104,
     105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,
     115,   116,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   133,   134,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,   143,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   163,   164,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    80,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,   103,   104,   105,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   114,   115,   116,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   133,   134,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   142,   143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   163,   164,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,   103,   104,   105,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,   115,   116,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   133,   134,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   142,   143,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   163,   164,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
     103,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   115,   116,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,   134,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,
     143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     163,   164,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,   103,   104,   105,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   114,   115,   116,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   133,   134,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   142,   143,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   163,   164,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,   103,   104,
     105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,
     115,   116,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   133,   134,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,   143,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   163,   164,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,   103,   104,   105,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   114,   115,   116,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   133,   134,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   142,   143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   163,   164,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,   103,   104,   105,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,   115,   116,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   133,   134,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   142,   143,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   164,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
     103,   104,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,   115,   116,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,   134,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,
     143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     153,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     163,   164,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   175,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   195,    51,    52,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,    -1,    71,    72,    73,    -1,    -1,    76,    77,
      78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,
      98,    -1,    -1,    -1,    -1,   103,   104,   105,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   114,   115,   116,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   133,   134,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   142,   143,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   153,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   163,   164,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   175,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,    -1,    -1,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,    71,    72,    73,
      -1,    -1,    76,    77,    78,    -1,    80,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,
      -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,   103,
     104,   105,    -1,    -1,   515,   516,   517,    -1,    -1,    -1,
     114,   115,   116,   524,   525,   526,    -1,   528,   529,    -1,
      -1,    -1,    -1,    -1,   535,   536,    -1,    -1,    -1,   133,
     134,    -1,    -1,    -1,    -1,   546,    -1,    -1,   142,   143,
     551,    -1,    -1,   554,    -1,    -1,    -1,    -1,    -1,   153,
      -1,    -1,   563,    -1,    -1,    -1,    -1,   568,    -1,   570,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     581,   175,    -1,    -1,   585,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   599,   600,
      -1,   195,   603,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     611,   612,   516,   517,   208,   209,   210,   211,    -1,    -1,
     524,   525,   526,    -1,   528,   529,    -1,    -1,    -1,    -1,
      -1,   535,   536,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   546,    -1,    -1,    -1,    -1,   551,    -1,    -1,
     554,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   563,
      -1,    -1,    -1,    -1,   568,    -1,   570,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   581,    -1,    -1,
      -1,   585,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   599,   600,    -1,    -1,   603,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   611,   612
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   215,   216,   217,   218,   220,   163,   221,   164,   243,
     164,   432,   164,   427,     0,   164,   222,   244,   433,   428,
     156,   157,   158,   159,   160,   161,   162,   224,   225,   226,
     227,   229,   230,   231,   232,    80,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    81,    87,    96,   127,   130,   174,   190,   192,   245,
     246,   255,   258,   259,   261,   262,   263,   264,   269,   271,
     273,   314,    81,    96,   192,   193,   239,   272,   273,   434,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    74,    75,    79,    81,    82,    83,    84,    86,    88,
      89,    90,    93,    94,    95,    97,    99,   100,   101,   102,
     106,   107,   108,   109,   110,   111,   112,   113,   117,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   128,   129,
     130,   131,   132,   135,   136,   137,   138,   139,   140,   141,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   188,
     189,   191,   193,   262,   270,   271,   274,   314,   315,   430,
     431,   460,   164,    71,    72,    73,    76,    77,    78,   103,
     104,   105,   114,   115,   116,   208,   209,   210,   211,   228,
     291,   292,   293,   294,   243,   164,   164,   228,   164,   223,
      81,    51,    52,    91,    92,    98,   133,   134,   142,   143,
     153,   163,   164,   175,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   212,   213,   214,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   453,   454,   455,   457,   163,   164,   296,   298,
     302,   303,   306,   307,   310,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   366,   367,   368,   369,   370,   371,   372,
     375,   376,   377,   387,   388,   389,   390,   391,   392,   393,
     394,   395,   396,   397,   398,   399,   400,   401,   403,   404,
     406,   407,   408,   411,   412,   413,   414,   415,   416,   417,
     418,   419,   420,   421,   422,   423,   424,   442,   443,   444,
     445,   446,   447,   448,   449,   450,   451,   452,   461,   462,
     463,   464,   465,   466,   467,   468,   469,   472,   473,   474,
     475,   476,   477,   478,   479,   480,   481,   223,   275,   285,
     163,   164,   247,   296,    51,    52,    71,    72,    73,    76,
      77,    78,   103,   104,   105,   114,   115,   116,   164,   208,
     209,   210,   211,   237,   275,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,   288,   289,   290,   303,   307,
     435,   436,   437,   438,   439,   435,    71,    72,    76,    77,
     103,   104,   114,   115,   164,   426,   429,    81,   233,    42,
      15,   222,   456,   458,   297,     3,     4,     5,     6,     7,
       8,     9,    11,    12,    46,    47,    48,    49,    50,    53,
      54,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    74,    75,    82,    83,
      84,    86,    88,    89,    90,    93,    94,    95,    97,    99,
     100,   101,   102,   106,   107,   108,   109,   110,   111,   112,
     113,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   128,   129,   130,   131,   132,   135,   136,   137,   138,
     139,   140,   141,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   154,   155,   165,   166,   167,   168,   169,   170,
     171,   172,   173,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,   186,   187,   188,   189,   191,   311,    10,
     265,   260,   248,    79,    96,   152,   239,   316,   440,   441,
     120,    81,    96,   234,   238,   239,   228,   275,    80,   453,
      81,   459,   460,    80,   298,   163,   296,   299,   301,   302,
     308,   309,   310,   309,   309,   307,   163,   307,   163,   163,
     304,   298,   309,   309,   309,   304,   309,   309,   304,   163,
     163,   163,   223,   309,   309,   163,   163,   223,   223,   223,
     223,   164,   223,   296,   300,   302,   308,   223,   300,   308,
     223,   300,   308,   309,   163,   304,   163,   163,   309,   223,
     298,   309,   304,   304,   223,   300,   308,   304,   163,   304,
     305,   163,   163,   163,   309,   223,   300,   308,   223,   300,
     308,   223,   300,   308,   163,   309,   163,   309,   304,   304,
     223,    91,    92,    98,   133,   134,   142,   143,   153,   175,
     223,   300,   308,   223,   300,   308,   163,   223,   300,   308,
     163,   304,   309,   163,   307,   163,   309,   223,   410,   410,
     410,   223,   223,   163,   223,   223,   300,   308,   304,   163,
     163,   304,   163,   309,   309,   163,   304,   305,   163,   309,
     163,   298,   298,   163,   163,   163,   163,   309,   309,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   223,
     163,   298,   223,   300,   308,   223,   300,   308,    81,   262,
     271,   312,   313,   314,   295,    20,   266,   243,    81,    85,
     123,   129,   188,   249,   250,   254,   256,   257,   243,   163,
     228,   436,   436,    81,   441,   133,   175,   425,   164,   235,
     236,   237,   240,   302,   235,    81,    37,   453,   298,    81,
      81,    81,    81,   298,    81,   298,   298,    81,    81,    81,
      81,    81,    81,    81,    81,    81,   297,   297,   453,    25,
      81,    81,   298,   298,    19,   382,    18,    17,    17,    17,
      81,    81,    17,    81,    81,    17,    81,    81,    81,   298,
      81,   298,   298,    81,    13,   365,    81,    81,    81,    81,
      17,    81,    81,    81,   298,    81,    81,   298,   298,   298,
      81,    17,    81,    81,    17,    81,    81,    17,    81,    81,
     453,    81,   298,    81,    81,    81,    14,   405,    81,    81,
      81,    81,    81,    81,    81,    81,    81,    17,    81,    81,
      17,    81,    81,   298,    17,    81,    81,   298,    81,    81,
     298,    81,   298,    81,    25,    81,    81,    81,    22,    22,
     298,   405,    17,    81,    81,    81,   298,   298,    81,   298,
      81,    81,   298,    81,    81,   298,    81,   298,    81,    81,
     298,   298,   298,   298,    81,    81,    81,    81,    81,    81,
      81,    81,    81,    81,    81,    81,   405,   298,    81,    17,
      81,    81,    17,    81,    81,   298,   295,    30,   267,    80,
     453,   163,   164,   283,   163,   228,   251,   253,   275,    81,
     228,    81,    81,   238,   241,   242,   316,   293,    80,    80,
      80,   298,    80,    80,    80,   298,   298,   298,   298,    24,
     378,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     275,    16,   298,   298,   298,   298,   298,   298,   298,   298,
      80,   298,   298,    25,   298,   298,   298,   298,   298,    80,
     298,   298,   298,   298,   298,    25,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,    25,   298,   298,
     298,   275,    40,   268,   228,   248,   252,   228,   236,    81,
     242,   236,    81,    81,    81,    80,    81,    81,    81,    34,
     470,    80,    80,   298,    27,    31,   381,   383,    23,   373,
      26,   385,   373,    43,   374,   374,   374,    80,    80,    80,
     298,   374,   298,   298,   402,   402,    80,   374,   374,   374,
      81,    80,   298,   374,   374,    80,   374,   297,    81,    80,
      36,   409,    25,    25,    80,   298,   374,   297,   297,   297,
     298,    80,    80,   298,   298,   298,    80,   298,    80,   374,
     374,   275,    81,   228,   249,    80,   253,    80,   298,    35,
     471,    81,    81,   298,   298,    32,   379,    28,   384,   298,
     374,   295,   374,   374,   298,    81,    81,    81,    81,    81,
      81,    25,    81,    80,   298,   298,    80,    80,    81,    81,
      81,    81,    81,    81,    81,    81,    81,    81,    80,    81,
     298,    38,   298,   298,    81,    81,    81,    80,    80,    80,
      81,    81,    80,    80,    80,    81,    81,    81,    81,    81,
      80,    81,    81,   298,    44,   298,    33,   386,   298,    29,
     470,    81,   471,    81,    81,    81,   298,    81,    80,    81,
      81,    81,    81,    81,    81,    81,    81,    81,    81,   298,
      39,    39,    81,    81,    81,    81,    81,    81,    81,    81,
      81,    81,    81,   298,   298,    41,   380,   298,   471,    81,
      81,    81,    81,    81,   298,   298,    81,   298,   374,   381,
      81,    81,    81,    81,    81,    81,    45,   379,    81,    81,
      81,   298,   386,    81,   380,    81,   374,    81,    81
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   219,   220,   220,   220,   220,   221,   222,   222,   223,
     224,   224,   224,   224,   224,   224,   224,   225,   226,   227,
     228,   228,   228,   228,   229,   230,   231,   232,   233,   233,
     234,   234,   235,   236,   236,   236,   237,   237,   237,   237,
     237,   237,   237,   237,   237,   237,   237,   237,   237,   237,
     237,   237,   237,   237,   237,   237,   237,   237,   237,   237,
     237,   237,   237,   237,   237,   237,   237,   237,   237,   238,
     239,   239,   239,   240,   241,   241,   242,   242,   243,   244,
     244,   245,   245,   245,   245,   245,   245,   246,   247,   247,
     248,   248,   249,   249,   249,   249,   250,   251,   252,   252,
     253,   253,   254,   254,   255,   256,   256,   257,   258,   259,
     259,   259,   260,   260,   261,   261,   261,   262,   263,   264,
     265,   265,   266,   266,   267,   267,   268,   269,   269,   270,
     270,   270,   270,   270,   270,   270,   271,   272,   273,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   289,   290,   291,
     291,   291,   291,   292,   292,   292,   292,   293,   293,   293,
     293,   294,   294,   294,   294,   295,   295,   296,   296,   296,
     296,   296,   296,   296,   296,   296,   296,   296,   296,   296,
     296,   296,   296,   296,   296,   296,   296,   296,   297,   297,
     298,   298,   298,   298,   299,   299,   300,   300,   301,   301,
     302,   302,   303,   303,   303,   303,   303,   303,   303,   303,
     303,   303,   303,   304,   305,   306,   306,   307,   308,   309,
     309,   310,   311,   311,   312,   313,   313,   313,   314,   315,
     316,   317,   317,   317,   317,   317,   317,   317,   317,   317,
     317,   317,   317,   317,   317,   317,   317,   317,   317,   317,
     317,   317,   317,   318,   318,   318,   318,   318,   318,   318,
     318,   318,   319,   319,   319,   319,   319,   319,   319,   319,
     319,   319,   319,   319,   319,   319,   319,   320,   321,   322,
     323,   324,   325,   326,   327,   328,   329,   330,   331,   332,
     333,   334,   335,   336,   337,   338,   339,   340,   341,   342,
     343,   344,   345,   346,   347,   348,   349,   350,   351,   352,
     353,   354,   355,   356,   357,   357,   357,   358,   359,   360,
     361,   361,   361,   361,   361,   361,   361,   361,   362,   363,
     364,   365,   365,   366,   367,   368,   369,   369,   369,   370,
     371,   371,   371,   371,   371,   371,   371,   371,   371,   371,
     371,   371,   371,   371,   371,   371,   371,   371,   371,   371,
     371,   371,   372,   373,   373,   374,   374,   375,   376,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   378,   378,   379,   379,   380,   380,
     381,   381,   382,   382,   383,   383,   384,   384,   385,   385,
     386,   386,   387,   387,   388,   389,   389,   389,   390,   390,
     390,   391,   391,   391,   392,   392,   392,   393,   393,   393,
     394,   394,   394,   395,   395,   395,   396,   396,   396,   397,
     397,   397,   398,   398,   398,   399,   399,   399,   400,   400,
     400,   401,   401,   401,   402,   402,   402,   403,   404,   405,
     405,   406,   407,   408,   409,   409,   410,   411,   412,   413,
     414,   415,   416,   417,   418,   419,   420,   421,   422,   423,
     424,   425,   425,   426,   427,   428,   428,   429,   429,   429,
     429,   429,   429,   429,   429,   430,   430,   431,   431,   432,
     433,   433,   434,   434,   435,   436,   436,   436,   436,   436,
     437,   438,   438,   439,   440,   440,   441,   441,   442,   442,
     442,   442,   442,   442,   442,   443,   444,   445,   446,   447,
     448,   449,   450,   450,   451,   452,   453,   453,   454,   454,
     455,   456,   456,   457,   458,   458,   459,   460,   460,   460,
     460,   460,   460,   461,   461,   461,   461,   461,   461,   461,
     462,   463,   464,   465,   466,   467,   468,   469,   469,   469,
     469,   469,   469,   469,   469,   469,   469,   470,   470,   471,
     471,   472,   473,   474,   475,   476,   477,   478,   479,   480,
     481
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
       1,     1,     1,     1,     1,     1,     1,     1,     0,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     5,     4,     4,     3,     3,     1,
       1,     3,     0,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     7,     4,     4,     4,     7,     4,     7,     8,     7,
       7,     7,     7,     7,     4,     7,     7,     4,     7,     7,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     1,     1,     1,     4,     4,     6,
       1,     1,     1,     1,     1,     1,     1,     1,     4,     4,
       6,     0,     2,    10,     4,     4,     9,     4,     4,     4,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     6,     0,     2,     0,     2,    11,    10,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     2,     0,     2,     0,     2,
       0,     2,     0,     2,     0,     2,     0,     2,     0,     2,
       0,     2,    14,    16,     9,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     0,     1,     2,     8,     8,     0,
       2,     8,     8,     8,     0,     2,     7,     4,     4,     4,
      11,    11,     7,     4,     4,     7,     8,     8,     8,     4,
       4,     1,     1,     4,     3,     0,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     2,     2,     3,
       0,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       4,     4,     7,     3,     1,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     6,     6,     4,     8,     8,
       4,     8,     1,     1,     6,     6,     1,     1,     1,     1,
       3,     0,     2,     3,     0,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       4,     4,     4,     4,     4,     4,     4,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     0,     2,     0,
       2,    11,     4,     4,     4,     4,     4,     4,     4,     4,
       4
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
  "COSINE_DISTANCE", "COSINE_DISTANCE_SPARSE_VEC", "DATE_FROM_PARTS",
  "DATE_FROM_STRING", "DATE_TO_PARTS", "DATE_TO_STRING", "DAY_OF_MONTH",
  "DAY_OF_WEEK", "DAY_OF_YEAR", "\"-1 (decimal)\"", "\"1 (decimal)\"",
  "\"zero (decimal)\"", "DEGREES_TO_RADIANS", "DIVIDE", "\"-1 (double)\"",
  "\"1 (double)\"", "\"zero (double)\"", "\"elemMatch operator\"",
  "\"end of array\"", "\"end of object\"", "EQ", "EUCLIDEAN_DISTANCE",
  "EUCLIDEAN_DISTANCE_SPARSE_VEC", "EXISTS", "EXPONENT", "EXPR", "FILTER",
  "FIRST", "FLOOR", "\"geoNearDistance\"", "\"geoNearPoint\"", "GT", "GTE",
  "HOUR", "ID", "IN_", "\"indexKey\"", "INDEX_OF_ARRAY", "INDEX_OF_BYTES",
  "INDEX_OF_CP", "INNERPRODUCT_DISTANCE", "\"-1 (int)\"", "\"1 (int)\"",
  "\"zero (int)\"", "IS_ARRAY", "ISO_DAY_OF_WEEK", "ISO_WEEK",
  "ISO_WEEK_YEAR", "LITERAL", "LN", "LOG", "LOGTEN", "\"-1 (long)\"",
  "\"1 (long)\"", "\"zero (long)\"", "LT", "LTE", "LTRIM", "META",
  "MILLISECOND", "MINUTE", "MOD", "MONTH", "MULTIPLY", "NE", "NOR",
  "NORMALIZE_VECTOR", "NOT", "OR", "POW", "RADIANS_TO_DEGREES",
  "\"randVal\"", "\"recordId\"", "REGEX_FIND", "REGEX_FIND_ALL",
  "REGEX_MATCH", "REPLACE_ALL", "REPLACE_ONE", "ROUND", "RTRIM",
  "\"searchHighlights\"", "\"searchScore\"", "SECOND", "\"setDifference\"",
  "\"setEquals\"", "\"setIntersection\"", "\"setIsSubset\"",
  "\"setUnion\"", "SIN", "SINH", "\"slice\"", "\"sortKey\"", "SPLIT",
  "SQRT", "STAGE_INHIBIT_OPTIMIZATION", "STAGE_LIMIT", "STAGE_MATCH",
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
  "cosineDistance", "cosineDistanceSparseVec", "innerProductDistance",
  "euclideanDistance", "euclideanDistanceSparseVec", "normalizeVector",
  "pow", "round", "sqrt", "subtract", "trunc", "sin", "cos", "tan", "sinh",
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
       0,   423,   423,   426,   429,   432,   439,   445,   446,   454,
     457,   457,   457,   457,   457,   457,   457,   460,   470,   476,
     486,   486,   486,   486,   490,   495,   500,   506,   525,   528,
     535,   538,   544,   558,   559,   560,   564,   565,   566,   567,
     568,   569,   570,   571,   572,   573,   574,   575,   578,   581,
     584,   587,   590,   593,   596,   599,   602,   605,   608,   611,
     614,   617,   620,   623,   626,   629,   630,   631,   632,   637,
     646,   657,   658,   673,   680,   684,   692,   695,   701,   707,
     710,   717,   718,   721,   722,   723,   724,   727,   736,   737,
     743,   746,   754,   754,   754,   754,   758,   764,   770,   771,
     778,   778,   782,   791,   801,   807,   812,   821,   831,   839,
     840,   841,   844,   847,   854,   854,   854,   857,   863,   869,
     888,   891,   896,   899,   904,   907,   912,   918,   919,   925,
     928,   931,   934,   937,   940,   943,   949,   955,   971,   974,
     977,   980,   983,   986,   989,   992,   995,   998,  1001,  1004,
    1007,  1010,  1013,  1016,  1019,  1022,  1025,  1028,  1031,  1034,
    1037,  1040,  1043,  1046,  1049,  1052,  1055,  1058,  1061,  1064,
    1067,  1075,  1078,  1081,  1084,  1087,  1090,  1093,  1096,  1099,
    1102,  1105,  1108,  1111,  1114,  1117,  1120,  1123,  1126,  1129,
    1132,  1135,  1138,  1141,  1144,  1147,  1150,  1153,  1156,  1159,
    1162,  1165,  1168,  1171,  1174,  1177,  1180,  1183,  1186,  1189,
    1192,  1195,  1198,  1201,  1204,  1207,  1210,  1213,  1216,  1219,
    1222,  1225,  1228,  1231,  1234,  1237,  1240,  1243,  1246,  1249,
    1252,  1255,  1258,  1261,  1264,  1267,  1270,  1273,  1276,  1279,
    1282,  1285,  1288,  1291,  1294,  1297,  1300,  1303,  1306,  1309,
    1312,  1315,  1318,  1321,  1324,  1327,  1330,  1333,  1336,  1339,
    1342,  1345,  1348,  1351,  1354,  1357,  1360,  1363,  1366,  1369,
    1372,  1375,  1378,  1381,  1384,  1387,  1390,  1393,  1396,  1399,
    1402,  1405,  1408,  1411,  1418,  1423,  1426,  1429,  1432,  1435,
    1438,  1441,  1444,  1447,  1453,  1467,  1481,  1487,  1493,  1499,
    1505,  1511,  1517,  1523,  1529,  1535,  1541,  1547,  1553,  1559,
    1562,  1565,  1568,  1574,  1577,  1580,  1583,  1589,  1592,  1595,
    1598,  1604,  1607,  1610,  1613,  1619,  1622,  1628,  1629,  1630,
    1631,  1632,  1633,  1634,  1635,  1636,  1637,  1638,  1639,  1640,
    1641,  1642,  1643,  1644,  1645,  1646,  1647,  1648,  1655,  1656,
    1663,  1663,  1663,  1663,  1667,  1667,  1671,  1671,  1675,  1675,
    1679,  1679,  1683,  1683,  1683,  1683,  1683,  1683,  1683,  1684,
    1684,  1684,  1684,  1689,  1696,  1702,  1706,  1715,  1722,  1727,
    1727,  1732,  1738,  1741,  1748,  1755,  1755,  1755,  1759,  1765,
    1771,  1777,  1777,  1777,  1777,  1777,  1777,  1777,  1777,  1777,
    1777,  1777,  1777,  1777,  1778,  1778,  1778,  1778,  1778,  1778,
    1778,  1778,  1778,  1782,  1785,  1788,  1791,  1794,  1797,  1800,
    1803,  1806,  1811,  1811,  1811,  1811,  1811,  1811,  1811,  1811,
    1811,  1811,  1811,  1811,  1811,  1812,  1812,  1816,  1823,  1829,
    1834,  1839,  1845,  1850,  1855,  1860,  1866,  1871,  1877,  1886,
    1892,  1898,  1904,  1910,  1916,  1921,  1927,  1933,  1938,  1944,
    1950,  1955,  1960,  1965,  1970,  1975,  1980,  1985,  1990,  1995,
    2000,  2005,  2010,  2015,  2021,  2021,  2021,  2025,  2032,  2039,
    2046,  2046,  2046,  2046,  2046,  2046,  2046,  2046,  2050,  2057,
    2063,  2070,  2073,  2079,  2086,  2092,  2099,  2104,  2108,  2115,
    2121,  2121,  2121,  2121,  2121,  2121,  2121,  2122,  2122,  2122,
    2122,  2122,  2122,  2122,  2122,  2123,  2123,  2123,  2123,  2123,
    2123,  2123,  2127,  2134,  2137,  2143,  2146,  2153,  2162,  2171,
    2171,  2171,  2171,  2171,  2171,  2171,  2171,  2171,  2172,  2172,
    2172,  2172,  2172,  2172,  2176,  2179,  2185,  2188,  2194,  2197,
    2203,  2206,  2212,  2215,  2221,  2224,  2230,  2233,  2239,  2242,
    2248,  2251,  2257,  2263,  2272,  2280,  2283,  2287,  2293,  2297,
    2301,  2307,  2311,  2315,  2321,  2325,  2329,  2335,  2339,  2343,
    2349,  2353,  2357,  2363,  2367,  2371,  2377,  2381,  2385,  2391,
    2395,  2399,  2405,  2409,  2413,  2419,  2423,  2427,  2433,  2437,
    2441,  2447,  2451,  2455,  2461,  2464,  2467,  2473,  2484,  2495,
    2498,  2504,  2512,  2520,  2528,  2531,  2536,  2545,  2551,  2557,
    2563,  2573,  2583,  2590,  2597,  2604,  2612,  2620,  2628,  2636,
    2642,  2648,  2651,  2657,  2663,  2668,  2671,  2678,  2681,  2684,
    2687,  2690,  2693,  2696,  2699,  2704,  2706,  2716,  2718,  2724,
    2743,  2746,  2753,  2756,  2762,  2776,  2777,  2778,  2779,  2780,
    2784,  2790,  2793,  2801,  2808,  2812,  2820,  2823,  2829,  2829,
    2829,  2829,  2829,  2829,  2830,  2834,  2840,  2846,  2853,  2864,
    2875,  2882,  2893,  2893,  2897,  2904,  2911,  2911,  2915,  2915,
    2919,  2925,  2926,  2933,  2939,  2942,  2949,  2956,  2957,  2958,
    2959,  2960,  2961,  2964,  2964,  2964,  2964,  2964,  2964,  2964,
    2966,  2971,  2976,  2981,  2986,  2991,  2996,  3002,  3003,  3004,
    3005,  3006,  3007,  3008,  3009,  3010,  3011,  3016,  3019,  3026,
    3029,  3035,  3045,  3050,  3055,  3060,  3065,  3070,  3075,  3080,
    3085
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
#line 10408 "/opt/dds/src/mongo/db/cst/parser_gen.cpp"

#line 3089 "/opt/dds/src/mongo/db/cst/grammar.yy"

