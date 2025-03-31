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
#line 82 "grammar.yy"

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

#line 73 "parser_gen.cpp"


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

#line 57 "grammar.yy"
namespace mongo {
#line 166 "parser_gen.cpp"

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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_innerProductDistanceSparseVec: // innerProductDistanceSparseVec
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
      case symbol_kind::S_normalizeVector: // normalizeVector
      case symbol_kind::S_normalizeSparseVector: // normalizeSparseVector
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
      case symbol_kind::S_innerProductDistanceSparseVec: // innerProductDistanceSparseVec
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
      case symbol_kind::S_normalizeVector: // normalizeVector
      case symbol_kind::S_normalizeSparseVector: // normalizeSparseVector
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
      case symbol_kind::S_innerProductDistanceSparseVec: // innerProductDistanceSparseVec
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
      case symbol_kind::S_normalizeVector: // normalizeVector
      case symbol_kind::S_normalizeSparseVector: // normalizeSparseVector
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
      case symbol_kind::S_innerProductDistanceSparseVec: // innerProductDistanceSparseVec
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
      case symbol_kind::S_normalizeVector: // normalizeVector
      case symbol_kind::S_normalizeSparseVector: // normalizeSparseVector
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
      case symbol_kind::S_cosineDistanceSparseVec: // cosineDistanceSparseVec
      case symbol_kind::S_innerProductDistance: // innerProductDistance
      case symbol_kind::S_innerProductDistanceSparseVec: // innerProductDistanceSparseVec
      case symbol_kind::S_euclideanDistance: // euclideanDistance
      case symbol_kind::S_euclideanDistanceSparseVec: // euclideanDistanceSparseVec
      case symbol_kind::S_normalizeVector: // normalizeVector
      case symbol_kind::S_normalizeSparseVector: // normalizeSparseVector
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
#line 429 "grammar.yy"
                            {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2333 "parser_gen.cpp"
    break;

  case 3: // start: START_MATCH matchExpression
#line 432 "grammar.yy"
                                  {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2341 "parser_gen.cpp"
    break;

  case 4: // start: START_PROJECT findProject
#line 435 "grammar.yy"
                                {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2349 "parser_gen.cpp"
    break;

  case 5: // start: START_SORT sortSpecs
#line 438 "grammar.yy"
                           {
        *cst = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 2357 "parser_gen.cpp"
    break;

  case 6: // pipeline: "array" stageList "end of array"
#line 445 "grammar.yy"
                                    {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2365 "parser_gen.cpp"
    break;

  case 7: // stageList: %empty
#line 451 "grammar.yy"
           { }
#line 2371 "parser_gen.cpp"
    break;

  case 8: // stageList: "object" stage "end of object" stageList
#line 452 "grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}};
    }
#line 2379 "parser_gen.cpp"
    break;

  case 9: // START_ORDERED_OBJECT: "object"
#line 460 "grammar.yy"
                                   { lexer.sortObjTokens(); }
#line 2385 "parser_gen.cpp"
    break;

  case 10: // stage: inhibitOptimization
#line 463 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2391 "parser_gen.cpp"
    break;

  case 11: // stage: unionWith
#line 463 "grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2397 "parser_gen.cpp"
    break;

  case 12: // stage: skip
#line 463 "grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2403 "parser_gen.cpp"
    break;

  case 13: // stage: limit
#line 463 "grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2409 "parser_gen.cpp"
    break;

  case 14: // stage: matchStage
#line 463 "grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2415 "parser_gen.cpp"
    break;

  case 15: // stage: project
#line 463 "grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2421 "parser_gen.cpp"
    break;

  case 16: // stage: sample
#line 463 "grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2427 "parser_gen.cpp"
    break;

  case 17: // sample: STAGE_SAMPLE "object" "size argument" num "end of object"
#line 466 "grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::sample,
                CNode{CNode::ObjectChildren{
                    {KeyFieldname::sizeArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                }}
            }}};
    }
#line 2439 "parser_gen.cpp"
    break;

  case 18: // inhibitOptimization: STAGE_INHIBIT_OPTIMIZATION "object" "end of object"
#line 476 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::inhibitOptimization, CNode::noopLeaf()}}};
    }
#line 2447 "parser_gen.cpp"
    break;

  case 19: // unionWith: STAGE_UNION_WITH START_ORDERED_OBJECT "coll argument" string "pipeline argument" double "end of object"
#line 482 "grammar.yy"
                                                                                         {
    auto pipeline = YY_MOVE (yystack_[1].value.as < CNode > ());
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::unionWith,
        CNode{CNode::ObjectChildren{
            {KeyFieldname::collArg, YY_MOVE (yystack_[3].value.as < CNode > ())},
            {KeyFieldname::pipelineArg, std::move(pipeline)}
     }}}}};
}
#line 2460 "parser_gen.cpp"
    break;

  case 20: // num: int
#line 492 "grammar.yy"
   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2466 "parser_gen.cpp"
    break;

  case 21: // num: long
#line 492 "grammar.yy"
         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2472 "parser_gen.cpp"
    break;

  case 22: // num: double
#line 492 "grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2478 "parser_gen.cpp"
    break;

  case 23: // num: decimal
#line 492 "grammar.yy"
                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2484 "parser_gen.cpp"
    break;

  case 24: // skip: STAGE_SKIP num
#line 496 "grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::skip, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2492 "parser_gen.cpp"
    break;

  case 25: // limit: STAGE_LIMIT num
#line 501 "grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::limit, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
}
#line 2500 "parser_gen.cpp"
    break;

  case 26: // matchStage: STAGE_MATCH matchExpression
#line 506 "grammar.yy"
                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{std::pair{KeyFieldname::match, YY_MOVE (yystack_[0].value.as < CNode > ())}}};
    }
#line 2508 "parser_gen.cpp"
    break;

  case 27: // project: STAGE_PROJECT "object" aggregationProjectFields "end of object"
#line 512 "grammar.yy"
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
#line 2529 "parser_gen.cpp"
    break;

  case 28: // aggregationProjectFields: %empty
#line 531 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2537 "parser_gen.cpp"
    break;

  case 29: // aggregationProjectFields: aggregationProjectFields aggregationProjectField
#line 534 "grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2546 "parser_gen.cpp"
    break;

  case 30: // aggregationProjectField: ID topLevelAggregationProjection
#line 541 "grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2554 "parser_gen.cpp"
    break;

  case 31: // aggregationProjectField: aggregationProjectionFieldname topLevelAggregationProjection
#line 544 "grammar.yy"
                                                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2562 "parser_gen.cpp"
    break;

  case 32: // topLevelAggregationProjection: aggregationProjection
#line 550 "grammar.yy"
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
#line 2578 "parser_gen.cpp"
    break;

  case 33: // aggregationProjection: projectionCommon
#line 564 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2584 "parser_gen.cpp"
    break;

  case 34: // aggregationProjection: aggregationProjectionObject
#line 565 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2590 "parser_gen.cpp"
    break;

  case 35: // aggregationProjection: aggregationOperator
#line 566 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2596 "parser_gen.cpp"
    break;

  case 36: // projectionCommon: string
#line 570 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2602 "parser_gen.cpp"
    break;

  case 37: // projectionCommon: binary
#line 571 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2608 "parser_gen.cpp"
    break;

  case 38: // projectionCommon: undefined
#line 572 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2614 "parser_gen.cpp"
    break;

  case 39: // projectionCommon: objectId
#line 573 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2620 "parser_gen.cpp"
    break;

  case 40: // projectionCommon: date
#line 574 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2626 "parser_gen.cpp"
    break;

  case 41: // projectionCommon: null
#line 575 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2632 "parser_gen.cpp"
    break;

  case 42: // projectionCommon: regex
#line 576 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2638 "parser_gen.cpp"
    break;

  case 43: // projectionCommon: dbPointer
#line 577 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2644 "parser_gen.cpp"
    break;

  case 44: // projectionCommon: javascript
#line 578 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2650 "parser_gen.cpp"
    break;

  case 45: // projectionCommon: symbol
#line 579 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2656 "parser_gen.cpp"
    break;

  case 46: // projectionCommon: javascriptWScope
#line 580 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2662 "parser_gen.cpp"
    break;

  case 47: // projectionCommon: "1 (int)"
#line 581 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1}};
    }
#line 2670 "parser_gen.cpp"
    break;

  case 48: // projectionCommon: "-1 (int)"
#line 584 "grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1}};
    }
#line 2678 "parser_gen.cpp"
    break;

  case 49: // projectionCommon: "arbitrary integer"
#line 587 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 2686 "parser_gen.cpp"
    break;

  case 50: // projectionCommon: "zero (int)"
#line 590 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::intZeroKey};
    }
#line 2694 "parser_gen.cpp"
    break;

  case 51: // projectionCommon: "1 (long)"
#line 593 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1ll}};
    }
#line 2702 "parser_gen.cpp"
    break;

  case 52: // projectionCommon: "-1 (long)"
#line 596 "grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1ll}};
    }
#line 2710 "parser_gen.cpp"
    break;

  case 53: // projectionCommon: "arbitrary long"
#line 599 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 2718 "parser_gen.cpp"
    break;

  case 54: // projectionCommon: "zero (long)"
#line 602 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::longZeroKey};
    }
#line 2726 "parser_gen.cpp"
    break;

  case 55: // projectionCommon: "1 (double)"
#line 605 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{1.0}};
    }
#line 2734 "parser_gen.cpp"
    break;

  case 56: // projectionCommon: "-1 (double)"
#line 608 "grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{-1.0}};
    }
#line 2742 "parser_gen.cpp"
    break;

  case 57: // projectionCommon: "arbitrary double"
#line 611 "grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 2750 "parser_gen.cpp"
    break;

  case 58: // projectionCommon: "zero (double)"
#line 614 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleZeroKey};
    }
#line 2758 "parser_gen.cpp"
    break;

  case 59: // projectionCommon: "1 (decimal)"
#line 617 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{1.0}}};
    }
#line 2766 "parser_gen.cpp"
    break;

  case 60: // projectionCommon: "-1 (decimal)"
#line 620 "grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{Decimal128{-1.0}}};
    }
#line 2774 "parser_gen.cpp"
    break;

  case 61: // projectionCommon: "arbitrary decimal"
#line 623 "grammar.yy"
                    {
        yylhs.value.as < CNode > () = CNode{NonZeroKey{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 2782 "parser_gen.cpp"
    break;

  case 62: // projectionCommon: "zero (decimal)"
#line 626 "grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalZeroKey};
    }
#line 2790 "parser_gen.cpp"
    break;

  case 63: // projectionCommon: "true"
#line 629 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{KeyValue::trueKey};
    }
#line 2798 "parser_gen.cpp"
    break;

  case 64: // projectionCommon: "false"
#line 632 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::falseKey};
    }
#line 2806 "parser_gen.cpp"
    break;

  case 65: // projectionCommon: timestamp
#line 635 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2812 "parser_gen.cpp"
    break;

  case 66: // projectionCommon: minKey
#line 636 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2818 "parser_gen.cpp"
    break;

  case 67: // projectionCommon: maxKey
#line 637 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2824 "parser_gen.cpp"
    break;

  case 68: // projectionCommon: expressionArray
#line 638 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2830 "parser_gen.cpp"
    break;

  case 69: // aggregationProjectionFieldname: projectionFieldname
#line 643 "grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ());
        if (stdx::holds_alternative<PositionalProjectionPath>(stdx::get<FieldnamePath>(yylhs.value.as < CNode::Fieldname > ())))
            error(yystack_[0].location, "positional projection forbidden in $project aggregation pipeline stage");
    }
#line 2840 "parser_gen.cpp"
    break;

  case 70: // projectionFieldname: "fieldname"
#line 652 "grammar.yy"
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
#line 2856 "parser_gen.cpp"
    break;

  case 71: // projectionFieldname: argAsProjectionPath
#line 663 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 2862 "parser_gen.cpp"
    break;

  case 72: // projectionFieldname: "fieldname containing dotted path"
#line 664 "grammar.yy"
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
#line 2878 "parser_gen.cpp"
    break;

  case 73: // aggregationProjectionObject: "object" aggregationProjectionObjectFields "end of object"
#line 679 "grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2886 "parser_gen.cpp"
    break;

  case 74: // aggregationProjectionObjectFields: aggregationProjectionObjectField
#line 686 "grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2895 "parser_gen.cpp"
    break;

  case 75: // aggregationProjectionObjectFields: aggregationProjectionObjectFields aggregationProjectionObjectField
#line 690 "grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2904 "parser_gen.cpp"
    break;

  case 76: // aggregationProjectionObjectField: idAsProjectionPath aggregationProjection
#line 698 "grammar.yy"
                                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2912 "parser_gen.cpp"
    break;

  case 77: // aggregationProjectionObjectField: aggregationProjectionFieldname aggregationProjection
#line 701 "grammar.yy"
                                                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2920 "parser_gen.cpp"
    break;

  case 78: // matchExpression: "object" predicates "end of object"
#line 707 "grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 2928 "parser_gen.cpp"
    break;

  case 79: // predicates: %empty
#line 713 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 2936 "parser_gen.cpp"
    break;

  case 80: // predicates: predicates predicate
#line 716 "grammar.yy"
                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 2945 "parser_gen.cpp"
    break;

  case 81: // predicate: fieldPredicate
#line 723 "grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2951 "parser_gen.cpp"
    break;

  case 82: // predicate: commentExpr
#line 724 "grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2957 "parser_gen.cpp"
    break;

  case 83: // predicate: logicalExpr
#line 727 "grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2963 "parser_gen.cpp"
    break;

  case 84: // predicate: matchExpr
#line 728 "grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2969 "parser_gen.cpp"
    break;

  case 85: // predicate: matchText
#line 729 "grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2975 "parser_gen.cpp"
    break;

  case 86: // predicate: matchWhere
#line 730 "grammar.yy"
      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 2981 "parser_gen.cpp"
    break;

  case 87: // fieldPredicate: predFieldname predValue
#line 733 "grammar.yy"
                                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 2989 "parser_gen.cpp"
    break;

  case 88: // predValue: simpleValue
#line 742 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 2995 "parser_gen.cpp"
    break;

  case 89: // predValue: "object" compoundMatchExprs "end of object"
#line 743 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 3003 "parser_gen.cpp"
    break;

  case 90: // compoundMatchExprs: %empty
#line 749 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 3011 "parser_gen.cpp"
    break;

  case 91: // compoundMatchExprs: compoundMatchExprs operatorExpression
#line 752 "grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 3020 "parser_gen.cpp"
    break;

  case 92: // operatorExpression: notExpr
#line 760 "grammar.yy"
    { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3026 "parser_gen.cpp"
    break;

  case 93: // operatorExpression: existsExpr
#line 760 "grammar.yy"
              { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3032 "parser_gen.cpp"
    break;

  case 94: // operatorExpression: typeExpr
#line 760 "grammar.yy"
                           { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3038 "parser_gen.cpp"
    break;

  case 95: // operatorExpression: matchMod
#line 760 "grammar.yy"
                                      { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()); }
#line 3044 "parser_gen.cpp"
    break;

  case 96: // existsExpr: EXISTS value
#line 764 "grammar.yy"
                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::existsExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3052 "parser_gen.cpp"
    break;

  case 97: // typeArray: "array" typeValues "end of array"
#line 770 "grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 3060 "parser_gen.cpp"
    break;

  case 98: // typeValues: %empty
#line 776 "grammar.yy"
           { }
#line 3066 "parser_gen.cpp"
    break;

  case 99: // typeValues: typeValues typeValue
#line 777 "grammar.yy"
                               {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3075 "parser_gen.cpp"
    break;

  case 100: // typeValue: num
#line 784 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3081 "parser_gen.cpp"
    break;

  case 101: // typeValue: string
#line 784 "grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 3087 "parser_gen.cpp"
    break;

  case 102: // typeExpr: TYPE typeValue
#line 788 "grammar.yy"
                   {
        auto&& type = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(type); !status.isOK()) {
          // TODO SERVER-50498: error() on the offending literal rather than the TYPE token.
          // This will require removing the offending literal indicators in the error strings provided by the validation function.
          error(yystack_[1].location, status.reason());
        }
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(type)};
    }
#line 3101 "parser_gen.cpp"
    break;

  case 103: // typeExpr: TYPE typeArray
#line 797 "grammar.yy"
                     {
        auto&& types = YY_MOVE (yystack_[0].value.as < CNode > ());
        if (auto status = c_node_validation::validateTypeOperatorArgument(types); !status.isOK()) {
          error(yystack_[1].location, status.reason());
        }
       yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::type, std::move(types)};
    }
#line 3113 "parser_gen.cpp"
    break;

  case 104: // commentExpr: COMMENT value
#line 807 "grammar.yy"
                 {
      yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::commentExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
   }
#line 3121 "parser_gen.cpp"
    break;

  case 105: // notExpr: NOT regex
#line 813 "grammar.yy"
              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3129 "parser_gen.cpp"
    break;

  case 106: // notExpr: NOT "object" compoundMatchExprs operatorExpression "end of object"
#line 818 "grammar.yy"
                                                                        {
        auto&& exprs = YY_MOVE (yystack_[2].value.as < CNode > ());
        exprs.objectChildren().emplace_back(YY_MOVE (yystack_[1].value.as < std::pair<CNode::Fieldname, CNode> > ()));

        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::notExpr, std::move(exprs)};
    }
#line 3140 "parser_gen.cpp"
    break;

  case 107: // matchMod: MOD "array" num num "end of array"
#line 827 "grammar.yy"
                                                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::matchMod, CNode{CNode::ArrayChildren{
            YY_MOVE (yystack_[2].value.as < CNode > ()),
            YY_MOVE (yystack_[1].value.as < CNode > ()),
        }}};
    }
#line 3151 "parser_gen.cpp"
    break;

  case 108: // logicalExpr: logicalExprField "array" additionalExprs matchExpression "end of array"
#line 837 "grammar.yy"
                                                                                    {
        auto&& children = YY_MOVE (yystack_[2].value.as < CNode > ());
        children.arrayChildren().emplace_back(YY_MOVE (yystack_[1].value.as < CNode > ()));
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[4].value.as < CNode::Fieldname > ()), std::move(children)};
    }
#line 3161 "parser_gen.cpp"
    break;

  case 109: // logicalExprField: AND
#line 845 "grammar.yy"
        { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::andExpr; }
#line 3167 "parser_gen.cpp"
    break;

  case 110: // logicalExprField: OR
#line 846 "grammar.yy"
         { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::orExpr; }
#line 3173 "parser_gen.cpp"
    break;

  case 111: // logicalExprField: NOR
#line 847 "grammar.yy"
          { yylhs.value.as < CNode::Fieldname > () = KeyFieldname::norExpr; }
#line 3179 "parser_gen.cpp"
    break;

  case 112: // additionalExprs: %empty
#line 850 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{}};
    }
#line 3187 "parser_gen.cpp"
    break;

  case 113: // additionalExprs: additionalExprs matchExpression
#line 853 "grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().arrayChildren().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 3196 "parser_gen.cpp"
    break;

  case 114: // predFieldname: idAsUserFieldname
#line 860 "grammar.yy"
               { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3202 "parser_gen.cpp"
    break;

  case 115: // predFieldname: argAsUserFieldname
#line 860 "grammar.yy"
                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3208 "parser_gen.cpp"
    break;

  case 116: // predFieldname: invariableUserFieldname
#line 860 "grammar.yy"
                                                        { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 3214 "parser_gen.cpp"
    break;

  case 117: // invariableUserFieldname: "fieldname"
#line 863 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3222 "parser_gen.cpp"
    break;

  case 118: // matchExpr: EXPR expression
#line 869 "grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::expr, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 3230 "parser_gen.cpp"
    break;

  case 119: // matchText: TEXT START_ORDERED_OBJECT textArgCaseSensitive textArgDiacriticSensitive textArgLanguage textArgSearch "end of object"
#line 881 "grammar.yy"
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
#line 3246 "parser_gen.cpp"
    break;

  case 120: // textArgCaseSensitive: %empty
#line 894 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3254 "parser_gen.cpp"
    break;

  case 121: // textArgCaseSensitive: "$caseSensitive argument" bool
#line 897 "grammar.yy"
                                   {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3262 "parser_gen.cpp"
    break;

  case 122: // textArgDiacriticSensitive: %empty
#line 902 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3270 "parser_gen.cpp"
    break;

  case 123: // textArgDiacriticSensitive: "$diacriticSensitive argument" bool
#line 905 "grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3278 "parser_gen.cpp"
    break;

  case 124: // textArgLanguage: %empty
#line 910 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{KeyValue::absentKey};
    }
#line 3286 "parser_gen.cpp"
    break;

  case 125: // textArgLanguage: "$language argument" string
#line 913 "grammar.yy"
                               {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3294 "parser_gen.cpp"
    break;

  case 126: // textArgSearch: "$search argument" string
#line 918 "grammar.yy"
                           {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ());
    }
#line 3302 "parser_gen.cpp"
    break;

  case 127: // matchWhere: WHERE string
#line 924 "grammar.yy"
                 { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3308 "parser_gen.cpp"
    break;

  case 128: // matchWhere: WHERE javascript
#line 925 "grammar.yy"
                       { yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::where, YY_MOVE (yystack_[0].value.as < CNode > ())}; }
#line 3314 "parser_gen.cpp"
    break;

  case 129: // stageAsUserFieldname: STAGE_INHIBIT_OPTIMIZATION
#line 931 "grammar.yy"
                               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$_internalInhibitOptimization"};
    }
#line 3322 "parser_gen.cpp"
    break;

  case 130: // stageAsUserFieldname: STAGE_UNION_WITH
#line 934 "grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$unionWith"};
    }
#line 3330 "parser_gen.cpp"
    break;

  case 131: // stageAsUserFieldname: STAGE_SKIP
#line 937 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$skip"};
    }
#line 3338 "parser_gen.cpp"
    break;

  case 132: // stageAsUserFieldname: STAGE_LIMIT
#line 940 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$limit"};
    }
#line 3346 "parser_gen.cpp"
    break;

  case 133: // stageAsUserFieldname: STAGE_MATCH
#line 943 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$match"};
    }
#line 3354 "parser_gen.cpp"
    break;

  case 134: // stageAsUserFieldname: STAGE_PROJECT
#line 946 "grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$project"};
    }
#line 3362 "parser_gen.cpp"
    break;

  case 135: // stageAsUserFieldname: STAGE_SAMPLE
#line 949 "grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sample"};
    }
#line 3370 "parser_gen.cpp"
    break;

  case 136: // argAsUserFieldname: arg
#line 955 "grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{YY_MOVE (yystack_[0].value.as < std::string > ())};
    }
#line 3378 "parser_gen.cpp"
    break;

  case 137: // argAsProjectionPath: arg
#line 961 "grammar.yy"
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
#line 3393 "parser_gen.cpp"
    break;

  case 138: // arg: "coll argument"
#line 977 "grammar.yy"
             {
        yylhs.value.as < std::string > () = "coll";
    }
#line 3401 "parser_gen.cpp"
    break;

  case 139: // arg: "pipeline argument"
#line 980 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = "pipeline";
    }
#line 3409 "parser_gen.cpp"
    break;

  case 140: // arg: "size argument"
#line 983 "grammar.yy"
               {
        yylhs.value.as < std::string > () = "size";
    }
#line 3417 "parser_gen.cpp"
    break;

  case 141: // arg: "input argument"
#line 986 "grammar.yy"
                {
        yylhs.value.as < std::string > () = "input";
    }
#line 3425 "parser_gen.cpp"
    break;

  case 142: // arg: "to argument"
#line 989 "grammar.yy"
             {
        yylhs.value.as < std::string > () = "to";
    }
#line 3433 "parser_gen.cpp"
    break;

  case 143: // arg: "onError argument"
#line 992 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = "onError";
    }
#line 3441 "parser_gen.cpp"
    break;

  case 144: // arg: "onNull argument"
#line 995 "grammar.yy"
                  {
        yylhs.value.as < std::string > () = "onNull";
    }
#line 3449 "parser_gen.cpp"
    break;

  case 145: // arg: "dateString argument"
#line 998 "grammar.yy"
                      {
        yylhs.value.as < std::string > () = "dateString";
    }
#line 3457 "parser_gen.cpp"
    break;

  case 146: // arg: "format argument"
#line 1001 "grammar.yy"
                 {
        yylhs.value.as < std::string > () = "format";
    }
#line 3465 "parser_gen.cpp"
    break;

  case 147: // arg: "timezone argument"
#line 1004 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = "timezone";
    }
#line 3473 "parser_gen.cpp"
    break;

  case 148: // arg: "date argument"
#line 1007 "grammar.yy"
               {
        yylhs.value.as < std::string > () = "date";
    }
#line 3481 "parser_gen.cpp"
    break;

  case 149: // arg: "chars argument"
#line 1010 "grammar.yy"
                {
        yylhs.value.as < std::string > () = "chars";
    }
#line 3489 "parser_gen.cpp"
    break;

  case 150: // arg: "regex argument"
#line 1013 "grammar.yy"
                {
        yylhs.value.as < std::string > () = "regex";
    }
#line 3497 "parser_gen.cpp"
    break;

  case 151: // arg: "options argument"
#line 1016 "grammar.yy"
                  {
        yylhs.value.as < std::string > () = "options";
    }
#line 3505 "parser_gen.cpp"
    break;

  case 152: // arg: "find argument"
#line 1019 "grammar.yy"
               {
        yylhs.value.as < std::string > () = "find";
    }
#line 3513 "parser_gen.cpp"
    break;

  case 153: // arg: "replacement argument"
#line 1022 "grammar.yy"
                      {
        yylhs.value.as < std::string > () = "replacement";
    }
#line 3521 "parser_gen.cpp"
    break;

  case 154: // arg: "hour argument"
#line 1025 "grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"hour"};
    }
#line 3529 "parser_gen.cpp"
    break;

  case 155: // arg: "year argument"
#line 1028 "grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"year"};
    }
#line 3537 "parser_gen.cpp"
    break;

  case 156: // arg: "minute argument"
#line 1031 "grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"minute"};
    }
#line 3545 "parser_gen.cpp"
    break;

  case 157: // arg: "second argument"
#line 1034 "grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"second"};
    }
#line 3553 "parser_gen.cpp"
    break;

  case 158: // arg: "millisecond argument"
#line 1037 "grammar.yy"
                      {
        yylhs.value.as < std::string > () = UserFieldname{"millisecond"};
    }
#line 3561 "parser_gen.cpp"
    break;

  case 159: // arg: "day argument"
#line 1040 "grammar.yy"
              {
        yylhs.value.as < std::string > () = UserFieldname{"day"};
    }
#line 3569 "parser_gen.cpp"
    break;

  case 160: // arg: "ISO day of week argument"
#line 1043 "grammar.yy"
                          {
        yylhs.value.as < std::string > () = UserFieldname{"isoDayOfWeek"};
    }
#line 3577 "parser_gen.cpp"
    break;

  case 161: // arg: "ISO week argument"
#line 1046 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeek"};
    }
#line 3585 "parser_gen.cpp"
    break;

  case 162: // arg: "ISO week year argument"
#line 1049 "grammar.yy"
                        {
        yylhs.value.as < std::string > () = UserFieldname{"isoWeekYear"};
    }
#line 3593 "parser_gen.cpp"
    break;

  case 163: // arg: "ISO 8601 argument"
#line 1052 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"iso8601"};
    }
#line 3601 "parser_gen.cpp"
    break;

  case 164: // arg: "month argument"
#line 1055 "grammar.yy"
                {
        yylhs.value.as < std::string > () = UserFieldname{"month"};
    }
#line 3609 "parser_gen.cpp"
    break;

  case 165: // arg: "$search argument"
#line 1058 "grammar.yy"
                 {
        yylhs.value.as < std::string > () = UserFieldname{"$search"};
    }
#line 3617 "parser_gen.cpp"
    break;

  case 166: // arg: "$language argument"
#line 1061 "grammar.yy"
                   {
        yylhs.value.as < std::string > () = UserFieldname{"$language"};
    }
#line 3625 "parser_gen.cpp"
    break;

  case 167: // arg: "$caseSensitive argument"
#line 1064 "grammar.yy"
                         {
        yylhs.value.as < std::string > () = UserFieldname{"$caseSensitive"};
    }
#line 3633 "parser_gen.cpp"
    break;

  case 168: // arg: "$diacriticSensitive argument"
#line 1067 "grammar.yy"
                              {
        yylhs.value.as < std::string > () = UserFieldname{"$diacriticSensitive"};
    }
#line 3641 "parser_gen.cpp"
    break;

  case 169: // arg: "as argument"
#line 1070 "grammar.yy"
             {
        yylhs.value.as < std::string > () = UserFieldname{"as"};
    }
#line 3649 "parser_gen.cpp"
    break;

  case 170: // arg: "cond argument"
#line 1073 "grammar.yy"
               {
        yylhs.value.as < std::string > () = UserFieldname{"cond"};
    }
#line 3657 "parser_gen.cpp"
    break;

  case 171: // aggExprAsUserFieldname: ADD
#line 1081 "grammar.yy"
        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$add"};
    }
#line 3665 "parser_gen.cpp"
    break;

  case 172: // aggExprAsUserFieldname: ATAN2
#line 1084 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan2"};
    }
#line 3673 "parser_gen.cpp"
    break;

  case 173: // aggExprAsUserFieldname: AND
#line 1087 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$and"};
    }
#line 3681 "parser_gen.cpp"
    break;

  case 174: // aggExprAsUserFieldname: CONST_EXPR
#line 1090 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$const"};
    }
#line 3689 "parser_gen.cpp"
    break;

  case 175: // aggExprAsUserFieldname: LITERAL
#line 1093 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$literal"};
    }
#line 3697 "parser_gen.cpp"
    break;

  case 176: // aggExprAsUserFieldname: OR
#line 1096 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$or"};
    }
#line 3705 "parser_gen.cpp"
    break;

  case 177: // aggExprAsUserFieldname: NOT
#line 1099 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$not"};
    }
#line 3713 "parser_gen.cpp"
    break;

  case 178: // aggExprAsUserFieldname: CMP
#line 1102 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cmp"};
    }
#line 3721 "parser_gen.cpp"
    break;

  case 179: // aggExprAsUserFieldname: EQ
#line 1105 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$eq"};
    }
#line 3729 "parser_gen.cpp"
    break;

  case 180: // aggExprAsUserFieldname: GT
#line 1108 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gt"};
    }
#line 3737 "parser_gen.cpp"
    break;

  case 181: // aggExprAsUserFieldname: GTE
#line 1111 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$gte"};
    }
#line 3745 "parser_gen.cpp"
    break;

  case 182: // aggExprAsUserFieldname: LT
#line 1114 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lt"};
    }
#line 3753 "parser_gen.cpp"
    break;

  case 183: // aggExprAsUserFieldname: LTE
#line 1117 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$lte"};
    }
#line 3761 "parser_gen.cpp"
    break;

  case 184: // aggExprAsUserFieldname: NE
#line 1120 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ne"};
    }
#line 3769 "parser_gen.cpp"
    break;

  case 185: // aggExprAsUserFieldname: CONVERT
#line 1123 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$convert"};
    }
#line 3777 "parser_gen.cpp"
    break;

  case 186: // aggExprAsUserFieldname: TO_BOOL
#line 1126 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toBool"};
    }
#line 3785 "parser_gen.cpp"
    break;

  case 187: // aggExprAsUserFieldname: TO_DATE
#line 1129 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDate"};
    }
#line 3793 "parser_gen.cpp"
    break;

  case 188: // aggExprAsUserFieldname: TO_DECIMAL
#line 1132 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDecimal"};
    }
#line 3801 "parser_gen.cpp"
    break;

  case 189: // aggExprAsUserFieldname: TO_DOUBLE
#line 1135 "grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toDouble"};
    }
#line 3809 "parser_gen.cpp"
    break;

  case 190: // aggExprAsUserFieldname: TO_INT
#line 1138 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toInt"};
    }
#line 3817 "parser_gen.cpp"
    break;

  case 191: // aggExprAsUserFieldname: TO_LONG
#line 1141 "grammar.yy"
              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLong"};
      }
#line 3825 "parser_gen.cpp"
    break;

  case 192: // aggExprAsUserFieldname: TO_OBJECT_ID
#line 1144 "grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toObjectId"};
    }
#line 3833 "parser_gen.cpp"
    break;

  case 193: // aggExprAsUserFieldname: TO_STRING
#line 1147 "grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toString"};
    }
#line 3841 "parser_gen.cpp"
    break;

  case 194: // aggExprAsUserFieldname: TYPE
#line 1150 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$type"};
    }
#line 3849 "parser_gen.cpp"
    break;

  case 195: // aggExprAsUserFieldname: ABS
#line 1153 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$abs"};
    }
#line 3857 "parser_gen.cpp"
    break;

  case 196: // aggExprAsUserFieldname: CEIL
#line 1156 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ceil"};
    }
#line 3865 "parser_gen.cpp"
    break;

  case 197: // aggExprAsUserFieldname: DIVIDE
#line 1159 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$divide"};
    }
#line 3873 "parser_gen.cpp"
    break;

  case 198: // aggExprAsUserFieldname: EXPONENT
#line 1162 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$exp"};
    }
#line 3881 "parser_gen.cpp"
    break;

  case 199: // aggExprAsUserFieldname: FLOOR
#line 1165 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$floor"};
    }
#line 3889 "parser_gen.cpp"
    break;

  case 200: // aggExprAsUserFieldname: LN
#line 1168 "grammar.yy"
         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ln"};
    }
#line 3897 "parser_gen.cpp"
    break;

  case 201: // aggExprAsUserFieldname: LOG
#line 1171 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log"};
    }
#line 3905 "parser_gen.cpp"
    break;

  case 202: // aggExprAsUserFieldname: LOGTEN
#line 1174 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$log10"};
    }
#line 3913 "parser_gen.cpp"
    break;

  case 203: // aggExprAsUserFieldname: MOD
#line 1177 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$mod"};
    }
#line 3921 "parser_gen.cpp"
    break;

  case 204: // aggExprAsUserFieldname: MULTIPLY
#line 1180 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$multiply"};
    }
#line 3929 "parser_gen.cpp"
    break;

  case 205: // aggExprAsUserFieldname: POW
#line 1183 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$pow"};
    }
#line 3937 "parser_gen.cpp"
    break;

  case 206: // aggExprAsUserFieldname: ROUND
#line 1186 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$round"};
    }
#line 3945 "parser_gen.cpp"
    break;

  case 207: // aggExprAsUserFieldname: "slice"
#line 1189 "grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$slice"};
    }
#line 3953 "parser_gen.cpp"
    break;

  case 208: // aggExprAsUserFieldname: SQRT
#line 1192 "grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sqrt"};
    }
#line 3961 "parser_gen.cpp"
    break;

  case 209: // aggExprAsUserFieldname: SUBTRACT
#line 1195 "grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$subtract"};
    }
#line 3969 "parser_gen.cpp"
    break;

  case 210: // aggExprAsUserFieldname: TRUNC
#line 1198 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trunc"};
    }
#line 3977 "parser_gen.cpp"
    break;

  case 211: // aggExprAsUserFieldname: CONCAT
#line 1201 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concat"};
    }
#line 3985 "parser_gen.cpp"
    break;

  case 212: // aggExprAsUserFieldname: DATE_FROM_PARTS
#line 1204 "grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromParts"};
    }
#line 3993 "parser_gen.cpp"
    break;

  case 213: // aggExprAsUserFieldname: DATE_TO_PARTS
#line 1207 "grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToParts"};
    }
#line 4001 "parser_gen.cpp"
    break;

  case 214: // aggExprAsUserFieldname: DAY_OF_MONTH
#line 1210 "grammar.yy"
                   {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfMonth"};
    }
#line 4009 "parser_gen.cpp"
    break;

  case 215: // aggExprAsUserFieldname: DAY_OF_WEEK
#line 1213 "grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfWeek"};
    }
#line 4017 "parser_gen.cpp"
    break;

  case 216: // aggExprAsUserFieldname: DAY_OF_YEAR
#line 1216 "grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dayOfYear"};
    }
#line 4025 "parser_gen.cpp"
    break;

  case 217: // aggExprAsUserFieldname: HOUR
#line 1219 "grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$hour"};
    }
#line 4033 "parser_gen.cpp"
    break;

  case 218: // aggExprAsUserFieldname: ISO_DAY_OF_WEEK
#line 1222 "grammar.yy"
                      {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoDayOfWeek"};
    }
#line 4041 "parser_gen.cpp"
    break;

  case 219: // aggExprAsUserFieldname: ISO_WEEK
#line 1225 "grammar.yy"
               {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeek"};
    }
#line 4049 "parser_gen.cpp"
    break;

  case 220: // aggExprAsUserFieldname: ISO_WEEK_YEAR
#line 1228 "grammar.yy"
                    {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isoWeekYear"};
    }
#line 4057 "parser_gen.cpp"
    break;

  case 221: // aggExprAsUserFieldname: MILLISECOND
#line 1231 "grammar.yy"
                  {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$millisecond"};
    }
#line 4065 "parser_gen.cpp"
    break;

  case 222: // aggExprAsUserFieldname: MINUTE
#line 1234 "grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$minute"};
    }
#line 4073 "parser_gen.cpp"
    break;

  case 223: // aggExprAsUserFieldname: MONTH
#line 1237 "grammar.yy"
            {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$month"};
    }
#line 4081 "parser_gen.cpp"
    break;

  case 224: // aggExprAsUserFieldname: SECOND
#line 1240 "grammar.yy"
             {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$second"};
    }
#line 4089 "parser_gen.cpp"
    break;

  case 225: // aggExprAsUserFieldname: WEEK
#line 1243 "grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$week"};
    }
#line 4097 "parser_gen.cpp"
    break;

  case 226: // aggExprAsUserFieldname: YEAR
#line 1246 "grammar.yy"
           {
       yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$year"};
    }
#line 4105 "parser_gen.cpp"
    break;

  case 227: // aggExprAsUserFieldname: DATE_FROM_STRING
#line 1249 "grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateFromString"};
    }
#line 4113 "parser_gen.cpp"
    break;

  case 228: // aggExprAsUserFieldname: DATE_TO_STRING
#line 1252 "grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$dateToString"};
    }
#line 4121 "parser_gen.cpp"
    break;

  case 229: // aggExprAsUserFieldname: INDEX_OF_BYTES
#line 1255 "grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfBytes"};
    }
#line 4129 "parser_gen.cpp"
    break;

  case 230: // aggExprAsUserFieldname: INDEX_OF_CP
#line 1258 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfCP"};
    }
#line 4137 "parser_gen.cpp"
    break;

  case 231: // aggExprAsUserFieldname: LTRIM
#line 1261 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$ltrim"};
    }
#line 4145 "parser_gen.cpp"
    break;

  case 232: // aggExprAsUserFieldname: META
#line 1264 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$meta"};
    }
#line 4153 "parser_gen.cpp"
    break;

  case 233: // aggExprAsUserFieldname: REGEX_FIND
#line 1267 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFind"};
    }
#line 4161 "parser_gen.cpp"
    break;

  case 234: // aggExprAsUserFieldname: REGEX_FIND_ALL
#line 1270 "grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexFindAll"};
    }
#line 4169 "parser_gen.cpp"
    break;

  case 235: // aggExprAsUserFieldname: REGEX_MATCH
#line 1273 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$regexMatch"};
    }
#line 4177 "parser_gen.cpp"
    break;

  case 236: // aggExprAsUserFieldname: REPLACE_ONE
#line 1276 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceOne"};
    }
#line 4185 "parser_gen.cpp"
    break;

  case 237: // aggExprAsUserFieldname: REPLACE_ALL
#line 1279 "grammar.yy"
                  {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$replaceAll"};
    }
#line 4193 "parser_gen.cpp"
    break;

  case 238: // aggExprAsUserFieldname: RTRIM
#line 1282 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$rtrim"};
    }
#line 4201 "parser_gen.cpp"
    break;

  case 239: // aggExprAsUserFieldname: SPLIT
#line 1285 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$split"};
    }
#line 4209 "parser_gen.cpp"
    break;

  case 240: // aggExprAsUserFieldname: STR_LEN_BYTES
#line 1288 "grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenBytes"};
    }
#line 4217 "parser_gen.cpp"
    break;

  case 241: // aggExprAsUserFieldname: STR_LEN_CP
#line 1291 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strLenCP"};
    }
#line 4225 "parser_gen.cpp"
    break;

  case 242: // aggExprAsUserFieldname: STR_CASE_CMP
#line 1294 "grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$strcasecmp"};
    }
#line 4233 "parser_gen.cpp"
    break;

  case 243: // aggExprAsUserFieldname: SUBSTR
#line 1297 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substr"};
    }
#line 4241 "parser_gen.cpp"
    break;

  case 244: // aggExprAsUserFieldname: SUBSTR_BYTES
#line 1300 "grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrBytes"};
    }
#line 4249 "parser_gen.cpp"
    break;

  case 245: // aggExprAsUserFieldname: SUBSTR_CP
#line 1303 "grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$substrCP"};
    }
#line 4257 "parser_gen.cpp"
    break;

  case 246: // aggExprAsUserFieldname: TO_LOWER
#line 1306 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toLower"};
    }
#line 4265 "parser_gen.cpp"
    break;

  case 247: // aggExprAsUserFieldname: TRIM
#line 1309 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$trim"};
    }
#line 4273 "parser_gen.cpp"
    break;

  case 248: // aggExprAsUserFieldname: TO_UPPER
#line 1312 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$toUpper"};
    }
#line 4281 "parser_gen.cpp"
    break;

  case 249: // aggExprAsUserFieldname: "allElementsTrue"
#line 1315 "grammar.yy"
                        {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$allElementsTrue"};
    }
#line 4289 "parser_gen.cpp"
    break;

  case 250: // aggExprAsUserFieldname: "anyElementTrue"
#line 1318 "grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$anyElementTrue"};
    }
#line 4297 "parser_gen.cpp"
    break;

  case 251: // aggExprAsUserFieldname: "setDifference"
#line 1321 "grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setDifference"};
    }
#line 4305 "parser_gen.cpp"
    break;

  case 252: // aggExprAsUserFieldname: "setEquals"
#line 1324 "grammar.yy"
                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setEquals"};
    }
#line 4313 "parser_gen.cpp"
    break;

  case 253: // aggExprAsUserFieldname: "setIntersection"
#line 1327 "grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIntersection"};
    }
#line 4321 "parser_gen.cpp"
    break;

  case 254: // aggExprAsUserFieldname: "setIsSubset"
#line 1330 "grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setIsSubset"};
    }
#line 4329 "parser_gen.cpp"
    break;

  case 255: // aggExprAsUserFieldname: "setUnion"
#line 1333 "grammar.yy"
                {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$setUnion"};
    }
#line 4337 "parser_gen.cpp"
    break;

  case 256: // aggExprAsUserFieldname: SIN
#line 1336 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sin"};
    }
#line 4345 "parser_gen.cpp"
    break;

  case 257: // aggExprAsUserFieldname: COS
#line 1339 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cos"};
    }
#line 4353 "parser_gen.cpp"
    break;

  case 258: // aggExprAsUserFieldname: TAN
#line 1342 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tan"};
    }
#line 4361 "parser_gen.cpp"
    break;

  case 259: // aggExprAsUserFieldname: SINH
#line 1345 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$sinh"};
    }
#line 4369 "parser_gen.cpp"
    break;

  case 260: // aggExprAsUserFieldname: COSH
#line 1348 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosh"};
    }
#line 4377 "parser_gen.cpp"
    break;

  case 261: // aggExprAsUserFieldname: TANH
#line 1351 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$tanh"};
    }
#line 4385 "parser_gen.cpp"
    break;

  case 262: // aggExprAsUserFieldname: ASIN
#line 1354 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asin"};
    }
#line 4393 "parser_gen.cpp"
    break;

  case 263: // aggExprAsUserFieldname: ACOS
#line 1357 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acos"};
    }
#line 4401 "parser_gen.cpp"
    break;

  case 264: // aggExprAsUserFieldname: ATAN
#line 1360 "grammar.yy"
           {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atan"};
    }
#line 4409 "parser_gen.cpp"
    break;

  case 265: // aggExprAsUserFieldname: ASINH
#line 1363 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$asinh"};
    }
#line 4417 "parser_gen.cpp"
    break;

  case 266: // aggExprAsUserFieldname: ACOSH
#line 1366 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$acosh"};
    }
#line 4425 "parser_gen.cpp"
    break;

  case 267: // aggExprAsUserFieldname: ATANH
#line 1369 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$atanh"};
    }
#line 4433 "parser_gen.cpp"
    break;

  case 268: // aggExprAsUserFieldname: DEGREES_TO_RADIANS
#line 1372 "grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$degreesToRadians"};
    }
#line 4441 "parser_gen.cpp"
    break;

  case 269: // aggExprAsUserFieldname: RADIANS_TO_DEGREES
#line 1375 "grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$radiansToDegrees"};
    }
#line 4449 "parser_gen.cpp"
    break;

  case 270: // aggExprAsUserFieldname: ARRAY_ELEM_AT
#line 1378 "grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayElemAt"};
    }
#line 4457 "parser_gen.cpp"
    break;

  case 271: // aggExprAsUserFieldname: ARRAY_TO_OBJECT
#line 1381 "grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$arrayToObject"};
    }
#line 4465 "parser_gen.cpp"
    break;

  case 272: // aggExprAsUserFieldname: CONCAT_ARRAYS
#line 1384 "grammar.yy"
                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$concatArrays"};
    }
#line 4473 "parser_gen.cpp"
    break;

  case 273: // aggExprAsUserFieldname: FILTER
#line 1387 "grammar.yy"
             {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$filter"};
    }
#line 4481 "parser_gen.cpp"
    break;

  case 274: // aggExprAsUserFieldname: FIRST
#line 1390 "grammar.yy"
            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$first"};
    }
#line 4489 "parser_gen.cpp"
    break;

  case 275: // aggExprAsUserFieldname: IN_
#line 1393 "grammar.yy"
          {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$in"};
    }
#line 4497 "parser_gen.cpp"
    break;

  case 276: // aggExprAsUserFieldname: INDEX_OF_ARRAY
#line 1396 "grammar.yy"
                     {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$indexOfArray"};
    }
#line 4505 "parser_gen.cpp"
    break;

  case 277: // aggExprAsUserFieldname: IS_ARRAY
#line 1399 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$isArray"};
    }
#line 4513 "parser_gen.cpp"
    break;

  case 278: // aggExprAsUserFieldname: COSINE_DISTANCE
#line 1402 "grammar.yy"
                      {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistance"};
    }
#line 4521 "parser_gen.cpp"
    break;

  case 279: // aggExprAsUserFieldname: COSINE_DISTANCE_SPARSE_VEC
#line 1405 "grammar.yy"
                                 {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$cosineDistanceSparseVec"};
    }
#line 4529 "parser_gen.cpp"
    break;

  case 280: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE
#line 1408 "grammar.yy"
                            {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistance"};
    }
#line 4537 "parser_gen.cpp"
    break;

  case 281: // aggExprAsUserFieldname: INNERPRODUCT_DISTANCE_SPARSE_VEC
#line 1411 "grammar.yy"
                                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$innerProductDistanceSparseVec"};
    }
#line 4545 "parser_gen.cpp"
    break;

  case 282: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE
#line 1414 "grammar.yy"
                         {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistance"};
    }
#line 4553 "parser_gen.cpp"
    break;

  case 283: // aggExprAsUserFieldname: EUCLIDEAN_DISTANCE_SPARSE_VEC
#line 1417 "grammar.yy"
                                    {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$euclideanDistanceSparseVec"};
    }
#line 4561 "parser_gen.cpp"
    break;

  case 284: // aggExprAsUserFieldname: NORMALIZE_VECTOR
#line 1420 "grammar.yy"
                       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$normalizeVector"};
    }
#line 4569 "parser_gen.cpp"
    break;

  case 285: // aggExprAsUserFieldname: NORMALIZE_SPARSE_VECTOR
#line 1423 "grammar.yy"
                              {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$normalizeSparseVector"};
    }
#line 4577 "parser_gen.cpp"
    break;

  case 286: // string: "string"
#line 1430 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserString{YY_MOVE (yystack_[0].value.as < std::string > ())}};
    }
#line 4585 "parser_gen.cpp"
    break;

  case 287: // string: "geoNearDistance"
#line 1435 "grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearDistance"}};
    }
#line 4593 "parser_gen.cpp"
    break;

  case 288: // string: "geoNearPoint"
#line 1438 "grammar.yy"
                     {
        yylhs.value.as < CNode > () = CNode{UserString{"geoNearPoint"}};
    }
#line 4601 "parser_gen.cpp"
    break;

  case 289: // string: "indexKey"
#line 1441 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"indexKey"}};
    }
#line 4609 "parser_gen.cpp"
    break;

  case 290: // string: "randVal"
#line 1444 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"randVal"}};
    }
#line 4617 "parser_gen.cpp"
    break;

  case 291: // string: "recordId"
#line 1447 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserString{"recordId"}};
    }
#line 4625 "parser_gen.cpp"
    break;

  case 292: // string: "searchHighlights"
#line 1450 "grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserString{"searchHighlights"}};
    }
#line 4633 "parser_gen.cpp"
    break;

  case 293: // string: "searchScore"
#line 1453 "grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserString{"searchScore"}};
    }
#line 4641 "parser_gen.cpp"
    break;

  case 294: // string: "sortKey"
#line 1456 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserString{"sortKey"}};
    }
#line 4649 "parser_gen.cpp"
    break;

  case 295: // string: "textScore"
#line 1459 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserString{"textScore"}};
    }
#line 4657 "parser_gen.cpp"
    break;

  case 296: // aggregationFieldPath: "$-prefixed string"
#line 1465 "grammar.yy"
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
#line 4673 "parser_gen.cpp"
    break;

  case 297: // variable: "$$-prefixed string"
#line 1479 "grammar.yy"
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
#line 4689 "parser_gen.cpp"
    break;

  case 298: // binary: "BinData"
#line 1493 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserBinary{YY_MOVE (yystack_[0].value.as < BSONBinData > ())}};
    }
#line 4697 "parser_gen.cpp"
    break;

  case 299: // undefined: "undefined"
#line 1499 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserUndefined{}};
    }
#line 4705 "parser_gen.cpp"
    break;

  case 300: // objectId: "ObjectID"
#line 1505 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserObjectId{}};
    }
#line 4713 "parser_gen.cpp"
    break;

  case 301: // date: "Date"
#line 1511 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDate{YY_MOVE (yystack_[0].value.as < Date_t > ())}};
    }
#line 4721 "parser_gen.cpp"
    break;

  case 302: // null: "null"
#line 1517 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserNull{}};
    }
#line 4729 "parser_gen.cpp"
    break;

  case 303: // regex: "regex"
#line 1523 "grammar.yy"
          {
        yylhs.value.as < CNode > () = CNode{UserRegex{YY_MOVE (yystack_[0].value.as < BSONRegEx > ())}};
    }
#line 4737 "parser_gen.cpp"
    break;

  case 304: // dbPointer: "dbPointer"
#line 1529 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserDBPointer{YY_MOVE (yystack_[0].value.as < BSONDBRef > ())}};
    }
#line 4745 "parser_gen.cpp"
    break;

  case 305: // javascript: "Code"
#line 1535 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserJavascript{YY_MOVE (yystack_[0].value.as < BSONCode > ())}};
    }
#line 4753 "parser_gen.cpp"
    break;

  case 306: // symbol: "Symbol"
#line 1541 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode{UserSymbol{YY_MOVE (yystack_[0].value.as < BSONSymbol > ())}};
    }
#line 4761 "parser_gen.cpp"
    break;

  case 307: // javascriptWScope: "CodeWScope"
#line 1547 "grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserJavascriptWithScope{YY_MOVE (yystack_[0].value.as < BSONCodeWScope > ())}};
    }
#line 4769 "parser_gen.cpp"
    break;

  case 308: // timestamp: "Timestamp"
#line 1553 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserTimestamp{YY_MOVE (yystack_[0].value.as < Timestamp > ())}};
    }
#line 4777 "parser_gen.cpp"
    break;

  case 309: // minKey: "minKey"
#line 1559 "grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMinKey{YY_MOVE (yystack_[0].value.as < UserMinKey > ())}};
    }
#line 4785 "parser_gen.cpp"
    break;

  case 310: // maxKey: "maxKey"
#line 1565 "grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{UserMaxKey{YY_MOVE (yystack_[0].value.as < UserMaxKey > ())}};
    }
#line 4793 "parser_gen.cpp"
    break;

  case 311: // int: "arbitrary integer"
#line 1571 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{YY_MOVE (yystack_[0].value.as < int > ())}};
    }
#line 4801 "parser_gen.cpp"
    break;

  case 312: // int: "zero (int)"
#line 1574 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserInt{0}};
    }
#line 4809 "parser_gen.cpp"
    break;

  case 313: // int: "1 (int)"
#line 1577 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserInt{1}};
    }
#line 4817 "parser_gen.cpp"
    break;

  case 314: // int: "-1 (int)"
#line 1580 "grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{UserInt{-1}};
    }
#line 4825 "parser_gen.cpp"
    break;

  case 315: // long: "arbitrary long"
#line 1586 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{YY_MOVE (yystack_[0].value.as < long long > ())}};
    }
#line 4833 "parser_gen.cpp"
    break;

  case 316: // long: "zero (long)"
#line 1589 "grammar.yy"
                {
        yylhs.value.as < CNode > () = CNode{UserLong{0ll}};
    }
#line 4841 "parser_gen.cpp"
    break;

  case 317: // long: "1 (long)"
#line 1592 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{UserLong{1ll}};
    }
#line 4849 "parser_gen.cpp"
    break;

  case 318: // long: "-1 (long)"
#line 1595 "grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{UserLong{-1ll}};
    }
#line 4857 "parser_gen.cpp"
    break;

  case 319: // double: "arbitrary double"
#line 1601 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{YY_MOVE (yystack_[0].value.as < double > ())}};
    }
#line 4865 "parser_gen.cpp"
    break;

  case 320: // double: "zero (double)"
#line 1604 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDouble{0.0}};
    }
#line 4873 "parser_gen.cpp"
    break;

  case 321: // double: "1 (double)"
#line 1607 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserDouble{1.0}};
    }
#line 4881 "parser_gen.cpp"
    break;

  case 322: // double: "-1 (double)"
#line 1610 "grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{UserDouble{-1.0}};
    }
#line 4889 "parser_gen.cpp"
    break;

  case 323: // decimal: "arbitrary decimal"
#line 1616 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{YY_MOVE (yystack_[0].value.as < Decimal128 > ())}};
    }
#line 4897 "parser_gen.cpp"
    break;

  case 324: // decimal: "zero (decimal)"
#line 1619 "grammar.yy"
                   {
        yylhs.value.as < CNode > () = CNode{UserDecimal{0.0}};
    }
#line 4905 "parser_gen.cpp"
    break;

  case 325: // decimal: "1 (decimal)"
#line 1622 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{UserDecimal{1.0}};
    }
#line 4913 "parser_gen.cpp"
    break;

  case 326: // decimal: "-1 (decimal)"
#line 1625 "grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{UserDecimal{-1.0}};
    }
#line 4921 "parser_gen.cpp"
    break;

  case 327: // bool: "true"
#line 1631 "grammar.yy"
              {
        yylhs.value.as < CNode > () = CNode{UserBoolean{true}};
    }
#line 4929 "parser_gen.cpp"
    break;

  case 328: // bool: "false"
#line 1634 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{UserBoolean{false}};
    }
#line 4937 "parser_gen.cpp"
    break;

  case 329: // simpleValue: string
#line 1640 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4943 "parser_gen.cpp"
    break;

  case 330: // simpleValue: aggregationFieldPath
#line 1641 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4949 "parser_gen.cpp"
    break;

  case 331: // simpleValue: variable
#line 1642 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4955 "parser_gen.cpp"
    break;

  case 332: // simpleValue: binary
#line 1643 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4961 "parser_gen.cpp"
    break;

  case 333: // simpleValue: undefined
#line 1644 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4967 "parser_gen.cpp"
    break;

  case 334: // simpleValue: objectId
#line 1645 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4973 "parser_gen.cpp"
    break;

  case 335: // simpleValue: date
#line 1646 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4979 "parser_gen.cpp"
    break;

  case 336: // simpleValue: null
#line 1647 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4985 "parser_gen.cpp"
    break;

  case 337: // simpleValue: regex
#line 1648 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4991 "parser_gen.cpp"
    break;

  case 338: // simpleValue: dbPointer
#line 1649 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 4997 "parser_gen.cpp"
    break;

  case 339: // simpleValue: javascript
#line 1650 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5003 "parser_gen.cpp"
    break;

  case 340: // simpleValue: symbol
#line 1651 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5009 "parser_gen.cpp"
    break;

  case 341: // simpleValue: javascriptWScope
#line 1652 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5015 "parser_gen.cpp"
    break;

  case 342: // simpleValue: int
#line 1653 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5021 "parser_gen.cpp"
    break;

  case 343: // simpleValue: long
#line 1654 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5027 "parser_gen.cpp"
    break;

  case 344: // simpleValue: double
#line 1655 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5033 "parser_gen.cpp"
    break;

  case 345: // simpleValue: decimal
#line 1656 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5039 "parser_gen.cpp"
    break;

  case 346: // simpleValue: bool
#line 1657 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5045 "parser_gen.cpp"
    break;

  case 347: // simpleValue: timestamp
#line 1658 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5051 "parser_gen.cpp"
    break;

  case 348: // simpleValue: minKey
#line 1659 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5057 "parser_gen.cpp"
    break;

  case 349: // simpleValue: maxKey
#line 1660 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5063 "parser_gen.cpp"
    break;

  case 350: // expressions: %empty
#line 1667 "grammar.yy"
           { }
#line 5069 "parser_gen.cpp"
    break;

  case 351: // expressions: expressions expression
#line 1668 "grammar.yy"
                                            {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 5078 "parser_gen.cpp"
    break;

  case 352: // expression: simpleValue
#line 1675 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5084 "parser_gen.cpp"
    break;

  case 353: // expression: expressionObject
#line 1675 "grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5090 "parser_gen.cpp"
    break;

  case 354: // expression: expressionArray
#line 1675 "grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5096 "parser_gen.cpp"
    break;

  case 355: // expression: aggregationOperator
#line 1675 "grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5102 "parser_gen.cpp"
    break;

  case 356: // nonArrayExpression: simpleValue
#line 1679 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5108 "parser_gen.cpp"
    break;

  case 357: // nonArrayExpression: nonArrayCompoundExpression
#line 1679 "grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5114 "parser_gen.cpp"
    break;

  case 358: // nonArrayNonObjExpression: simpleValue
#line 1683 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5120 "parser_gen.cpp"
    break;

  case 359: // nonArrayNonObjExpression: aggregationOperator
#line 1683 "grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5126 "parser_gen.cpp"
    break;

  case 360: // nonArrayCompoundExpression: expressionObject
#line 1687 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5132 "parser_gen.cpp"
    break;

  case 361: // nonArrayCompoundExpression: aggregationOperator
#line 1687 "grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5138 "parser_gen.cpp"
    break;

  case 362: // aggregationOperator: aggregationOperatorWithoutSlice
#line 1691 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5144 "parser_gen.cpp"
    break;

  case 363: // aggregationOperator: slice
#line 1691 "grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5150 "parser_gen.cpp"
    break;

  case 364: // aggregationOperatorWithoutSlice: maths
#line 1695 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5156 "parser_gen.cpp"
    break;

  case 365: // aggregationOperatorWithoutSlice: boolExprs
#line 1695 "grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5162 "parser_gen.cpp"
    break;

  case 366: // aggregationOperatorWithoutSlice: literalEscapes
#line 1695 "grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5168 "parser_gen.cpp"
    break;

  case 367: // aggregationOperatorWithoutSlice: compExprs
#line 1695 "grammar.yy"
                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5174 "parser_gen.cpp"
    break;

  case 368: // aggregationOperatorWithoutSlice: typeExpression
#line 1695 "grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5180 "parser_gen.cpp"
    break;

  case 369: // aggregationOperatorWithoutSlice: stringExps
#line 1695 "grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5186 "parser_gen.cpp"
    break;

  case 370: // aggregationOperatorWithoutSlice: setExpression
#line 1695 "grammar.yy"
                                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5192 "parser_gen.cpp"
    break;

  case 371: // aggregationOperatorWithoutSlice: trig
#line 1696 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5198 "parser_gen.cpp"
    break;

  case 372: // aggregationOperatorWithoutSlice: meta
#line 1696 "grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5204 "parser_gen.cpp"
    break;

  case 373: // aggregationOperatorWithoutSlice: dateExps
#line 1696 "grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5210 "parser_gen.cpp"
    break;

  case 374: // aggregationOperatorWithoutSlice: arrayExps
#line 1696 "grammar.yy"
                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5216 "parser_gen.cpp"
    break;

  case 375: // exprFixedTwoArg: "array" expression expression "end of array"
#line 1701 "grammar.yy"
                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5224 "parser_gen.cpp"
    break;

  case 376: // exprFixedThreeArg: "array" expression expression expression "end of array"
#line 1708 "grammar.yy"
                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ()), YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5232 "parser_gen.cpp"
    break;

  case 377: // slice: "object" "slice" exprFixedTwoArg "end of object"
#line 1714 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5241 "parser_gen.cpp"
    break;

  case 378: // slice: "object" "slice" exprFixedThreeArg "end of object"
#line 1718 "grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5250 "parser_gen.cpp"
    break;

  case 379: // expressionArray: "array" expressions "end of array"
#line 1727 "grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 5258 "parser_gen.cpp"
    break;

  case 380: // expressionSingletonArray: "array" expression "end of array"
#line 1734 "grammar.yy"
                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ())}};
    }
#line 5266 "parser_gen.cpp"
    break;

  case 381: // singleArgExpression: nonArrayExpression
#line 1739 "grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5272 "parser_gen.cpp"
    break;

  case 382: // singleArgExpression: expressionSingletonArray
#line 1739 "grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5278 "parser_gen.cpp"
    break;

  case 383: // expressionObject: "object" expressionFields "end of object"
#line 1744 "grammar.yy"
                                             {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 5286 "parser_gen.cpp"
    break;

  case 384: // expressionFields: %empty
#line 1750 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 5294 "parser_gen.cpp"
    break;

  case 385: // expressionFields: expressionFields expressionField
#line 1753 "grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 5303 "parser_gen.cpp"
    break;

  case 386: // expressionField: expressionFieldname expression
#line 1760 "grammar.yy"
                                   {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 5311 "parser_gen.cpp"
    break;

  case 387: // expressionFieldname: invariableUserFieldname
#line 1767 "grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5317 "parser_gen.cpp"
    break;

  case 388: // expressionFieldname: argAsUserFieldname
#line 1767 "grammar.yy"
                              { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5323 "parser_gen.cpp"
    break;

  case 389: // expressionFieldname: idAsUserFieldname
#line 1767 "grammar.yy"
                                                   { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 5329 "parser_gen.cpp"
    break;

  case 390: // idAsUserFieldname: ID
#line 1771 "grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"_id"};
    }
#line 5337 "parser_gen.cpp"
    break;

  case 391: // elemMatchAsUserFieldname: "elemMatch operator"
#line 1777 "grammar.yy"
               {
        yylhs.value.as < CNode::Fieldname > () = UserFieldname{"$elemMatch"};
    }
#line 5345 "parser_gen.cpp"
    break;

  case 392: // idAsProjectionPath: ID
#line 1783 "grammar.yy"
       {
        yylhs.value.as < CNode::Fieldname > () = ProjectionPath{makeVector<std::string>("_id")};
    }
#line 5353 "parser_gen.cpp"
    break;

  case 393: // maths: add
#line 1789 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5359 "parser_gen.cpp"
    break;

  case 394: // maths: abs
#line 1789 "grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5365 "parser_gen.cpp"
    break;

  case 395: // maths: ceil
#line 1789 "grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5371 "parser_gen.cpp"
    break;

  case 396: // maths: divide
#line 1789 "grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5377 "parser_gen.cpp"
    break;

  case 397: // maths: exponent
#line 1789 "grammar.yy"
                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5383 "parser_gen.cpp"
    break;

  case 398: // maths: floor
#line 1789 "grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5389 "parser_gen.cpp"
    break;

  case 399: // maths: ln
#line 1789 "grammar.yy"
                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5395 "parser_gen.cpp"
    break;

  case 400: // maths: log
#line 1789 "grammar.yy"
                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5401 "parser_gen.cpp"
    break;

  case 401: // maths: logten
#line 1789 "grammar.yy"
                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5407 "parser_gen.cpp"
    break;

  case 402: // maths: mod
#line 1789 "grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5413 "parser_gen.cpp"
    break;

  case 403: // maths: multiply
#line 1789 "grammar.yy"
                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5419 "parser_gen.cpp"
    break;

  case 404: // maths: pow
#line 1789 "grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5425 "parser_gen.cpp"
    break;

  case 405: // maths: round
#line 1789 "grammar.yy"
                                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5431 "parser_gen.cpp"
    break;

  case 406: // maths: sqrt
#line 1790 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5437 "parser_gen.cpp"
    break;

  case 407: // maths: subtract
#line 1790 "grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5443 "parser_gen.cpp"
    break;

  case 408: // maths: trunc
#line 1790 "grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5449 "parser_gen.cpp"
    break;

  case 409: // maths: cosineDistance
#line 1791 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5455 "parser_gen.cpp"
    break;

  case 410: // maths: cosineDistanceSparseVec
#line 1791 "grammar.yy"
                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5461 "parser_gen.cpp"
    break;

  case 411: // maths: innerProductDistance
#line 1792 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5467 "parser_gen.cpp"
    break;

  case 412: // maths: innerProductDistanceSparseVec
#line 1792 "grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5473 "parser_gen.cpp"
    break;

  case 413: // maths: euclideanDistance
#line 1793 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5479 "parser_gen.cpp"
    break;

  case 414: // maths: euclideanDistanceSparseVec
#line 1793 "grammar.yy"
                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5485 "parser_gen.cpp"
    break;

  case 415: // maths: normalizeVector
#line 1794 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5491 "parser_gen.cpp"
    break;

  case 416: // maths: normalizeSparseVector
#line 1794 "grammar.yy"
                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5497 "parser_gen.cpp"
    break;

  case 417: // meta: "object" META "geoNearDistance" "end of object"
#line 1798 "grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearDistance}}}};
    }
#line 5505 "parser_gen.cpp"
    break;

  case 418: // meta: "object" META "geoNearPoint" "end of object"
#line 1801 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::geoNearPoint}}}};
    }
#line 5513 "parser_gen.cpp"
    break;

  case 419: // meta: "object" META "indexKey" "end of object"
#line 1804 "grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::indexKey}}}};
    }
#line 5521 "parser_gen.cpp"
    break;

  case 420: // meta: "object" META "randVal" "end of object"
#line 1807 "grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::randVal}}}};
    }
#line 5529 "parser_gen.cpp"
    break;

  case 421: // meta: "object" META "recordId" "end of object"
#line 1810 "grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::recordId}}}};
    }
#line 5537 "parser_gen.cpp"
    break;

  case 422: // meta: "object" META "searchHighlights" "end of object"
#line 1813 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchHighlights}}}};
    }
#line 5545 "parser_gen.cpp"
    break;

  case 423: // meta: "object" META "searchScore" "end of object"
#line 1816 "grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::searchScore}}}};
    }
#line 5553 "parser_gen.cpp"
    break;

  case 424: // meta: "object" META "sortKey" "end of object"
#line 1819 "grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::sortKey}}}};
    }
#line 5561 "parser_gen.cpp"
    break;

  case 425: // meta: "object" META "textScore" "end of object"
#line 1822 "grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, CNode{KeyValue::textScore}}}};
    }
#line 5569 "parser_gen.cpp"
    break;

  case 426: // trig: sin
#line 1827 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5575 "parser_gen.cpp"
    break;

  case 427: // trig: cos
#line 1827 "grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5581 "parser_gen.cpp"
    break;

  case 428: // trig: tan
#line 1827 "grammar.yy"
                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5587 "parser_gen.cpp"
    break;

  case 429: // trig: sinh
#line 1827 "grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5593 "parser_gen.cpp"
    break;

  case 430: // trig: cosh
#line 1827 "grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5599 "parser_gen.cpp"
    break;

  case 431: // trig: tanh
#line 1827 "grammar.yy"
                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5605 "parser_gen.cpp"
    break;

  case 432: // trig: asin
#line 1827 "grammar.yy"
                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5611 "parser_gen.cpp"
    break;

  case 433: // trig: acos
#line 1827 "grammar.yy"
                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5617 "parser_gen.cpp"
    break;

  case 434: // trig: atan
#line 1827 "grammar.yy"
                                                         { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5623 "parser_gen.cpp"
    break;

  case 435: // trig: atan2
#line 1827 "grammar.yy"
                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5629 "parser_gen.cpp"
    break;

  case 436: // trig: asinh
#line 1827 "grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5635 "parser_gen.cpp"
    break;

  case 437: // trig: acosh
#line 1827 "grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5641 "parser_gen.cpp"
    break;

  case 438: // trig: atanh
#line 1827 "grammar.yy"
                                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5647 "parser_gen.cpp"
    break;

  case 439: // trig: degreesToRadians
#line 1828 "grammar.yy"
  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5653 "parser_gen.cpp"
    break;

  case 440: // trig: radiansToDegrees
#line 1828 "grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5659 "parser_gen.cpp"
    break;

  case 441: // add: "object" ADD expressionArray "end of object"
#line 1832 "grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::add,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5668 "parser_gen.cpp"
    break;

  case 442: // atan2: "object" ATAN2 exprFixedTwoArg "end of object"
#line 1839 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan2,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5677 "parser_gen.cpp"
    break;

  case 443: // abs: "object" ABS singleArgExpression "end of object"
#line 1845 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::abs, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5685 "parser_gen.cpp"
    break;

  case 444: // ceil: "object" CEIL singleArgExpression "end of object"
#line 1850 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ceil, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5693 "parser_gen.cpp"
    break;

  case 445: // divide: "object" DIVIDE "array" expression expression "end of array" "end of object"
#line 1855 "grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::divide,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5702 "parser_gen.cpp"
    break;

  case 446: // exponent: "object" EXPONENT singleArgExpression "end of object"
#line 1861 "grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::exponent, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5710 "parser_gen.cpp"
    break;

  case 447: // floor: "object" FLOOR singleArgExpression "end of object"
#line 1866 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::floor, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5718 "parser_gen.cpp"
    break;

  case 448: // ln: "object" LN singleArgExpression "end of object"
#line 1871 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ln, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
 }
#line 5726 "parser_gen.cpp"
    break;

  case 449: // log: "object" LOG "array" expression expression "end of array" "end of object"
#line 1876 "grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::log,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5735 "parser_gen.cpp"
    break;

  case 450: // logten: "object" LOGTEN singleArgExpression "end of object"
#line 1882 "grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::logten, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
     }
#line 5743 "parser_gen.cpp"
    break;

  case 451: // mod: "object" MOD "array" expression expression "end of array" "end of object"
#line 1887 "grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::mod,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5752 "parser_gen.cpp"
    break;

  case 452: // multiply: "object" MULTIPLY "array" expression expression expressions "end of array" "end of object"
#line 1893 "grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::multiply,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 5764 "parser_gen.cpp"
    break;

  case 453: // cosineDistance: "object" COSINE_DISTANCE "array" expression expression "end of array" "end of object"
#line 1902 "grammar.yy"
                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5773 "parser_gen.cpp"
    break;

  case 454: // cosineDistanceSparseVec: "object" COSINE_DISTANCE_SPARSE_VEC "array" expression expression "end of array" "end of object"
#line 1908 "grammar.yy"
                                                                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosineDistanceSparseVec,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5782 "parser_gen.cpp"
    break;

  case 455: // innerProductDistance: "object" INNERPRODUCT_DISTANCE "array" expression expression "end of array" "end of object"
#line 1914 "grammar.yy"
                                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5791 "parser_gen.cpp"
    break;

  case 456: // innerProductDistanceSparseVec: "object" INNERPRODUCT_DISTANCE_SPARSE_VEC "array" expression expression "end of array" "end of object"
#line 1920 "grammar.yy"
                                                                                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::innerProductDistanceSparseVec,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5800 "parser_gen.cpp"
    break;

  case 457: // euclideanDistance: "object" EUCLIDEAN_DISTANCE "array" expression expression "end of array" "end of object"
#line 1926 "grammar.yy"
                                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistance,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5809 "parser_gen.cpp"
    break;

  case 458: // euclideanDistanceSparseVec: "object" EUCLIDEAN_DISTANCE_SPARSE_VEC "array" expression expression "end of array" "end of object"
#line 1932 "grammar.yy"
                                                                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::euclideanDistanceSparseVec,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5818 "parser_gen.cpp"
    break;

  case 459: // normalizeVector: "object" NORMALIZE_VECTOR singleArgExpression "end of object"
#line 1938 "grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::normalizeVector, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5826 "parser_gen.cpp"
    break;

  case 460: // normalizeSparseVector: "object" NORMALIZE_SPARSE_VECTOR singleArgExpression "end of object"
#line 1943 "grammar.yy"
                                                                        {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::normalizeSparseVector, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5834 "parser_gen.cpp"
    break;

  case 461: // pow: "object" POW "array" expression expression "end of array" "end of object"
#line 1948 "grammar.yy"
                                                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::pow,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
  }
#line 5843 "parser_gen.cpp"
    break;

  case 462: // round: "object" ROUND "array" expression expression "end of array" "end of object"
#line 1954 "grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::round,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 5852 "parser_gen.cpp"
    break;

  case 463: // sqrt: "object" SQRT singleArgExpression "end of object"
#line 1960 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sqrt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
   }
#line 5860 "parser_gen.cpp"
    break;

  case 464: // subtract: "object" SUBTRACT "array" expression expression "end of array" "end of object"
#line 1965 "grammar.yy"
                                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::subtract,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
       }
#line 5869 "parser_gen.cpp"
    break;

  case 465: // trunc: "object" TRUNC "array" expression expression "end of array" "end of object"
#line 1971 "grammar.yy"
                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trunc,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
     }
#line 5878 "parser_gen.cpp"
    break;

  case 466: // sin: "object" SIN singleArgExpression "end of object"
#line 1977 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5886 "parser_gen.cpp"
    break;

  case 467: // cos: "object" COS singleArgExpression "end of object"
#line 1982 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5894 "parser_gen.cpp"
    break;

  case 468: // tan: "object" TAN singleArgExpression "end of object"
#line 1987 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5902 "parser_gen.cpp"
    break;

  case 469: // sinh: "object" SINH singleArgExpression "end of object"
#line 1992 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::sinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5910 "parser_gen.cpp"
    break;

  case 470: // cosh: "object" COSH singleArgExpression "end of object"
#line 1997 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5918 "parser_gen.cpp"
    break;

  case 471: // tanh: "object" TANH singleArgExpression "end of object"
#line 2002 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::tanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5926 "parser_gen.cpp"
    break;

  case 472: // asin: "object" ASIN singleArgExpression "end of object"
#line 2007 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asin, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5934 "parser_gen.cpp"
    break;

  case 473: // acos: "object" ACOS singleArgExpression "end of object"
#line 2012 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acos, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5942 "parser_gen.cpp"
    break;

  case 474: // atan: "object" ATAN singleArgExpression "end of object"
#line 2017 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atan, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5950 "parser_gen.cpp"
    break;

  case 475: // asinh: "object" ASINH singleArgExpression "end of object"
#line 2022 "grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::asinh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5958 "parser_gen.cpp"
    break;

  case 476: // acosh: "object" ACOSH singleArgExpression "end of object"
#line 2027 "grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::acosh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5966 "parser_gen.cpp"
    break;

  case 477: // atanh: "object" ATANH singleArgExpression "end of object"
#line 2032 "grammar.yy"
                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::atanh, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5974 "parser_gen.cpp"
    break;

  case 478: // degreesToRadians: "object" DEGREES_TO_RADIANS singleArgExpression "end of object"
#line 2037 "grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::degreesToRadians, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5982 "parser_gen.cpp"
    break;

  case 479: // radiansToDegrees: "object" RADIANS_TO_DEGREES singleArgExpression "end of object"
#line 2042 "grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::radiansToDegrees, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 5990 "parser_gen.cpp"
    break;

  case 480: // boolExprs: and
#line 2048 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 5996 "parser_gen.cpp"
    break;

  case 481: // boolExprs: or
#line 2048 "grammar.yy"
          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6002 "parser_gen.cpp"
    break;

  case 482: // boolExprs: not
#line 2048 "grammar.yy"
               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6008 "parser_gen.cpp"
    break;

  case 483: // and: "object" AND expressionArray "end of object"
#line 2052 "grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::andExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6017 "parser_gen.cpp"
    break;

  case 484: // or: "object" OR expressionArray "end of object"
#line 2059 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::orExpr,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6026 "parser_gen.cpp"
    break;

  case 485: // not: "object" NOT "array" expression "end of array" "end of object"
#line 2066 "grammar.yy"
                                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::notExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6035 "parser_gen.cpp"
    break;

  case 486: // arrayExps: arrayElemAt
#line 2073 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6041 "parser_gen.cpp"
    break;

  case 487: // arrayExps: arrayToObject
#line 2073 "grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6047 "parser_gen.cpp"
    break;

  case 488: // arrayExps: concatArrays
#line 2073 "grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6053 "parser_gen.cpp"
    break;

  case 489: // arrayExps: filter
#line 2073 "grammar.yy"
                                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6059 "parser_gen.cpp"
    break;

  case 490: // arrayExps: first
#line 2073 "grammar.yy"
                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6065 "parser_gen.cpp"
    break;

  case 491: // arrayExps: in
#line 2073 "grammar.yy"
                                                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6071 "parser_gen.cpp"
    break;

  case 492: // arrayExps: indexOfArray
#line 2073 "grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6077 "parser_gen.cpp"
    break;

  case 493: // arrayExps: isArray
#line 2073 "grammar.yy"
                                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6083 "parser_gen.cpp"
    break;

  case 494: // arrayElemAt: "object" ARRAY_ELEM_AT exprFixedTwoArg "end of object"
#line 2077 "grammar.yy"
                                                          {
          yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayElemAt,
                                             YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6092 "parser_gen.cpp"
    break;

  case 495: // arrayToObject: "object" ARRAY_TO_OBJECT expression "end of object"
#line 2084 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::arrayToObject, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6100 "parser_gen.cpp"
    break;

  case 496: // concatArrays: "object" CONCAT_ARRAYS "array" expressions "end of array" "end of object"
#line 2090 "grammar.yy"
                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concatArrays,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6109 "parser_gen.cpp"
    break;

  case 497: // asArg: %empty
#line 2097 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, CNode{KeyValue::absentKey}};
    }
#line 6117 "parser_gen.cpp"
    break;

  case 498: // asArg: "as argument" string
#line 2100 "grammar.yy"
                    {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::asArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6125 "parser_gen.cpp"
    break;

  case 499: // filter: "object" FILTER START_ORDERED_OBJECT asArg "cond argument" expression "input argument" expression "end of object" "end of object"
#line 2106 "grammar.yy"
                                                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::filter, CNode{CNode::ObjectChildren{
                                        YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), {KeyFieldname::condArg, YY_MOVE (yystack_[4].value.as < CNode > ())}, {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
      }
#line 6134 "parser_gen.cpp"
    break;

  case 500: // first: "object" FIRST expression "end of object"
#line 2113 "grammar.yy"
                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::first, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
      }
#line 6142 "parser_gen.cpp"
    break;

  case 501: // in: "object" IN_ exprFixedTwoArg "end of object"
#line 2119 "grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::in,
                                           YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6151 "parser_gen.cpp"
    break;

  case 502: // indexOfArray: "object" INDEX_OF_ARRAY "array" expression expression expression expression "end of array" "end of object"
#line 2127 "grammar.yy"
                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                           CNode{CNode::ArrayChildren{YY_MOVE (yystack_[5].value.as < CNode > ()), YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 6160 "parser_gen.cpp"
    break;

  case 503: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedTwoArg "end of object"
#line 2131 "grammar.yy"
                                                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6169 "parser_gen.cpp"
    break;

  case 504: // indexOfArray: "object" INDEX_OF_ARRAY exprFixedThreeArg "end of object"
#line 2135 "grammar.yy"
                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfArray,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6178 "parser_gen.cpp"
    break;

  case 505: // isArray: "object" IS_ARRAY singleArgExpression "end of object"
#line 2142 "grammar.yy"
                                                         {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isArray, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6186 "parser_gen.cpp"
    break;

  case 506: // stringExps: concat
#line 2148 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6192 "parser_gen.cpp"
    break;

  case 507: // stringExps: dateFromString
#line 2148 "grammar.yy"
             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6198 "parser_gen.cpp"
    break;

  case 508: // stringExps: dateToString
#line 2148 "grammar.yy"
                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6204 "parser_gen.cpp"
    break;

  case 509: // stringExps: indexOfBytes
#line 2148 "grammar.yy"
                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6210 "parser_gen.cpp"
    break;

  case 510: // stringExps: indexOfCP
#line 2148 "grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6216 "parser_gen.cpp"
    break;

  case 511: // stringExps: ltrim
#line 2148 "grammar.yy"
                                                                        { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6222 "parser_gen.cpp"
    break;

  case 512: // stringExps: regexFind
#line 2148 "grammar.yy"
                                                                                { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6228 "parser_gen.cpp"
    break;

  case 513: // stringExps: regexFindAll
#line 2149 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6234 "parser_gen.cpp"
    break;

  case 514: // stringExps: regexMatch
#line 2149 "grammar.yy"
                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6240 "parser_gen.cpp"
    break;

  case 515: // stringExps: replaceOne
#line 2149 "grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6246 "parser_gen.cpp"
    break;

  case 516: // stringExps: replaceAll
#line 2149 "grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6252 "parser_gen.cpp"
    break;

  case 517: // stringExps: rtrim
#line 2149 "grammar.yy"
                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6258 "parser_gen.cpp"
    break;

  case 518: // stringExps: split
#line 2149 "grammar.yy"
                                                                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6264 "parser_gen.cpp"
    break;

  case 519: // stringExps: strLenBytes
#line 2149 "grammar.yy"
                                                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6270 "parser_gen.cpp"
    break;

  case 520: // stringExps: strLenCP
#line 2149 "grammar.yy"
                                                                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6276 "parser_gen.cpp"
    break;

  case 521: // stringExps: strcasecmp
#line 2150 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6282 "parser_gen.cpp"
    break;

  case 522: // stringExps: substr
#line 2150 "grammar.yy"
                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6288 "parser_gen.cpp"
    break;

  case 523: // stringExps: substrBytes
#line 2150 "grammar.yy"
                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6294 "parser_gen.cpp"
    break;

  case 524: // stringExps: substrCP
#line 2150 "grammar.yy"
                                          { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6300 "parser_gen.cpp"
    break;

  case 525: // stringExps: toLower
#line 2150 "grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6306 "parser_gen.cpp"
    break;

  case 526: // stringExps: trim
#line 2150 "grammar.yy"
                                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6312 "parser_gen.cpp"
    break;

  case 527: // stringExps: toUpper
#line 2150 "grammar.yy"
                                                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6318 "parser_gen.cpp"
    break;

  case 528: // concat: "object" CONCAT "array" expressions "end of array" "end of object"
#line 2154 "grammar.yy"
                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::concat,
                                          CNode{YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ())}}}};
    }
#line 6327 "parser_gen.cpp"
    break;

  case 529: // formatArg: %empty
#line 2161 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, CNode{KeyValue::absentKey}};
    }
#line 6335 "parser_gen.cpp"
    break;

  case 530: // formatArg: "format argument" expression
#line 2164 "grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::formatArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6343 "parser_gen.cpp"
    break;

  case 531: // timezoneArg: %empty
#line 2170 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, CNode{KeyValue::absentKey}};
    }
#line 6351 "parser_gen.cpp"
    break;

  case 532: // timezoneArg: "timezone argument" expression
#line 2173 "grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::timezoneArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6359 "parser_gen.cpp"
    break;

  case 533: // dateFromString: "object" DATE_FROM_STRING START_ORDERED_OBJECT "dateString argument" expression formatArg timezoneArg onErrorArg onNullArg "end of object" "end of object"
#line 2181 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateStringArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6369 "parser_gen.cpp"
    break;

  case 534: // dateToString: "object" DATE_TO_STRING START_ORDERED_OBJECT "date argument" expression formatArg timezoneArg onNullArg "end of object" "end of object"
#line 2190 "grammar.yy"
                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToString, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[5].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6379 "parser_gen.cpp"
    break;

  case 535: // dateExps: dateFromParts
#line 2198 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6385 "parser_gen.cpp"
    break;

  case 536: // dateExps: dateToParts
#line 2198 "grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6391 "parser_gen.cpp"
    break;

  case 537: // dateExps: dayOfMonth
#line 2198 "grammar.yy"
                                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6397 "parser_gen.cpp"
    break;

  case 538: // dateExps: dayOfWeek
#line 2198 "grammar.yy"
                                               { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6403 "parser_gen.cpp"
    break;

  case 539: // dateExps: dayOfYear
#line 2198 "grammar.yy"
                                                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6409 "parser_gen.cpp"
    break;

  case 540: // dateExps: hour
#line 2198 "grammar.yy"
                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6415 "parser_gen.cpp"
    break;

  case 541: // dateExps: isoDayOfWeek
#line 2198 "grammar.yy"
                                                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6421 "parser_gen.cpp"
    break;

  case 542: // dateExps: isoWeek
#line 2198 "grammar.yy"
                                                                                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6427 "parser_gen.cpp"
    break;

  case 543: // dateExps: isoWeekYear
#line 2198 "grammar.yy"
                                                                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6433 "parser_gen.cpp"
    break;

  case 544: // dateExps: millisecond
#line 2199 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6439 "parser_gen.cpp"
    break;

  case 545: // dateExps: minute
#line 2199 "grammar.yy"
                    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6445 "parser_gen.cpp"
    break;

  case 546: // dateExps: month
#line 2199 "grammar.yy"
                             { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6451 "parser_gen.cpp"
    break;

  case 547: // dateExps: second
#line 2199 "grammar.yy"
                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6457 "parser_gen.cpp"
    break;

  case 548: // dateExps: week
#line 2199 "grammar.yy"
                                              { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6463 "parser_gen.cpp"
    break;

  case 549: // dateExps: year
#line 2199 "grammar.yy"
                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 6469 "parser_gen.cpp"
    break;

  case 550: // hourArg: %empty
#line 2203 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, CNode{KeyValue::absentKey}};
    }
#line 6477 "parser_gen.cpp"
    break;

  case 551: // hourArg: "hour argument" expression
#line 2206 "grammar.yy"
                          {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::hourArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6485 "parser_gen.cpp"
    break;

  case 552: // minuteArg: %empty
#line 2212 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, CNode{KeyValue::absentKey}};
    }
#line 6493 "parser_gen.cpp"
    break;

  case 553: // minuteArg: "minute argument" expression
#line 2215 "grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::minuteArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6501 "parser_gen.cpp"
    break;

  case 554: // secondArg: %empty
#line 2221 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, CNode{KeyValue::absentKey}};
    }
#line 6509 "parser_gen.cpp"
    break;

  case 555: // secondArg: "second argument" expression
#line 2224 "grammar.yy"
                            {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::secondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6517 "parser_gen.cpp"
    break;

  case 556: // millisecondArg: %empty
#line 2230 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, CNode{KeyValue::absentKey}};
    }
#line 6525 "parser_gen.cpp"
    break;

  case 557: // millisecondArg: "millisecond argument" expression
#line 2233 "grammar.yy"
                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::millisecondArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6533 "parser_gen.cpp"
    break;

  case 558: // dayArg: %empty
#line 2239 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, CNode{KeyValue::absentKey}};
    }
#line 6541 "parser_gen.cpp"
    break;

  case 559: // dayArg: "day argument" expression
#line 2242 "grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::dayArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6549 "parser_gen.cpp"
    break;

  case 560: // isoDayOfWeekArg: %empty
#line 2248 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6557 "parser_gen.cpp"
    break;

  case 561: // isoDayOfWeekArg: "ISO day of week argument" expression
#line 2251 "grammar.yy"
                                     {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoDayOfWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6565 "parser_gen.cpp"
    break;

  case 562: // isoWeekArg: %empty
#line 2257 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, CNode{KeyValue::absentKey}};
    }
#line 6573 "parser_gen.cpp"
    break;

  case 563: // isoWeekArg: "ISO week argument" expression
#line 2260 "grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::isoWeekArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6581 "parser_gen.cpp"
    break;

  case 564: // iso8601Arg: %empty
#line 2266 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, CNode{KeyValue::falseKey}};
    }
#line 6589 "parser_gen.cpp"
    break;

  case 565: // iso8601Arg: "ISO 8601 argument" bool
#line 2269 "grammar.yy"
                        {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::iso8601Arg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6597 "parser_gen.cpp"
    break;

  case 566: // monthArg: %empty
#line 2275 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, CNode{KeyValue::absentKey}};
    }
#line 6605 "parser_gen.cpp"
    break;

  case 567: // monthArg: "month argument" expression
#line 2278 "grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::monthArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6613 "parser_gen.cpp"
    break;

  case 568: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg millisecondArg minuteArg monthArg secondArg timezoneArg "year argument" expression "end of object" "end of object"
#line 2285 "grammar.yy"
                                  {
            yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                             {KeyFieldname::yearArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                             YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[7].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[8].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6623 "parser_gen.cpp"
    break;

  case 569: // dateFromParts: "object" DATE_FROM_PARTS START_ORDERED_OBJECT dayArg hourArg isoDayOfWeekArg isoWeekArg "ISO week year argument" expression millisecondArg minuteArg monthArg secondArg timezoneArg "end of object" "end of object"
#line 2291 "grammar.yy"
                                                                                      {
            yylhs.value.as < CNode > () = CNode {CNode::ObjectChildren{{KeyFieldname::dateFromParts, CNode{CNode::ObjectChildren{
                                              {KeyFieldname::isoWeekYearArg, YY_MOVE (yystack_[7].value.as < CNode > ())},
                                              YY_MOVE (yystack_[9].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[10].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[11].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[6].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6633 "parser_gen.cpp"
    break;

  case 570: // dateToParts: "object" DATE_TO_PARTS START_ORDERED_OBJECT "date argument" expression iso8601Arg timezoneArg "end of object" "end of object"
#line 2299 "grammar.yy"
                                                                                                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dateToParts, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::dateArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6643 "parser_gen.cpp"
    break;

  case 571: // dayOfMonth: "object" DAY_OF_MONTH nonArrayNonObjExpression "end of object"
#line 2307 "grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6651 "parser_gen.cpp"
    break;

  case 572: // dayOfMonth: "object" DAY_OF_MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2310 "grammar.yy"
                                                                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, CNode{CNode::ObjectChildren{
                  {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6660 "parser_gen.cpp"
    break;

  case 573: // dayOfMonth: "object" DAY_OF_MONTH expressionSingletonArray "end of object"
#line 2314 "grammar.yy"
                                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfMonth, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6668 "parser_gen.cpp"
    break;

  case 574: // dayOfWeek: "object" DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2320 "grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6677 "parser_gen.cpp"
    break;

  case 575: // dayOfWeek: "object" DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2324 "grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6686 "parser_gen.cpp"
    break;

  case 576: // dayOfWeek: "object" DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2328 "grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6694 "parser_gen.cpp"
    break;

  case 577: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK nonArrayNonObjExpression "end of object"
#line 2334 "grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6703 "parser_gen.cpp"
    break;

  case 578: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2338 "grammar.yy"
                                                                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6712 "parser_gen.cpp"
    break;

  case 579: // isoDayOfWeek: "object" ISO_DAY_OF_WEEK expressionSingletonArray "end of object"
#line 2342 "grammar.yy"
                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoDayOfWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6720 "parser_gen.cpp"
    break;

  case 580: // dayOfYear: "object" DAY_OF_YEAR nonArrayNonObjExpression "end of object"
#line 2348 "grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6729 "parser_gen.cpp"
    break;

  case 581: // dayOfYear: "object" DAY_OF_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2352 "grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6738 "parser_gen.cpp"
    break;

  case 582: // dayOfYear: "object" DAY_OF_YEAR expressionSingletonArray "end of object"
#line 2356 "grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::dayOfYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6746 "parser_gen.cpp"
    break;

  case 583: // hour: "object" HOUR nonArrayNonObjExpression "end of object"
#line 2362 "grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6755 "parser_gen.cpp"
    break;

  case 584: // hour: "object" HOUR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2366 "grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6764 "parser_gen.cpp"
    break;

  case 585: // hour: "object" HOUR expressionSingletonArray "end of object"
#line 2370 "grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::hour, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6772 "parser_gen.cpp"
    break;

  case 586: // month: "object" MONTH nonArrayNonObjExpression "end of object"
#line 2376 "grammar.yy"
                                                           {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6781 "parser_gen.cpp"
    break;

  case 587: // month: "object" MONTH START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2380 "grammar.yy"
                                                                                                    {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6790 "parser_gen.cpp"
    break;

  case 588: // month: "object" MONTH expressionSingletonArray "end of object"
#line 2384 "grammar.yy"
                                                             {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::month, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6798 "parser_gen.cpp"
    break;

  case 589: // week: "object" WEEK nonArrayNonObjExpression "end of object"
#line 2390 "grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6807 "parser_gen.cpp"
    break;

  case 590: // week: "object" WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2394 "grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6816 "parser_gen.cpp"
    break;

  case 591: // week: "object" WEEK expressionSingletonArray "end of object"
#line 2398 "grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::week, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6824 "parser_gen.cpp"
    break;

  case 592: // isoWeek: "object" ISO_WEEK nonArrayNonObjExpression "end of object"
#line 2404 "grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6833 "parser_gen.cpp"
    break;

  case 593: // isoWeek: "object" ISO_WEEK START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2408 "grammar.yy"
                                                                                                       {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6842 "parser_gen.cpp"
    break;

  case 594: // isoWeek: "object" ISO_WEEK expressionSingletonArray "end of object"
#line 2412 "grammar.yy"
                                                                {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeek, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6850 "parser_gen.cpp"
    break;

  case 595: // isoWeekYear: "object" ISO_WEEK_YEAR nonArrayNonObjExpression "end of object"
#line 2418 "grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6859 "parser_gen.cpp"
    break;

  case 596: // isoWeekYear: "object" ISO_WEEK_YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2422 "grammar.yy"
                                                                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6868 "parser_gen.cpp"
    break;

  case 597: // isoWeekYear: "object" ISO_WEEK_YEAR expressionSingletonArray "end of object"
#line 2426 "grammar.yy"
                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::isoWeekYear, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6876 "parser_gen.cpp"
    break;

  case 598: // year: "object" YEAR nonArrayNonObjExpression "end of object"
#line 2432 "grammar.yy"
                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6885 "parser_gen.cpp"
    break;

  case 599: // year: "object" YEAR START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2436 "grammar.yy"
                                                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6894 "parser_gen.cpp"
    break;

  case 600: // year: "object" YEAR expressionSingletonArray "end of object"
#line 2440 "grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::year, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6902 "parser_gen.cpp"
    break;

  case 601: // second: "object" SECOND nonArrayNonObjExpression "end of object"
#line 2446 "grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6911 "parser_gen.cpp"
    break;

  case 602: // second: "object" SECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2450 "grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6920 "parser_gen.cpp"
    break;

  case 603: // second: "object" SECOND expressionSingletonArray "end of object"
#line 2454 "grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::second, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6928 "parser_gen.cpp"
    break;

  case 604: // millisecond: "object" MILLISECOND nonArrayNonObjExpression "end of object"
#line 2460 "grammar.yy"
                                                                 {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6937 "parser_gen.cpp"
    break;

  case 605: // millisecond: "object" MILLISECOND START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2464 "grammar.yy"
                                                                                                          {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6946 "parser_gen.cpp"
    break;

  case 606: // millisecond: "object" MILLISECOND expressionSingletonArray "end of object"
#line 2468 "grammar.yy"
                                                                   {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::millisecond, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6954 "parser_gen.cpp"
    break;

  case 607: // minute: "object" MINUTE nonArrayNonObjExpression "end of object"
#line 2474 "grammar.yy"
                                                            {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};

    }
#line 6963 "parser_gen.cpp"
    break;

  case 608: // minute: "object" MINUTE START_ORDERED_OBJECT "date argument" expression timezoneArg "end of object" "end of object"
#line 2478 "grammar.yy"
                                                                                                     {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, CNode{CNode::ObjectChildren{
                {KeyFieldname::dateArg, YY_MOVE (yystack_[3].value.as < CNode > ())}, YY_MOVE (yystack_[2].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 6972 "parser_gen.cpp"
    break;

  case 609: // minute: "object" MINUTE expressionSingletonArray "end of object"
#line 2482 "grammar.yy"
                                                              {
       yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::minute, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 6980 "parser_gen.cpp"
    break;

  case 610: // exprZeroToTwo: %empty
#line 2488 "grammar.yy"
           {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{};
    }
#line 6988 "parser_gen.cpp"
    break;

  case 611: // exprZeroToTwo: expression
#line 2491 "grammar.yy"
                 {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 6996 "parser_gen.cpp"
    break;

  case 612: // exprZeroToTwo: expression expression
#line 2494 "grammar.yy"
                                          {
        yylhs.value.as < std::vector<CNode> > () = CNode::ArrayChildren{YY_MOVE (yystack_[1].value.as < CNode > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7004 "parser_gen.cpp"
    break;

  case 613: // indexOfBytes: "object" INDEX_OF_BYTES "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2501 "grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7016 "parser_gen.cpp"
    break;

  case 614: // indexOfCP: "object" INDEX_OF_CP "array" expression expression exprZeroToTwo "end of array" "end of object"
#line 2512 "grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::indexOfCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7028 "parser_gen.cpp"
    break;

  case 615: // charsArg: %empty
#line 2522 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, CNode{KeyValue::absentKey}};
    }
#line 7036 "parser_gen.cpp"
    break;

  case 616: // charsArg: "chars argument" expression
#line 2525 "grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::charsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7044 "parser_gen.cpp"
    break;

  case 617: // ltrim: "object" LTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2531 "grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ltrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7054 "parser_gen.cpp"
    break;

  case 618: // rtrim: "object" RTRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2539 "grammar.yy"
                                                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::rtrim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7064 "parser_gen.cpp"
    break;

  case 619: // trim: "object" TRIM START_ORDERED_OBJECT charsArg "input argument" expression "end of object" "end of object"
#line 2547 "grammar.yy"
                                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::trim, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 7074 "parser_gen.cpp"
    break;

  case 620: // optionsArg: %empty
#line 2555 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, CNode{KeyValue::absentKey}};
    }
#line 7082 "parser_gen.cpp"
    break;

  case 621: // optionsArg: "options argument" expression
#line 2558 "grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::optionsArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7090 "parser_gen.cpp"
    break;

  case 622: // regexArgs: START_ORDERED_OBJECT "input argument" expression optionsArg "regex argument" expression "end of object"
#line 2563 "grammar.yy"
                                                                                                              {
    // Note that the order of these arguments must match the constructor for the regex expression.
    yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{
                 {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                 {KeyFieldname::regexArg, YY_MOVE (yystack_[1].value.as < CNode > ())},
                 YY_MOVE (yystack_[3].value.as < std::pair<CNode::Fieldname, CNode> > ())}};
}
#line 7102 "parser_gen.cpp"
    break;

  case 623: // regexFind: "object" REGEX_FIND regexArgs "end of object"
#line 2572 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFind, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7110 "parser_gen.cpp"
    break;

  case 624: // regexFindAll: "object" REGEX_FIND_ALL regexArgs "end of object"
#line 2578 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexFindAll, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7118 "parser_gen.cpp"
    break;

  case 625: // regexMatch: "object" REGEX_MATCH regexArgs "end of object"
#line 2584 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::regexMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7126 "parser_gen.cpp"
    break;

  case 626: // replaceOne: "object" REPLACE_ONE START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2591 "grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceOne, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7137 "parser_gen.cpp"
    break;

  case 627: // replaceAll: "object" REPLACE_ALL START_ORDERED_OBJECT "find argument" expression "input argument" expression "replacement argument" expression "end of object" "end of object"
#line 2601 "grammar.yy"
                                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::replaceAll, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[4].value.as < CNode > ())},
                                         {KeyFieldname::findArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::replacementArg, YY_MOVE (yystack_[2].value.as < CNode > ())}}}}}};
    }
#line 7148 "parser_gen.cpp"
    break;

  case 628: // split: "object" SPLIT "array" expression expression "end of array" "end of object"
#line 2610 "grammar.yy"
                                                                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::split,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7157 "parser_gen.cpp"
    break;

  case 629: // strLenBytes: "object" STR_LEN_BYTES expression "end of object"
#line 2617 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenBytes,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7166 "parser_gen.cpp"
    break;

  case 630: // strLenCP: "object" STR_LEN_CP expression "end of object"
#line 2624 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strLenCP,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7175 "parser_gen.cpp"
    break;

  case 631: // strcasecmp: "object" STR_CASE_CMP "array" expression expression "end of array" "end of object"
#line 2632 "grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::strcasecmp,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7184 "parser_gen.cpp"
    break;

  case 632: // substr: "object" SUBSTR "array" expression expression expression "end of array" "end of object"
#line 2640 "grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substr,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7193 "parser_gen.cpp"
    break;

  case 633: // substrBytes: "object" SUBSTR_BYTES "array" expression expression expression "end of array" "end of object"
#line 2648 "grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrBytes,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7202 "parser_gen.cpp"
    break;

  case 634: // substrCP: "object" SUBSTR_CP "array" expression expression expression "end of array" "end of object"
#line 2656 "grammar.yy"
                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::substrCP,
                    CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7211 "parser_gen.cpp"
    break;

  case 635: // toLower: "object" TO_LOWER expression "end of object"
#line 2663 "grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLower, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7219 "parser_gen.cpp"
    break;

  case 636: // toUpper: "object" TO_UPPER expression "end of object"
#line 2669 "grammar.yy"
                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toUpper, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7227 "parser_gen.cpp"
    break;

  case 637: // metaSortKeyword: "randVal"
#line 2675 "grammar.yy"
             {
        yylhs.value.as < CNode > () = CNode{KeyValue::randVal};
    }
#line 7235 "parser_gen.cpp"
    break;

  case 638: // metaSortKeyword: "textScore"
#line 2678 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::textScore};
    }
#line 7243 "parser_gen.cpp"
    break;

  case 639: // metaSort: "object" META metaSortKeyword "end of object"
#line 2684 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::meta, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7251 "parser_gen.cpp"
    break;

  case 640: // sortSpecs: "object" specList "end of object"
#line 2690 "grammar.yy"
                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
}
#line 7259 "parser_gen.cpp"
    break;

  case 641: // specList: %empty
#line 2695 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7267 "parser_gen.cpp"
    break;

  case 642: // specList: specList sortSpec
#line 2698 "grammar.yy"
                                 {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7276 "parser_gen.cpp"
    break;

  case 643: // oneOrNegOne: "1 (int)"
#line 2705 "grammar.yy"
            {
        yylhs.value.as < CNode > () = CNode{KeyValue::intOneKey};
    }
#line 7284 "parser_gen.cpp"
    break;

  case 644: // oneOrNegOne: "-1 (int)"
#line 2708 "grammar.yy"
                       {
        yylhs.value.as < CNode > () = CNode{KeyValue::intNegOneKey};
    }
#line 7292 "parser_gen.cpp"
    break;

  case 645: // oneOrNegOne: "1 (long)"
#line 2711 "grammar.yy"
               {
        yylhs.value.as < CNode > () = CNode{KeyValue::longOneKey};
    }
#line 7300 "parser_gen.cpp"
    break;

  case 646: // oneOrNegOne: "-1 (long)"
#line 2714 "grammar.yy"
                        {
        yylhs.value.as < CNode > () = CNode{KeyValue::longNegOneKey};
    }
#line 7308 "parser_gen.cpp"
    break;

  case 647: // oneOrNegOne: "1 (double)"
#line 2717 "grammar.yy"
                 {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleOneKey};
    }
#line 7316 "parser_gen.cpp"
    break;

  case 648: // oneOrNegOne: "-1 (double)"
#line 2720 "grammar.yy"
                          {
        yylhs.value.as < CNode > () = CNode{KeyValue::doubleNegOneKey};
    }
#line 7324 "parser_gen.cpp"
    break;

  case 649: // oneOrNegOne: "1 (decimal)"
#line 2723 "grammar.yy"
                  {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalOneKey};
    }
#line 7332 "parser_gen.cpp"
    break;

  case 650: // oneOrNegOne: "-1 (decimal)"
#line 2726 "grammar.yy"
                           {
        yylhs.value.as < CNode > () = CNode{KeyValue::decimalNegOneKey};
    }
#line 7340 "parser_gen.cpp"
    break;

  case 651: // sortFieldname: valueFieldname
#line 2731 "grammar.yy"
                   {
        yylhs.value.as < CNode::Fieldname > () = SortPath{makeVector<std::string>(stdx::get<UserFieldname>(YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ())))};
    }
#line 7348 "parser_gen.cpp"
    break;

  case 652: // sortFieldname: "fieldname containing dotted path"
#line 2733 "grammar.yy"
                         {
        auto components = YY_MOVE (yystack_[0].value.as < std::vector<std::string> > ());
        if (auto status = c_node_validation::validateSortPath(components);
            !status.isOK())
            error(yystack_[0].location, status.reason());
        yylhs.value.as < CNode::Fieldname > () = SortPath{std::move(components)};
    }
#line 7360 "parser_gen.cpp"
    break;

  case 653: // sortSpec: sortFieldname metaSort
#line 2743 "grammar.yy"
                           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7368 "parser_gen.cpp"
    break;

  case 654: // sortSpec: sortFieldname oneOrNegOne
#line 2745 "grammar.yy"
                                  {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7376 "parser_gen.cpp"
    break;

  case 655: // findProject: "object" findProjectFields "end of object"
#line 2751 "grammar.yy"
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
#line 7397 "parser_gen.cpp"
    break;

  case 656: // findProjectFields: %empty
#line 2770 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7405 "parser_gen.cpp"
    break;

  case 657: // findProjectFields: findProjectFields findProjectField
#line 2773 "grammar.yy"
                                                     {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7414 "parser_gen.cpp"
    break;

  case 658: // findProjectField: ID topLevelFindProjection
#line 2780 "grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {KeyFieldname::id, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7422 "parser_gen.cpp"
    break;

  case 659: // findProjectField: projectionFieldname topLevelFindProjection
#line 2783 "grammar.yy"
                                                 {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7430 "parser_gen.cpp"
    break;

  case 660: // topLevelFindProjection: findProjection
#line 2789 "grammar.yy"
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
#line 7446 "parser_gen.cpp"
    break;

  case 661: // findProjection: projectionCommon
#line 2803 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7452 "parser_gen.cpp"
    break;

  case 662: // findProjection: findProjectionObject
#line 2804 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7458 "parser_gen.cpp"
    break;

  case 663: // findProjection: aggregationOperatorWithoutSlice
#line 2805 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7464 "parser_gen.cpp"
    break;

  case 664: // findProjection: findProjectionSlice
#line 2806 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7470 "parser_gen.cpp"
    break;

  case 665: // findProjection: elemMatch
#line 2807 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7476 "parser_gen.cpp"
    break;

  case 666: // elemMatch: "object" "elemMatch operator" matchExpression "end of object"
#line 2811 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = {CNode::ObjectChildren{{KeyFieldname::elemMatch, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7484 "parser_gen.cpp"
    break;

  case 667: // findProjectionSlice: "object" "slice" num "end of object"
#line 2817 "grammar.yy"
                                      {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7492 "parser_gen.cpp"
    break;

  case 668: // findProjectionSlice: "object" "slice" "array" num num "end of array" "end of object"
#line 2820 "grammar.yy"
                                                                                     {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::slice,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[3].value.as < CNode > ()), YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7501 "parser_gen.cpp"
    break;

  case 669: // findProjectionObject: "object" findProjectionObjectFields "end of object"
#line 2828 "grammar.yy"
                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7509 "parser_gen.cpp"
    break;

  case 670: // findProjectionObjectFields: findProjectionObjectField
#line 2835 "grammar.yy"
                              {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7518 "parser_gen.cpp"
    break;

  case 671: // findProjectionObjectFields: findProjectionObjectFields findProjectionObjectField
#line 2839 "grammar.yy"
                                                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7527 "parser_gen.cpp"
    break;

  case 672: // findProjectionObjectField: idAsProjectionPath findProjection
#line 2847 "grammar.yy"
                                      {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7535 "parser_gen.cpp"
    break;

  case 673: // findProjectionObjectField: projectionFieldname findProjection
#line 2850 "grammar.yy"
                                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7543 "parser_gen.cpp"
    break;

  case 674: // setExpression: allElementsTrue
#line 2856 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7549 "parser_gen.cpp"
    break;

  case 675: // setExpression: anyElementTrue
#line 2856 "grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7555 "parser_gen.cpp"
    break;

  case 676: // setExpression: setDifference
#line 2856 "grammar.yy"
                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7561 "parser_gen.cpp"
    break;

  case 677: // setExpression: setEquals
#line 2856 "grammar.yy"
                                                       { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7567 "parser_gen.cpp"
    break;

  case 678: // setExpression: setIntersection
#line 2856 "grammar.yy"
                                                                   { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7573 "parser_gen.cpp"
    break;

  case 679: // setExpression: setIsSubset
#line 2856 "grammar.yy"
                                                                                     { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7579 "parser_gen.cpp"
    break;

  case 680: // setExpression: setUnion
#line 2857 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7585 "parser_gen.cpp"
    break;

  case 681: // allElementsTrue: "object" "allElementsTrue" "array" expression "end of array" "end of object"
#line 2861 "grammar.yy"
                                                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::allElementsTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7593 "parser_gen.cpp"
    break;

  case 682: // anyElementTrue: "object" "anyElementTrue" "array" expression "end of array" "end of object"
#line 2867 "grammar.yy"
                                                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::anyElementTrue, CNode{YY_MOVE (yystack_[2].value.as < CNode > ())}}}};
    }
#line 7601 "parser_gen.cpp"
    break;

  case 683: // setDifference: "object" "setDifference" exprFixedTwoArg "end of object"
#line 2873 "grammar.yy"
                                                           {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setDifference,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7610 "parser_gen.cpp"
    break;

  case 684: // setEquals: "object" "setEquals" "array" expression expression expressions "end of array" "end of object"
#line 2881 "grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setEquals,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7622 "parser_gen.cpp"
    break;

  case 685: // setIntersection: "object" "setIntersection" "array" expression expression expressions "end of array" "end of object"
#line 2892 "grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIntersection,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7634 "parser_gen.cpp"
    break;

  case 686: // setIsSubset: "object" "setIsSubset" exprFixedTwoArg "end of object"
#line 2902 "grammar.yy"
                                                          {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setIsSubset,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 7643 "parser_gen.cpp"
    break;

  case 687: // setUnion: "object" "setUnion" "array" expression expression expressions "end of array" "end of object"
#line 2910 "grammar.yy"
                             {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::setUnion,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[4].value.as < CNode > ()), YY_MOVE (yystack_[3].value.as < CNode > ())}}}}};
        auto&& others = YY_MOVE (yystack_[2].value.as < std::vector<CNode> > ());
        auto&& array = yylhs.value.as < CNode > ().objectChildren()[0].second.arrayChildren();
        array.insert(array.end(), others.begin(), others.end());
    }
#line 7655 "parser_gen.cpp"
    break;

  case 688: // literalEscapes: const
#line 2920 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7661 "parser_gen.cpp"
    break;

  case 689: // literalEscapes: literal
#line 2920 "grammar.yy"
            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7667 "parser_gen.cpp"
    break;

  case 690: // const: "object" CONST_EXPR "array" value "end of array" "end of object"
#line 2924 "grammar.yy"
                                                                   {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::constExpr,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7676 "parser_gen.cpp"
    break;

  case 691: // literal: "object" LITERAL "array" value "end of array" "end of object"
#line 2931 "grammar.yy"
                                                                {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::literal,
                                          CNode{CNode::ArrayChildren{YY_MOVE (yystack_[2].value.as < CNode > ())}}}}};
    }
#line 7685 "parser_gen.cpp"
    break;

  case 692: // value: simpleValue
#line 2938 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7691 "parser_gen.cpp"
    break;

  case 693: // value: compoundValue
#line 2938 "grammar.yy"
                  { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7697 "parser_gen.cpp"
    break;

  case 694: // compoundValue: valueArray
#line 2942 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7703 "parser_gen.cpp"
    break;

  case 695: // compoundValue: valueObject
#line 2942 "grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7709 "parser_gen.cpp"
    break;

  case 696: // valueArray: "array" values "end of array"
#line 2946 "grammar.yy"
                                 {
        yylhs.value.as < CNode > () = CNode{YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ())};
    }
#line 7717 "parser_gen.cpp"
    break;

  case 697: // values: %empty
#line 2952 "grammar.yy"
           { }
#line 7723 "parser_gen.cpp"
    break;

  case 698: // values: values value
#line 2953 "grammar.yy"
                              {
        yylhs.value.as < std::vector<CNode> > () = YY_MOVE (yystack_[1].value.as < std::vector<CNode> > ());
        yylhs.value.as < std::vector<CNode> > ().emplace_back(YY_MOVE (yystack_[0].value.as < CNode > ()));
    }
#line 7732 "parser_gen.cpp"
    break;

  case 699: // valueObject: "object" valueFields "end of object"
#line 2960 "grammar.yy"
                                        {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
    }
#line 7740 "parser_gen.cpp"
    break;

  case 700: // valueFields: %empty
#line 2966 "grammar.yy"
           {
        yylhs.value.as < CNode > () = CNode::noopLeaf();
    }
#line 7748 "parser_gen.cpp"
    break;

  case 701: // valueFields: valueFields valueField
#line 2969 "grammar.yy"
                                       {
        yylhs.value.as < CNode > () = YY_MOVE (yystack_[1].value.as < CNode > ());
        yylhs.value.as < CNode > ().objectChildren().emplace_back(YY_MOVE (yystack_[0].value.as < std::pair<CNode::Fieldname, CNode> > ()));
    }
#line 7757 "parser_gen.cpp"
    break;

  case 702: // valueField: valueFieldname value
#line 2976 "grammar.yy"
                         {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = {YY_MOVE (yystack_[1].value.as < CNode::Fieldname > ()), YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7765 "parser_gen.cpp"
    break;

  case 703: // valueFieldname: invariableUserFieldname
#line 2983 "grammar.yy"
    { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7771 "parser_gen.cpp"
    break;

  case 704: // valueFieldname: stageAsUserFieldname
#line 2984 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7777 "parser_gen.cpp"
    break;

  case 705: // valueFieldname: argAsUserFieldname
#line 2985 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7783 "parser_gen.cpp"
    break;

  case 706: // valueFieldname: aggExprAsUserFieldname
#line 2986 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7789 "parser_gen.cpp"
    break;

  case 707: // valueFieldname: idAsUserFieldname
#line 2987 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7795 "parser_gen.cpp"
    break;

  case 708: // valueFieldname: elemMatchAsUserFieldname
#line 2988 "grammar.yy"
      { yylhs.value.as < CNode::Fieldname > () = YY_MOVE (yystack_[0].value.as < CNode::Fieldname > ()); }
#line 7801 "parser_gen.cpp"
    break;

  case 709: // compExprs: cmp
#line 2991 "grammar.yy"
           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7807 "parser_gen.cpp"
    break;

  case 710: // compExprs: eq
#line 2991 "grammar.yy"
                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7813 "parser_gen.cpp"
    break;

  case 711: // compExprs: gt
#line 2991 "grammar.yy"
                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7819 "parser_gen.cpp"
    break;

  case 712: // compExprs: gte
#line 2991 "grammar.yy"
                           { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7825 "parser_gen.cpp"
    break;

  case 713: // compExprs: lt
#line 2991 "grammar.yy"
                                 { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7831 "parser_gen.cpp"
    break;

  case 714: // compExprs: lte
#line 2991 "grammar.yy"
                                      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7837 "parser_gen.cpp"
    break;

  case 715: // compExprs: ne
#line 2991 "grammar.yy"
                                            { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7843 "parser_gen.cpp"
    break;

  case 716: // cmp: "object" CMP exprFixedTwoArg "end of object"
#line 2993 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::cmp,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7852 "parser_gen.cpp"
    break;

  case 717: // eq: "object" EQ exprFixedTwoArg "end of object"
#line 2998 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::eq,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7861 "parser_gen.cpp"
    break;

  case 718: // gt: "object" GT exprFixedTwoArg "end of object"
#line 3003 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7870 "parser_gen.cpp"
    break;

  case 719: // gte: "object" GTE exprFixedTwoArg "end of object"
#line 3008 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::gte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7879 "parser_gen.cpp"
    break;

  case 720: // lt: "object" LT exprFixedTwoArg "end of object"
#line 3013 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lt,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7888 "parser_gen.cpp"
    break;

  case 721: // lte: "object" LTE exprFixedTwoArg "end of object"
#line 3018 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::lte,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7897 "parser_gen.cpp"
    break;

  case 722: // ne: "object" NE exprFixedTwoArg "end of object"
#line 3023 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::ne,
                                          YY_MOVE (yystack_[1].value.as < CNode > ())}}};
}
#line 7906 "parser_gen.cpp"
    break;

  case 723: // typeExpression: convert
#line 3029 "grammar.yy"
    { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7912 "parser_gen.cpp"
    break;

  case 724: // typeExpression: toBool
#line 3030 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7918 "parser_gen.cpp"
    break;

  case 725: // typeExpression: toDate
#line 3031 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7924 "parser_gen.cpp"
    break;

  case 726: // typeExpression: toDecimal
#line 3032 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7930 "parser_gen.cpp"
    break;

  case 727: // typeExpression: toDouble
#line 3033 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7936 "parser_gen.cpp"
    break;

  case 728: // typeExpression: toInt
#line 3034 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7942 "parser_gen.cpp"
    break;

  case 729: // typeExpression: toLong
#line 3035 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7948 "parser_gen.cpp"
    break;

  case 730: // typeExpression: toObjectId
#line 3036 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7954 "parser_gen.cpp"
    break;

  case 731: // typeExpression: toString
#line 3037 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7960 "parser_gen.cpp"
    break;

  case 732: // typeExpression: type
#line 3038 "grammar.yy"
      { yylhs.value.as < CNode > () = YY_MOVE (yystack_[0].value.as < CNode > ()); }
#line 7966 "parser_gen.cpp"
    break;

  case 733: // onErrorArg: %empty
#line 3043 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, CNode{KeyValue::absentKey}};
    }
#line 7974 "parser_gen.cpp"
    break;

  case 734: // onErrorArg: "onError argument" expression
#line 3046 "grammar.yy"
                              {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onErrorArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7982 "parser_gen.cpp"
    break;

  case 735: // onNullArg: %empty
#line 3053 "grammar.yy"
           {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, CNode{KeyValue::absentKey}};
    }
#line 7990 "parser_gen.cpp"
    break;

  case 736: // onNullArg: "onNull argument" expression
#line 3056 "grammar.yy"
                             {
        yylhs.value.as < std::pair<CNode::Fieldname, CNode> > () = std::pair{KeyFieldname::onNullArg, YY_MOVE (yystack_[0].value.as < CNode > ())};
    }
#line 7998 "parser_gen.cpp"
    break;

  case 737: // convert: "object" CONVERT START_ORDERED_OBJECT "input argument" expression onErrorArg onNullArg "to argument" expression "end of object" "end of object"
#line 3063 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::convert, CNode{CNode::ObjectChildren{
                                         {KeyFieldname::inputArg, YY_MOVE (yystack_[6].value.as < CNode > ())},
                                         {KeyFieldname::toArg, YY_MOVE (yystack_[2].value.as < CNode > ())},
                                         YY_MOVE (yystack_[5].value.as < std::pair<CNode::Fieldname, CNode> > ()), YY_MOVE (yystack_[4].value.as < std::pair<CNode::Fieldname, CNode> > ())}}}}};
    }
#line 8009 "parser_gen.cpp"
    break;

  case 738: // toBool: "object" TO_BOOL expression "end of object"
#line 3072 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toBool, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8017 "parser_gen.cpp"
    break;

  case 739: // toDate: "object" TO_DATE expression "end of object"
#line 3077 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDate, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8025 "parser_gen.cpp"
    break;

  case 740: // toDecimal: "object" TO_DECIMAL expression "end of object"
#line 3082 "grammar.yy"
                                                  {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDecimal, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8033 "parser_gen.cpp"
    break;

  case 741: // toDouble: "object" TO_DOUBLE expression "end of object"
#line 3087 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toDouble, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8041 "parser_gen.cpp"
    break;

  case 742: // toInt: "object" TO_INT expression "end of object"
#line 3092 "grammar.yy"
                                              {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toInt, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8049 "parser_gen.cpp"
    break;

  case 743: // toLong: "object" TO_LONG expression "end of object"
#line 3097 "grammar.yy"
                                               {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toLong, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8057 "parser_gen.cpp"
    break;

  case 744: // toObjectId: "object" TO_OBJECT_ID expression "end of object"
#line 3102 "grammar.yy"
                                                    {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toObjectId, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8065 "parser_gen.cpp"
    break;

  case 745: // toString: "object" TO_STRING expression "end of object"
#line 3107 "grammar.yy"
                                                 {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::toString, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8073 "parser_gen.cpp"
    break;

  case 746: // type: "object" TYPE expression "end of object"
#line 3112 "grammar.yy"
                                            {
        yylhs.value.as < CNode > () = CNode{CNode::ObjectChildren{{KeyFieldname::type, YY_MOVE (yystack_[1].value.as < CNode > ())}}};
    }
#line 8081 "parser_gen.cpp"
    break;


#line 8085 "parser_gen.cpp"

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


  const short ParserGen::yypact_ninf_ = -1192;

  const short ParserGen::yytable_ninf_ = -561;

  const short
  ParserGen::yypact_[] =
  {
    -156,  -122,  -112,  -109,  -107,    73,   -90, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192,   -65,     1,   334,  2358,  1405,
     -80,  1039,  -112,   -75,   -66,  1039,   -61,    20, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
    4383, -1192,  4549, -1192, -1192, -1192,   -61,   -26, -1192, -1192,
   -1192, -1192, -1192,   -59,  5047, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,  5213, -1192, -1192,  5213, -1192, -1192, -1192,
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
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192,    -2, -1192, -1192,    34, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,    66, -1192,
   -1192,    96,   -90, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,  2176,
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
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192,   102, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192,  1598, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,     3, -1192,
   -1192, -1192,  2433,  1039,   305, -1192,  2723,  1984,  2889,  4715,
    4715,  4715,   -49,   -48,   -49,   -40,   -34,  4549,  4715,  4715,
    4715,   -34,  4715,  4715,   -34,   -33,   -28,   -18,   -61,  4715,
    4715,   -17,   -15,   -61,   -61,   -61,   -61,  4881,  4881,  4881,
    4715,   -13,   -34,   -12,   -11,  4715,   -61,  4549,  4715,   -34,
     -34,  4881,   -34,    -9,    -8,    -3,     2,    12,  4715,  4881,
    4881,  4881,    17,  4715,    21,  4715,   -34,   -34,   -61,    30,
    4881,  4881,    26,  4881,    28,   -34,  4715,  4715,    32,   -49,
      38,  4715,   -61,   -61,   -61,   -61,   -61,    39,   -61,  4881,
     -34,    41,    47,   -34,    49,  4715,  4715,    51,    52,  4715,
      53,  4549,  4549,    54,    57,    59,    60,  4715,  4715,  4549,
    4549,  4549,  4549,  4549,  4549,  4549,  4549,  4549,  4549,   -61,
      63,  4549,  4881,  4881,  2724,   -24,   120,  -112,   -46,  -112,
   -1192,   223,  5213,  5213,  2541, -1192,   -98, -1192,  5360, -1192,
    5360, -1192,    64,    90, -1192, -1192, -1192, -1192,  4383, -1192,
   -1192,  4549, -1192, -1192, -1192, -1192, -1192,    68, -1192,    82,
      97,   103,  4549,   111,  4549,  4549,   115,   118,   121,   148,
     149,   151,   152,   153,   154, -1192, -1192,  4383,   116,   155,
     156,  4549,  4549,   219,   222,   224,   225,  2176,   226, -1192,
     163, -1192,   169,   234,   171,   172,   238,   175,   182,   183,
    4549,   184,  4549,  4549,   185,   256,   190,   193,   194,   195,
     260,   197,   199,   200,  4549,   201,   202,  4549,  4549,  4549,
    4549,   203,   268,   205,   206,   272,   210,   216,   281,   221,
     227,  4383,   228,  4549,   229,   230,   231,   289,   232,   233,
     235,   236,   237,   239,   240,   242,   245,   287,   249,   250,
     288,   251,   252,  4549,   290,   253,   254,  4549,   255,   262,
     264,  4549,   265,  4549,   299,   294,   300,   301,   302,   284,
     293,  4549,   289,   320,   303,   304,   306,  4549,  4549,   309,
    4549,   310,   311,  4549,   312,   313,  4549,   314,  4549,   317,
     318,  4549,  4549,  4549,  4549,   319,   321,   323,   324,   325,
     326,   328,   329,   331,   333,   335,   337,   289,  4549,   338,
     369,   339,   344,   384,   345,   346, -1192, -1192, -1192, -1192,
    4549, -1192, -1192,   -24,   387,   261, -1192,  4383,   263,  -113,
    5506, -1192, -1192, -1192, -1192, -1192,   348,  1039,   350, -1192,
   -1192, -1192, -1192, -1192, -1192,   351,  1791, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192,   -29, -1192,   358, -1192, -1192, -1192,
   -1192,   362, -1192,   363,  4549, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192,  3055,  3221,   368,  4549, -1192, -1192,
    4549,  4549,  4549,   427,  4549,  4549,  4549,  4549, -1192, -1192,
    4549, -1192, -1192,  4549, -1192, -1192, -1192,  4549, -1192,  4549,
    4549, -1192,   305,   436, -1192, -1192, -1192, -1192,  4549, -1192,
   -1192, -1192,  4549, -1192, -1192,  4549,  4549,  4549,  4549, -1192,
    4549, -1192, -1192,  4549, -1192, -1192,  4549, -1192, -1192,   373,
   -1192,  4549, -1192, -1192, -1192,  4549,   429, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,  4549, -1192, -1192,  4549,
   -1192, -1192,  4549,  4549, -1192, -1192,  4549, -1192, -1192, -1192,
     376, -1192,  4549, -1192,  4549, -1192, -1192, -1192,  4549,  4549,
    4549,   432,  4549, -1192, -1192, -1192,  4549,  4549, -1192,  4549,
   -1192, -1192,  4549, -1192, -1192,  4549, -1192,  4549, -1192, -1192,
    4549,  4549,  4549,  4549, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,   438,  4549, -1192,  4549,
   -1192, -1192,  4549, -1192, -1192, -1192, -1192,   305,   421, -1192,
   -1192,  1039, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
    1039, -1192, -1192,  5360,  2616, -1192,  5360,   383, -1192,   389,
     390,   385,   391,   392,   393,   441,   396,   397, -1192,  4549,
     107,   457,   458,   457,   440,   440,   440,   406,   407,   408,
   -1192,  4549,   440,  3387,  4549,  4549,   409,   410,   440,   440,
     440,   411,   414, -1192,  4549,   440,   440,   415,   440, -1192,
     417,   416,   463,   475,   476,   423,  4549,   440, -1192, -1192,
   -1192,  3387,   425,   426,  4549,  4549,  4549,   431,  4549,   433,
     440,   440, -1192,   305,   428,  1039,   -64,  5576,   434, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
    4549,   472,   435,   437, -1192,  4549,  4549,   483,   492,  4549,
     440,   -24,   440,   440,  4549,   442,   443,   444,   446,   448,
     452,   496,   453,  3553,  4549,   455,   456,   460,   461,   462,
     464,   465, -1192,   479,   480,   481,   489,   490,   494,  3719,
   -1192,   498,  4549,   484,  4549,  4549,   500,   503,   504,  3885,
    4051,  4217,   497,   505,   506,   513,   514,   515,   517,   520,
     525,   526,   527, -1192, -1192,   516,   528, -1192, -1192,   530,
   -1192,  4549,   493, -1192, -1192, -1192, -1192,  4549,   531,  4549,
     584, -1192,   441, -1192,   533,   472, -1192,   534,   535,   541,
   -1192, -1192, -1192,  4549,   543, -1192,   548, -1192,   550,   558,
   -1192, -1192,   562,   565,   569, -1192,   570,   581,   582, -1192,
     583,   586, -1192, -1192,  4549,   626,   629, -1192,   592,   593,
     595,   597,   600, -1192, -1192,   601,   603,   609, -1192,   616,
   -1192,   621,   622, -1192, -1192, -1192, -1192,  4549, -1192,  4549,
     665, -1192,  4549,   472,   627,   630, -1192, -1192, -1192,   632,
   -1192,   633, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192,   636,  4549,  4549, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,   638, -1192,  4549,   440,
     676,   639, -1192,   641,   642, -1192, -1192,   644,   652,   653,
   -1192,   690,   483,   655, -1192, -1192,   656,   657, -1192,  4549,
     531, -1192, -1192, -1192,   658,   665,   660,   440, -1192,   661,
     662, -1192
  };

  const short
  ParserGen::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     7,     2,    79,     3,
     656,     4,   641,     5,     1,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,    10,
      11,    12,    13,    14,    15,     6,   109,   167,   169,   149,
     138,   170,   148,   145,   159,   168,   152,   146,   154,   141,
     163,   160,   161,   162,   166,   158,   156,   164,   143,   144,
     151,   139,   150,   153,   165,   157,   140,   147,   142,   155,
       0,    78,     0,   390,   111,   110,     0,     0,   117,    80,
      81,    82,    83,     0,     0,   116,    84,    85,    86,   115,
     136,   114,   655,     0,    70,    72,     0,    71,   137,   657,
     195,   263,   266,   171,   249,   173,   250,   270,   271,   262,
     265,   264,   172,   267,   196,   178,   211,   272,   174,   185,
     257,   260,   278,   279,   212,   227,   213,   228,   214,   215,
     216,   268,   197,   391,   640,   179,   282,   283,   198,   273,
     274,   199,   180,   181,   217,   275,   276,   229,   230,   280,
     281,   277,   218,   219,   220,   175,   200,   201,   202,   182,
     183,   231,   232,   221,   222,   203,   223,   204,   184,   285,
     284,   177,   176,   205,   269,   233,   234,   235,   237,   236,
     206,   238,   224,   251,   252,   253,   254,   255,   256,   259,
     207,   239,   208,   129,   132,   133,   134,   135,   131,   130,
     242,   240,   241,   243,   244,   245,   209,   258,   261,   186,
     187,   188,   189,   190,   191,   246,   192,   193,   248,   247,
     210,   194,   225,   226,   652,   703,   704,   705,   706,   707,
     708,     0,   642,   651,     0,   326,   325,   324,   322,   321,
     320,   314,   313,   312,   318,   317,   316,   311,   315,   319,
     323,    25,    20,    21,    22,    23,    26,    28,     0,    24,
       9,     0,     7,   328,   327,   287,   288,   289,   290,   291,
     292,   293,   294,   697,   700,   295,   286,   296,   297,   298,
     299,   300,   301,   302,   303,   304,   305,   306,   307,   308,
     309,   310,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   340,   341,   347,   348,   349,   342,   343,
     344,   345,   346,   692,   104,   693,   694,   695,   350,   384,
     352,   118,   355,   362,   363,   354,   353,   364,   372,   371,
     393,   435,   394,   395,   396,   397,   398,   399,   400,   401,
     402,   403,   409,   410,   411,   412,   413,   414,   415,   416,
     404,   405,   406,   407,   408,   426,   427,   428,   429,   430,
     431,   432,   433,   434,   436,   437,   438,   439,   440,   365,
     480,   481,   482,   374,   486,   487,   488,   489,   490,   491,
     492,   493,   369,   506,   507,   508,   373,   535,   536,   537,
     538,   541,   539,   540,   546,   548,   542,   543,   549,   547,
     544,   545,   509,   510,   511,   517,   526,   512,   513,   514,
     515,   516,   518,   519,   520,   521,   522,   523,   524,   525,
     527,   370,   674,   675,   676,   677,   678,   679,   680,   366,
     688,   689,   367,   709,   710,   711,   712,   713,   714,   715,
     368,   723,   724,   725,   726,   727,   728,   729,   730,   731,
     732,   120,   127,   128,   112,    90,    87,    88,    64,    63,
      60,    59,    62,    56,    55,    58,    48,    47,    50,    52,
      51,    54,     0,    49,    53,    57,    61,   661,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    65,
      66,    67,   663,    68,   658,   660,   665,   664,   662,   659,
     650,   649,   648,   647,   644,   643,   646,   645,     0,   653,
     654,    18,     0,     0,     0,     8,     0,     0,     0,     0,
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
       0,     0,     0,     0,     0,     0,   122,     0,     0,     0,
     392,     0,     0,     0,     0,   670,     0,    27,     0,    29,
       0,    69,     0,     0,   696,   698,   699,   701,     0,   379,
     351,     0,   356,   381,   357,   361,   382,     0,   360,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   350,   350,     0,     0,     0,
       0,     0,     0,   558,     0,     0,     0,     9,     0,   358,
       0,   359,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   497,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   615,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   615,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   615,     0,     0,
       0,     0,     0,     0,     0,     0,   383,   387,   388,   385,
       0,   389,   121,     0,   124,   113,    89,     0,     0,     0,
       0,    91,    93,    94,    92,    95,     0,     0,     0,   673,
     672,   669,   671,   637,   638,     0,     0,    30,    32,    33,
      34,    35,    31,    17,     0,   702,     0,   443,   473,   476,
     441,     0,   483,     0,     0,   494,   495,   472,   475,   474,
     442,   477,   444,   716,     0,     0,     0,     0,   467,   470,
       0,     0,     0,   550,     0,     0,     0,     0,   571,   573,
       0,   574,   576,     0,   580,   582,   478,     0,   717,     0,
       0,   446,     0,     0,   500,   447,   718,   719,     0,   583,
     585,   501,     0,   503,   504,     0,     0,     0,     0,   505,
       0,   577,   579,     0,   592,   594,     0,   595,   597,     0,
     448,     0,   450,   720,   721,     0,     0,   417,   418,   419,
     420,   421,   422,   423,   424,   425,     0,   604,   606,     0,
     607,   609,     0,     0,   586,   588,     0,   722,   460,   459,
       0,   484,     0,   479,     0,   623,   624,   625,     0,     0,
       0,     0,     0,   601,   603,   683,     0,     0,   686,     0,
     466,   469,     0,   377,   378,     0,   463,     0,   629,   630,
       0,     0,     0,     0,   468,   471,   738,   739,   740,   741,
     742,   743,   635,   744,   745,   636,     0,     0,   746,     0,
     589,   591,     0,   598,   600,   386,   123,     0,     0,   108,
      96,     0,    90,   105,    98,   100,   103,   102,   101,   666,
       0,   667,   639,     0,     0,    74,     0,     0,   380,     0,
       0,     0,     0,     0,     0,   733,     0,     0,   559,     0,
     556,   529,   564,   529,   531,   531,   531,     0,     0,     0,
     498,     0,   531,     0,   610,   610,     0,     0,   531,   531,
     531,     0,     0,   616,     0,   531,   531,     0,   531,   350,
       0,     0,   620,     0,     0,     0,     0,   531,   350,   350,
     350,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     531,   531,   125,     0,     0,     0,     0,     0,     0,    77,
      73,    75,    76,    19,   681,   682,   375,   528,   496,   690,
       0,   735,     0,     0,   551,     0,     0,   552,   562,     0,
     531,     0,   531,   531,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   611,     0,     0,     0,     0,     0,
       0,     0,   691,     0,     0,     0,     0,     0,     0,     0,
     485,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   126,   119,     0,    91,    97,    99,     0,
     734,     0,     0,   453,   454,   561,   557,     0,   566,     0,
       0,   530,   733,   565,     0,   735,   532,     0,     0,     0,
     445,   457,   458,     0,     0,   376,     0,   612,     0,     0,
     455,   456,     0,     0,     0,   449,     0,     0,     0,   451,
       0,     0,   461,   621,     0,     0,     0,   462,     0,     0,
       0,     0,     0,   628,   631,     0,     0,     0,   464,     0,
     465,     0,     0,   107,   106,   668,   736,     0,   553,     0,
     554,   563,     0,   735,     0,     0,   572,   575,   581,     0,
     584,     0,   613,   614,   578,   593,   596,   617,   605,   608,
     587,   452,     0,     0,     0,   618,   602,   684,   685,   687,
     632,   633,   634,   619,   590,   599,     0,   567,     0,   531,
     556,     0,   570,     0,     0,   502,   622,     0,     0,     0,
     555,     0,   552,     0,   534,   499,     0,     0,   737,     0,
     566,   533,   627,   626,     0,   554,     0,   531,   568,     0,
       0,   569
  };

  const short
  ParserGen::yypgoto_[] =
  {
   -1192, -1192, -1192,   482,   767, -1192, -1192, -1192, -1192,   -20,
   -1192, -1192, -1192, -1192, -1192, -1192,    95, -1005,  -635,   241,
     -14, -1192, -1192,  -297,    -4, -1192, -1192, -1192, -1192,  -281,
    -364, -1192, -1192, -1192,  -363, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,    13, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192,    14, -1192,    -5, -1192,   -70, -1192, -1192,   -51,
     -38,   -25,   -16,    -6,   -60,    11,   -74,    27,    37,    46,
      50,    62,    19,    25,     4,    31,  -633,   685,  -676,   -72,
   -1192,   179, -1192,  -360,   -76,   336,   150, -1192,   -85,  -102,
    5276,  5194, -1192, -1192, -1192,    15, -1192,  -850, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,  -307,  -818, -1192, -1192,
   -1192, -1192,  -561,  -572,  -546, -1192, -1192, -1192, -1192,  -565,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192,  -309, -1192, -1192,  -766, -1192,
   -1192, -1192, -1192,  -510, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192, -1192, -1192,   671,  -554,
   -1192, -1192, -1192, -1192,   124, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192, -1192,  -482, -1192, -1192, -1192,
   -1192, -1192, -1192,   257, -1192, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192,  -441, -1191, -1192, -1192, -1192, -1192, -1192,
   -1192, -1192, -1192, -1192, -1192
  };

  const short
  ParserGen::yydefgoto_[] =
  {
       0,     5,     7,    16,   775,    27,    28,    29,    30,  1035,
      31,    32,    33,    34,   512,   649,   857,   858,   477,  1043,
     651,   860,  1044,  1045,     9,    17,    79,    80,   456,   638,
     841,   842,  1036,  1117,  1037,   843,    81,   844,   845,    82,
      83,   637,    84,   225,    86,    87,   636,   834,  1028,  1114,
      88,   226,   227,    97,    98,   228,   292,   293,   294,   295,
     296,   297,   298,   299,   300,   301,   302,   303,   304,   305,
     306,   307,   308,   309,   310,   311,   312,   320,   518,   660,
     663,   700,   664,   322,   323,   676,   726,   324,   325,   666,
     667,   326,   634,   829,   830,   229,   230,   643,   327,   328,
     329,   330,   331,   332,   333,   334,   335,   336,   337,   338,
     339,   340,   341,   342,   343,   344,   345,   346,   347,   348,
     349,   350,   351,   352,   353,   354,   355,   356,   357,   358,
     359,   360,   361,   362,   363,   364,   365,   366,   367,   368,
     369,   370,   371,   372,   373,   374,   375,   376,   913,   377,
     378,   379,   380,   381,   382,   383,  1140,  1145,   384,   385,
     386,  1060,  1208,  1309,  1137,   893,  1138,  1210,  1142,  1270,
     387,   388,   389,   390,   391,   392,   393,   394,   395,   396,
     397,   398,   399,   400,   401,  1155,   402,   403,   946,   404,
     405,   406,  1173,   776,   407,   408,   409,   410,   411,   412,
     413,   414,   415,   416,   417,   418,   419,   420,   855,   509,
      13,    19,   510,   231,   232,    11,    18,    99,   494,   495,
     496,   497,   498,   644,   645,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   314,   315,   316,   516,
     317,   517,   657,   233,   432,   433,   434,   435,   436,   437,
     438,   439,   440,  1131,  1202,   441,   442,   443,   444,   445,
     446,   447,   448,   449,   450
  };

  const short
  ParserGen::yytable_[] =
  {
     321,   251,   832,   453,    96,   259,  1046,   452,   493,   884,
     885,   493,    90,   859,    90,   859,   981,   492,   256,   486,
     492,   837,   486,   478,  1275,   254,   478,   263,   264,   254,
      85,    89,    91,   484,   655,   836,   484,   853,  1119,   837,
     252,  1122,   479,     6,   252,   479,   253,   238,   239,   240,
     253,  1016,   255,  1032,     8,   480,   255,    10,   480,    12,
     838,     1,     2,     3,     4,   265,   266,   839,   481,   500,
     501,   481,   267,    14,   502,   503,    15,   482,   838,   854,
     482,    35,  1311,   777,   778,   839,   234,   483,   849,   850,
     483,   257,   284,    20,    21,    22,    23,    24,    25,    26,
     258,   262,   504,   505,   485,   260,   454,   485,   513,   268,
     269,   514,   635,   506,   507,   511,   318,   672,   270,   271,
     487,   748,   749,   487,   646,   674,   840,   864,   750,   272,
     488,   675,   685,   488,  1135,  -560,  -560,   686,  1136,   489,
     833,   887,   489,   490,   840,   863,   490,   687,   691,   867,
     692,   275,   710,   712,   713,   491,   724,   727,   491,   665,
     665,   665,   728,   868,   508,   751,   752,   729,   665,   665,
     665,   276,   665,   665,   753,   754,   865,   730,   869,   665,
     665,   286,   741,   249,   870,   755,   743,   701,   701,   701,
     665,   763,   872,   767,  1046,   665,   875,   771,   665,   876,
    1026,   701,   877,   773,   781,   886,   787,   756,   665,   701,
     701,   701,   788,   665,   790,   665,   793,   796,   798,   801,
     701,   701,   802,   701,   803,   804,   665,   665,   818,   878,
     879,   665,   880,   881,   882,   883,   888,   889,   892,   701,
     894,   895,   896,   897,   898,   665,   665,  1146,  1147,   665,
     899,   900,   901,   902,  1152,   903,   904,   665,   665,   939,
    1159,  1160,  1161,   905,   906,   908,   911,  1165,  1166,   912,
    1168,   914,   701,   701,   915,   916,   917,   918,   919,  1178,
     920,   921,   923,   924,   929,   930,   931,   932,   861,   933,
     861,   934,  1191,  1192,   235,   236,   237,   935,   936,   238,
     239,   240,   937,   945,   956,   959,   978,   963,   938,   940,
     942,   943,   944,   947,   948,   979,   949,   950,   951,   974,
     952,   953,  1212,   954,  1214,  1215,   955,   241,   242,   243,
     957,   958,   960,   961,   964,   965,   967,   982,   244,   245,
     246,  1029,    36,   968,    37,   969,   971,    38,    39,    40,
      41,    42,    43,    44,    45,  1030,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
     973,   975,   976,   977,   983,   984,  1019,   985,   847,    70,
     988,   990,   991,   993,   994,   996,   265,   266,   998,   999,
    1004,  1022,  1005,   267,  1006,  1007,  1008,  1009,   859,  1010,
    1011,   859,  1012,  1169,  1013,    71,  1014,  1027,  1015,  1018,
    1020,    72,  1179,  1180,  1181,  1021,  1023,  1024,  1031,  1039,
      73,  1041,  1042,   247,   248,   249,   250,   671,  1048,   673,
     268,   269,  1049,  1050,   653,   702,   705,   708,  1054,   270,
     271,  1059,  1071,  1081,  1084,   677,  1090,  1096,   642,   722,
     272,  1113,    74,  1108,  1123,  1126,    75,   734,   737,   740,
    1124,  1125,  1127,  1128,  1129,  1130,  1132,  1133,   759,   762,
    1139,   766,   275,  1144,  1141,   716,  1148,  1149,  1150,  1157,
    1158,  1321,  1162,   652,  1163,  1167,  1171,   785,  1170,  1172,
    1174,  1175,   276,  1176,   772,  1183,  1184,  1201,  1213,  1194,
      76,  1188,    90,  1190,  1199,  1207,  1203,   254,  1204,  1339,
    1209,  1223,  1244,  1217,  1218,  1219,    77,  1220,    78,  1221,
     822,   825,   252,  1222,  1224,  1228,  1229,  1267,   253,   799,
     800,  1230,  1231,  1232,   255,  1233,  1234,   807,   808,   809,
     810,   811,   812,   813,   814,   815,   816,   493,   493,   819,
    1235,  1236,  1237,   493,  1269,   493,   492,   492,   486,   486,
    1238,  1239,   478,   478,   486,  1240,   486,  1225,   478,  1242,
     478,  1247,   484,   484,  1248,  1249,  1253,  1254,   484,   866,
     484,   479,   479,  1255,  1256,  1257,  1263,   479,  1258,   479,
     871,  1259,   873,   874,   480,   480,  1260,  1261,  1262,  1264,
     480,  1265,   480,  1272,  1274,  1276,  1277,   481,   481,   890,
     891,   848,  1278,   481,  1280,   481,   482,   482,  1281,    90,
     642,  1282,   482,   835,   482,   846,   483,   483,   907,  1283,
     909,   910,   483,  1284,   483,   254,  1285,   827,   828,   831,
    1286,  1287,   922,   485,   485,   925,   926,   927,   928,   485,
     252,   485,  1288,  1289,  1290,  1293,   253,  1291,  1294,   487,
     487,   941,   255,  1295,  1296,   487,  1297,   487,  1298,   488,
     488,  1299,  1300,   861,  1301,   488,   861,   488,   489,   489,
    1302,   962,   490,   490,   489,   966,   489,  1303,   490,   970,
     490,   972,  1304,  1305,   491,   491,  1308,  1136,  1312,   980,
     491,  1313,   491,  1314,  1315,   986,   987,  1316,   989,  1319,
    1323,   992,  1324,  1325,   995,  1326,   997,   704,   707,  1000,
    1001,  1002,  1003,  1327,  1328,  1329,  1331,  1332,  1333,  1336,
     721,  1338,  1340,  1341,   515,   862,  1017,  1121,   733,   736,
     739,  1116,  1196,   650,  1198,   313,  1143,   795,  1025,   758,
     761,  1330,   765,  1337,  1322,  1335,  1156,   499,   852,   457,
    1038,  1273,     0,     0,   658,     0,     0,     0,   784,  1033,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   261,     0,     0,     0,     0,     0,     0,
       0,     0,  1051,     0,     0,     0,     0,     0,     0,     0,
       0,   821,   824,     0,     0,  1055,     0,     0,  1056,  1057,
    1058,     0,  1061,  1062,  1063,  1064,     0,  1040,  1065,     0,
       0,  1066,     0,     0,     0,  1067,     0,  1068,  1069,     0,
       0,     0,  1070,   451,   254,     0,  1072,     0,     0,     0,
    1073,   254,     0,  1074,  1075,  1076,  1077,     0,  1078,   252,
       0,  1079,     0,     0,  1080,   253,   252,   681,  1047,  1082,
     684,   255,   253,  1083,     0,     0,     0,     0,   255,     0,
       0,     0,     0,     0,  1085,     0,     0,  1086,   711,     0,
    1087,  1088,     0,     0,  1089,   718,   719,     0,   723,   725,
    1091,     0,  1092,     0,     0,     0,  1093,  1094,  1095,     0,
    1097,     0,   745,   746,  1098,  1099,     0,  1100,     0,     0,
    1101,   768,     0,  1102,     0,  1103,     0,     0,  1104,  1105,
    1106,  1107,     0,     0,     0,     0,   786,     0,     0,   789,
       0,     0,     0,   794,     0,  1109,     0,  1110,     0,     0,
    1111,     0,     0,     0,     0,     0,     0,  1112,   493,     0,
       0,   493,     0,     0,     0,     0,     0,     0,     0,   486,
       0,     0,   486,   478,     0,     0,   478,     0,     0,     0,
       0,     0,     0,   484,     0,     0,   484,  1134,     0,     0,
       0,     0,   479,     0,     0,   479,     0,     0,     0,  1151,
       0,  1153,  1154,  1154,     0,   480,     0,     0,   480,     0,
       0,  1115,  1164,     0,     0,     0,     0,     0,   481,     0,
    1118,   481,     0,     0,  1177,     0,     0,   482,     0,  1182,
     482,     0,  1185,  1186,  1187,   254,  1189,   483,     0,     0,
     483,     0,     0,  1193,   254,     0,     0,  1038,     0,     0,
     252,     0,     0,     0,   485,     0,   253,   485,  1200,   252,
       0,     0,   255,  1205,  1206,   253,     0,  1211,     0,     0,
     487,   255,  1216,   487,     0,     0,     0,     0,     0,     0,
     488,  1226,  1227,   488,     0,     0,     0,     0,     0,   489,
       0,     0,   489,   490,     0,  1195,   490,     0,     0,     0,
    1243,     0,  1245,  1246,     0,   491,     0,     0,   491,     0,
     235,   236,   237,     0,     0,   238,   239,   240,     0,   254,
       0,   254,     0,     0,     0,     0,     0,     0,     0,  1266,
       0,     0,     0,     0,   252,  1268,   252,  1271,     0,     0,
     253,     0,   253,   241,   242,   243,   255,     0,   255,     0,
       0,  1279,     0,     0,   244,   245,   246,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1292,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1306,     0,  1307,     0,     0,
    1310,   313,     0,     0,   662,   662,   662,     0,     0,     0,
       0,     0,     0,   662,   662,   662,     0,   662,   662,     0,
       0,  1317,  1318,     0,   662,   662,     0,     0,     0,     0,
       0,     0,   699,   699,   699,   662,  1320,     0,     0,     0,
     662,     0,     0,   662,     0,     0,   699,     0,     0,   247,
     248,   249,   250,   662,   699,   699,   699,  1334,   662,     0,
     662,     0,     0,     0,     0,   699,   699,     0,   699,     0,
       0,   662,   662,     0,     0,     0,   662,     0,     0,     0,
       0,     0,     0,     0,   699,     0,     0,     0,     0,     0,
     662,   662,     0,     0,   662,     0,     0,     0,     0,     0,
       0,     0,   662,   662,     0,   688,     0,     0,     0,     0,
     693,   694,   695,   696,   698,   703,   706,   699,   699,     0,
       0,     0,     0,   715,     0,     0,     0,     0,   720,     0,
       0,     0,     0,     0,     0,     0,   732,   735,   738,     0,
       0,     0,     0,   313,     0,   747,     0,   757,   760,     0,
     764,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   779,   780,     0,   782,   783,     0,     0,     0,
       0,     0,   313,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   817,     0,     0,   820,
     823,     0,     0,     0,     0,     0,     0,     0,   100,   101,
     102,   103,   104,   105,   106,    37,   107,   108,    38,    39,
      40,    41,    42,    43,    44,    45,   313,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,   109,   110,   111,   112,   113,     0,     0,   114,   115,
       0,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,     0,     0,     0,   131,
     132,     0,     0,     0,   133,     0,   134,   135,   136,   137,
       0,   138,     0,   139,   140,   141,     0,     0,   142,   143,
     144,    73,   145,     0,   146,   147,   148,   149,   150,     0,
       0,     0,   151,   152,   153,   154,   155,   156,   157,   158,
       0,     0,   313,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,     0,   169,   170,   171,   172,   173,   174,
       0,     0,   175,   176,   177,   178,   179,   180,   181,     0,
       0,   182,   183,   184,   185,   186,   187,   188,   189,   190,
       0,   191,   192,   193,   194,   195,   196,   197,   198,   199,
       0,     0,   200,   201,   202,   203,   204,   205,   206,   207,
     208,     0,     0,   209,   210,   211,   212,   213,   214,   215,
     216,   217,   218,   219,   220,   221,   222,     0,   223,    78,
     224,   519,   520,   521,   522,   523,   524,   525,    37,   526,
     527,    38,    39,    40,    41,    42,    43,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,   528,   529,   530,   531,   532,     0,
       0,   533,   534,     0,   535,   536,   537,   538,   539,   540,
     541,   542,   543,   544,   545,   546,   547,   548,   549,     0,
       0,     0,   550,   551,     0,     0,     0,   639,     0,     0,
     552,   553,   554,     0,   555,     0,   556,   557,   558,     0,
       0,   559,   560,   561,   640,   562,     0,   563,   564,   565,
     566,   567,     0,     0,     0,   568,   569,   570,   571,   572,
     573,   574,   575,     0,     0,     0,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,     0,   586,   587,   588,
     589,   590,   591,     0,     0,   592,   593,   594,   595,   596,
     597,   598,     0,     0,   599,   600,   601,   602,   603,   604,
     605,   606,   641,     0,   608,   609,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   610,   611,   612,   613,   614,
     615,   616,   617,   618,     0,     0,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   629,   630,   631,   632,
       0,   633,    94,    95,   519,   520,   521,   522,   523,   524,
     525,    37,   526,   527,    38,    39,    40,    41,    42,    43,
      44,    45,     0,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,   528,   529,   530,
     531,   532,     0,     0,   533,   534,     0,   535,   536,   537,
     538,   539,   540,   541,   542,   543,   544,   545,   546,   547,
     548,   549,     0,     0,     0,   550,   551,     0,     0,     0,
       0,     0,     0,   552,   553,   554,     0,   555,     0,   556,
     557,   558,     0,     0,   559,   560,   561,   640,   562,     0,
     563,   564,   565,   566,   567,     0,     0,     0,   568,   569,
     570,   571,   572,   573,   574,   575,     0,     0,     0,   576,
     577,   578,   579,   580,   581,   582,   583,   584,   585,     0,
     586,   587,   588,   589,   590,   591,     0,     0,   592,   593,
     594,   595,   596,   597,   598,     0,     0,   599,   600,   601,
     602,   603,   604,   605,   606,   607,     0,   608,   609,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   610,   611,
     612,   613,   614,   615,   616,   617,   618,     0,     0,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   629,
     630,   631,   632,     0,   633,    94,    95,   100,   101,   102,
     103,   104,   105,   106,    37,   107,   108,    38,    39,    40,
      41,    42,    43,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
     109,   110,   111,   112,   113,     0,     0,   114,   115,     0,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   129,   130,     0,     0,     0,   131,   132,
       0,     0,     0,   133,     0,   656,   135,   136,   137,     0,
     138,     0,   139,   140,   141,     0,     0,   142,   143,   144,
      73,   145,     0,   146,   147,   148,   149,   150,     0,     0,
       0,   151,   152,   153,   154,   155,   156,   157,   158,     0,
       0,     0,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,     0,   169,   170,   171,   172,   173,   174,     0,
       0,   175,   176,   177,   178,   179,   180,   181,     0,     0,
     182,   183,   184,   185,   186,   187,   188,   189,   190,     0,
     191,   192,   193,   194,   195,   196,   197,   198,   199,     0,
       0,   200,   201,   202,   203,   204,   205,   206,   207,   208,
       0,     0,   209,   210,   211,   212,   213,   214,   215,   216,
     217,   218,   219,   220,   221,   222,     0,   223,    78,   519,
     520,   521,   522,   523,   524,   525,     0,   526,   527,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   528,   529,   530,   531,   532,     0,     0,   533,
     534,     0,   535,   536,   537,   538,   539,   540,   541,   542,
     543,   544,   545,   546,   547,   548,   549,     0,     0,     0,
     550,   551,     0,     0,     0,     0,     0,     0,   552,   553,
     554,     0,   555,     0,   556,   557,   558,     0,     0,   559,
     560,   561,     0,   562,     0,   563,   564,   565,   566,   567,
       0,     0,     0,   568,   569,   570,   571,   572,   573,   574,
     575,     0,     0,     0,   576,   577,   578,   579,   580,   581,
     582,   583,   584,   585,     0,   586,   587,   588,   589,   590,
     591,     0,     0,   592,   593,   594,   595,   596,   597,   598,
       0,     0,   599,   600,   601,   602,   603,   604,   605,   606,
     607,     0,   608,   609,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   610,   611,   612,   613,   614,   615,   616,
     617,   618,     0,     0,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,    37,   633,
       0,    38,    39,    40,    41,    42,    43,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    92,
       0,     0,     0,    37,     0,     0,    38,    39,    40,    41,
      42,    43,    44,    45,    93,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   647,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   648,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,    94,    95,    38,    39,    40,    41,    42,    43,
      44,    45,     0,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   851,     0,     0,     0,    37,    94,    95,    38,
      39,    40,    41,    42,    43,    44,    45,   640,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1120,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   640,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,    94,    95,    38,    39,    40,
      41,    42,    43,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
       0,     0,     0,     0,   263,   264,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   235,   236,   237,     0,     0,   238,
     239,   240,     0,   654,     0,   826,     0,     0,     0,     0,
      94,    95,     0,     0,   265,   266,     0,     0,     0,     0,
      73,   267,     0,     0,     0,     0,     0,   241,   242,   243,
       0,     0,     0,     0,     0,     0,     0,     0,   244,   245,
     246,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,   269,
       0,     0,     0,     0,     0,     0,     0,   270,   271,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   272,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   273,   274,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     275,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    78,     0,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   247,   248,   249,   250,   289,   290,   291,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,   236,   237,     0,     0,   238,   239,   240,     0,   659,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     265,   266,     0,     0,     0,     0,     0,   267,     0,     0,
       0,     0,     0,   241,   242,   243,     0,     0,     0,     0,
       0,     0,     0,     0,   244,   245,   246,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,   270,   271,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   272,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   318,   319,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   275,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,   288,   247,
     248,   249,   250,   289,   290,   291,   263,   264,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   235,   236,   237,     0,
       0,   238,   239,   240,     0,  1052,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,   266,     0,     0,
       0,     0,     0,   267,     0,     0,     0,     0,     0,   241,
     242,   243,     0,     0,     0,     0,     0,     0,     0,     0,
     244,   245,   246,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     268,   269,     0,     0,     0,     0,     0,     0,     0,   270,
     271,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     272,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     318,   319,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   275,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   287,   288,   247,   248,   249,   250,   289,
     290,   291,   263,   264,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   235,   236,   237,     0,     0,   238,   239,   240,
       0,  1053,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,   266,     0,     0,     0,     0,     0,   267,
       0,     0,     0,     0,     0,   241,   242,   243,     0,     0,
       0,     0,     0,     0,     0,     0,   244,   245,   246,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   268,   269,     0,     0,
       0,     0,     0,     0,     0,   270,   271,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   272,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   318,   319,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   275,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   287,
     288,   247,   248,   249,   250,   289,   290,   291,   263,   264,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   235,   236,
     237,     0,     0,   238,   239,   240,     0,  1126,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,   266,
       0,     0,     0,     0,     0,   267,     0,     0,     0,     0,
       0,   241,   242,   243,     0,     0,     0,     0,     0,     0,
       0,     0,   244,   245,   246,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   268,   269,     0,     0,     0,     0,     0,     0,
       0,   270,   271,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   272,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   318,   319,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   275,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   247,   248,   249,
     250,   289,   290,   291,   263,   264,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   235,   236,   237,     0,     0,   238,
     239,   240,     0,  1225,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,     0,     0,     0,     0,
       0,   267,     0,     0,     0,     0,     0,   241,   242,   243,
       0,     0,     0,     0,     0,     0,     0,     0,   244,   245,
     246,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,   269,
       0,     0,     0,     0,     0,     0,     0,   270,   271,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   272,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   318,   319,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     275,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   247,   248,   249,   250,   289,   290,   291,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,   236,   237,     0,     0,   238,   239,   240,     0,  1241,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     265,   266,     0,     0,     0,     0,     0,   267,     0,     0,
       0,     0,     0,   241,   242,   243,     0,     0,     0,     0,
       0,     0,     0,     0,   244,   245,   246,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,   270,   271,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   272,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   318,   319,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   275,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,   288,   247,
     248,   249,   250,   289,   290,   291,   263,   264,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   235,   236,   237,     0,
       0,   238,   239,   240,     0,  1250,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,   266,     0,     0,
       0,     0,     0,   267,     0,     0,     0,     0,     0,   241,
     242,   243,     0,     0,     0,     0,     0,     0,     0,     0,
     244,   245,   246,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     268,   269,     0,     0,     0,     0,     0,     0,     0,   270,
     271,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     272,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     318,   319,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   275,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   287,   288,   247,   248,   249,   250,   289,
     290,   291,   263,   264,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   235,   236,   237,     0,     0,   238,   239,   240,
       0,  1251,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,   266,     0,     0,     0,     0,     0,   267,
       0,     0,     0,     0,     0,   241,   242,   243,     0,     0,
       0,     0,     0,     0,     0,     0,   244,   245,   246,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   268,   269,     0,     0,
       0,     0,     0,     0,     0,   270,   271,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   272,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   318,   319,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   275,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   287,
     288,   247,   248,   249,   250,   289,   290,   291,   263,   264,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   235,   236,
     237,     0,     0,   238,   239,   240,     0,  1252,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,   266,
       0,     0,     0,     0,     0,   267,     0,     0,     0,     0,
       0,   241,   242,   243,     0,     0,     0,     0,     0,     0,
       0,     0,   244,   245,   246,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   268,   269,     0,     0,     0,     0,     0,     0,
       0,   270,   271,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   272,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   318,   319,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   275,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   247,   248,   249,
     250,   289,   290,   291,   263,   264,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   235,   236,   237,     0,     0,   238,
     239,   240,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,     0,     0,     0,     0,
       0,   267,     0,     0,     0,     0,     0,   241,   242,   243,
       0,     0,     0,     0,     0,     0,     0,     0,   244,   245,
     246,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,   269,
       0,     0,     0,     0,     0,     0,     0,   270,   271,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   272,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   273,   274,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     275,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   247,   248,   249,   250,   289,   290,   291,
     263,   264,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,   236,   237,     0,     0,   238,   239,   240,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     265,   266,     0,     0,     0,     0,     0,   267,     0,     0,
       0,     0,     0,   241,   242,   243,     0,     0,     0,     0,
       0,     0,     0,     0,   244,   245,   246,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   268,   269,     0,     0,     0,     0,
       0,     0,     0,   270,   271,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   272,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   318,   319,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   275,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   276,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,   288,   247,
     248,   249,   250,   289,   290,   291,   263,   264,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   235,   236,   237,     0,
       0,   238,   239,   240,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,   266,     0,     0,
       0,     0,     0,   267,     0,     0,     0,     0,     0,   241,
     242,   243,     0,     0,     0,     0,     0,     0,     0,     0,
     244,   245,   246,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     268,   269,     0,     0,     0,     0,     0,     0,     0,   270,
     271,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     272,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     661,   319,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   275,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   287,   288,   247,   248,   249,   250,   289,
     290,   291,   263,   264,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   235,   236,   237,     0,     0,   238,   239,   240,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,   266,     0,     0,     0,     0,     0,   267,
       0,     0,     0,     0,     0,   241,   242,   243,     0,     0,
       0,     0,     0,     0,     0,     0,   244,   245,   246,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   268,   269,     0,     0,
       0,     0,     0,     0,     0,   270,   271,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   272,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   661,   697,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   275,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   287,
     288,   247,   248,   249,   250,   289,   290,   291,   263,   264,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   235,   236,
     237,     0,     0,   238,   239,   240,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,   266,
       0,     0,     0,     0,     0,   267,     0,     0,     0,     0,
       0,   241,   242,   243,     0,     0,     0,     0,     0,     0,
       0,     0,   244,   245,   246,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   268,   269,     0,     0,     0,     0,     0,     0,
       0,   270,   271,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   272,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   455,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   275,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   247,   248,   249,
     250,   289,   290,   291,   458,   459,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   460,   461,   462,     0,     0,   463,
     464,   465,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,     0,     0,     0,     0,
       0,   267,     0,     0,     0,     0,     0,   466,   467,   468,
       0,     0,     0,     0,     0,     0,     0,     0,   469,   470,
     471,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   268,   269,
       0,     0,     0,     0,     0,     0,     0,   270,   271,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   272,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   318,   472,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     275,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     276,   458,   459,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   473,   474,   475,   476,   289,   290,   291,
       0,   460,   461,   462,     0,     0,   463,   464,   465,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   265,   266,     0,     0,     0,     0,     0,   267,     0,
       0,     0,     0,     0,   466,   467,   468,     0,     0,     0,
       0,     0,     0,     0,     0,   469,   470,   471,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   268,   269,     0,     0,     0,
       0,     0,     0,     0,   270,   271,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   272,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   318,   856,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   275,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   276,     0,     0,
     279,   280,   281,   282,   283,   284,   285,   286,   287,   288,
     473,   474,   475,   476,   289,   290,   291,   235,   236,   237,
       0,     0,   238,   239,   240,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   265,   266,     0,
       0,     0,     0,     0,   267,     0,     0,     0,     0,     0,
     241,   242,   243,     0,     0,     0,     0,     0,     0,     0,
       0,   244,   245,   246,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   268,   269,     0,     0,     0,     0,   235,   236,   237,
     270,   271,   238,   239,   240,     0,  1197,     0,     0,     0,
       0,   272,     0,     0,     0,     0,     0,   265,   266,     0,
       0,  1034,     0,     0,   267,     0,     0,     0,     0,     0,
     241,   242,   243,   275,     0,     0,     0,     0,     0,     0,
       0,   244,   245,   246,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   276,     0,     0,     0,     0,     0,     0,
       0,   268,   269,   668,   668,   668,   247,   248,   249,   250,
     270,   271,   668,   668,   668,     0,   668,   668,     0,     0,
       0,   272,     0,   668,   668,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   668,     0,     0,     0,     0,   668,
       0,     0,   668,   275,     0,     0,     0,     0,     0,     0,
       0,     0,   668,     0,     0,     0,     0,   668,     0,   668,
       0,     0,     0,   276,     0,     0,     0,     0,     0,     0,
     668,   668,     0,     0,     0,   668,   247,   248,   249,   250,
       0,     0,     0,     0,     0,     0,   669,   670,     0,   668,
     668,     0,     0,   668,   678,   679,   680,     0,   682,   683,
       0,   668,   668,     0,     0,   689,   690,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   709,     0,     0,     0,
       0,   714,     0,     0,   717,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   731,     0,     0,     0,     0,   742,
       0,   744,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   769,   770,     0,     0,     0,   774,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   791,   792,     0,     0,   797,     0,     0,     0,     0,
       0,     0,     0,   805,   806
  };

  const short
  ParserGen::yycheck_[] =
  {
      72,    21,   635,    77,    18,    25,   856,    77,    93,   685,
     686,    96,    17,   648,    19,   650,   782,    93,    22,    93,
      96,    85,    96,    93,  1215,    21,    96,    51,    52,    25,
      17,    17,    17,    93,   516,    81,    96,   135,  1043,    85,
      21,  1046,    93,   165,    25,    96,    21,    76,    77,    78,
      25,   817,    21,   166,   166,    93,    25,   166,    96,   166,
     124,   217,   218,   219,   220,    91,    92,   131,    93,    71,
      72,    96,    98,     0,    76,    77,   166,    93,   124,   177,
      96,    80,  1273,   593,   594,   131,   166,    93,   642,   643,
      96,   166,   205,   158,   159,   160,   161,   162,   163,   164,
     166,    81,   104,   105,    93,   166,   165,    96,    42,   135,
     136,    15,    10,   115,   116,    81,   165,   165,   144,   145,
      93,    91,    92,    96,   121,   165,   190,    37,    98,   155,
      93,   165,   165,    96,    27,    28,    29,   165,    31,    93,
      20,    25,    96,    93,   190,    81,    96,   165,   165,    81,
     165,   177,   165,   165,   165,    93,   165,   165,    96,   519,
     520,   521,   165,    81,   166,   135,   136,   165,   528,   529,
     530,   197,   532,   533,   144,   145,   658,   165,    81,   539,
     540,   207,   165,   212,    81,   155,   165,   547,   548,   549,
     550,   165,    81,   165,  1044,   555,    81,   165,   558,    81,
     833,   561,    81,   165,   165,   687,   165,   177,   568,   569,
     570,   571,   165,   573,   165,   575,   165,   165,   165,   165,
     580,   581,   165,   583,   165,   165,   586,   587,   165,    81,
      81,   591,    81,    81,    81,    81,    81,    81,    19,   599,
      18,    17,    17,    17,    81,   605,   606,  1065,  1066,   609,
      81,    17,    81,    81,  1072,    17,    81,   617,   618,   741,
    1078,  1079,  1080,    81,    81,    81,    81,  1085,  1086,    13,
    1088,    81,   632,   633,    81,    81,    81,    17,    81,  1097,
      81,    81,    81,    81,    81,    17,    81,    81,   648,    17,
     650,    81,  1110,  1111,    71,    72,    73,    81,    17,    76,
      77,    78,    81,    14,    17,    17,    22,    17,    81,    81,
      81,    81,    81,    81,    81,    22,    81,    81,    81,    25,
      81,    81,  1140,    81,  1142,  1143,    81,   104,   105,   106,
      81,    81,    81,    81,    81,    81,    81,    17,   115,   116,
     117,    80,     8,    81,    10,    81,    81,    13,    14,    15,
      16,    17,    18,    19,    20,   837,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      81,    81,    81,    81,    81,    81,    17,    81,   165,    55,
      81,    81,    81,    81,    81,    81,    91,    92,    81,    81,
      81,    17,    81,    98,    81,    81,    81,    81,  1043,    81,
      81,  1046,    81,  1089,    81,    81,    81,    30,    81,    81,
      81,    87,  1098,  1099,  1100,    81,    81,    81,   165,    81,
      96,    81,    81,   210,   211,   212,   213,   522,    80,   524,
     135,   136,    80,    80,   514,   547,   548,   549,    80,   144,
     145,    24,    16,    80,    25,   527,    80,    25,   472,   561,
     155,    40,   128,    25,    81,    80,   132,   569,   570,   571,
      81,    81,    81,    81,    81,    34,    80,    80,   580,   581,
      23,   583,   177,    43,    26,   557,    80,    80,    80,    80,
      80,  1309,    81,   513,    80,    80,    80,   599,    81,    36,
      25,    25,   197,    80,   589,    80,    80,    35,  1141,    81,
     176,    80,   517,    80,    80,    32,    81,   513,    81,  1337,
      28,    25,    38,    81,    81,    81,   192,    81,   194,    81,
     632,   633,   513,    81,    81,    80,    80,    44,   513,   611,
     612,    81,    81,    81,   513,    81,    81,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   642,   643,   631,
      81,    81,    81,   648,    33,   650,   642,   643,   642,   643,
      81,    81,   642,   643,   648,    81,   650,    80,   648,    81,
     650,    81,   642,   643,    81,    81,    81,    81,   648,   661,
     650,   642,   643,    80,    80,    80,    80,   648,    81,   650,
     672,    81,   674,   675,   642,   643,    81,    81,    81,    81,
     648,    81,   650,    29,    81,    81,    81,   642,   643,   691,
     692,   641,    81,   648,    81,   650,   642,   643,    80,   634,
     644,    81,   648,   637,   650,   639,   642,   643,   710,    81,
     712,   713,   648,    81,   650,   641,    81,   634,   634,   634,
      81,    81,   724,   642,   643,   727,   728,   729,   730,   648,
     641,   650,    81,    81,    81,    39,   641,    81,    39,   642,
     643,   743,   641,    81,    81,   648,    81,   650,    81,   642,
     643,    81,    81,  1043,    81,   648,  1046,   650,   642,   643,
      81,   763,   642,   643,   648,   767,   650,    81,   648,   771,
     650,   773,    81,    81,   642,   643,    41,    31,    81,   781,
     648,    81,   650,    81,    81,   787,   788,    81,   790,    81,
      81,   793,    81,    81,   796,    81,   798,   548,   549,   801,
     802,   803,   804,    81,    81,    45,    81,    81,    81,    81,
     561,    81,    81,    81,   262,   650,   818,  1044,   569,   570,
     571,  1032,  1116,   512,  1117,    70,  1063,   607,   830,   580,
     581,  1322,   583,  1335,  1310,  1330,  1075,    96,   644,    84,
     840,  1212,    -1,    -1,   517,    -1,    -1,    -1,   599,   839,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   874,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   632,   633,    -1,    -1,   887,    -1,    -1,   890,   891,
     892,    -1,   894,   895,   896,   897,    -1,   847,   900,    -1,
      -1,   903,    -1,    -1,    -1,   907,    -1,   909,   910,    -1,
      -1,    -1,   912,    76,   840,    -1,   918,    -1,    -1,    -1,
     922,   847,    -1,   925,   926,   927,   928,    -1,   930,   840,
      -1,   933,    -1,    -1,   936,   840,   847,   531,   864,   941,
     534,   840,   847,   945,    -1,    -1,    -1,    -1,   847,    -1,
      -1,    -1,    -1,    -1,   956,    -1,    -1,   959,   552,    -1,
     962,   963,    -1,    -1,   966,   559,   560,    -1,   562,   563,
     972,    -1,   974,    -1,    -1,    -1,   978,   979,   980,    -1,
     982,    -1,   576,   577,   986,   987,    -1,   989,    -1,    -1,
     992,   585,    -1,   995,    -1,   997,    -1,    -1,  1000,  1001,
    1002,  1003,    -1,    -1,    -1,    -1,   600,    -1,    -1,   603,
      -1,    -1,    -1,   607,    -1,  1017,    -1,  1019,    -1,    -1,
    1022,    -1,    -1,    -1,    -1,    -1,    -1,  1027,  1043,    -1,
      -1,  1046,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1043,
      -1,    -1,  1046,  1043,    -1,    -1,  1046,    -1,    -1,    -1,
      -1,    -1,    -1,  1043,    -1,    -1,  1046,  1059,    -1,    -1,
      -1,    -1,  1043,    -1,    -1,  1046,    -1,    -1,    -1,  1071,
      -1,  1073,  1074,  1075,    -1,  1043,    -1,    -1,  1046,    -1,
      -1,  1031,  1084,    -1,    -1,    -1,    -1,    -1,  1043,    -1,
    1040,  1046,    -1,    -1,  1096,    -1,    -1,  1043,    -1,  1101,
    1046,    -1,  1104,  1105,  1106,  1031,  1108,  1043,    -1,    -1,
    1046,    -1,    -1,  1113,  1040,    -1,    -1,  1117,    -1,    -1,
    1031,    -1,    -1,    -1,  1043,    -1,  1031,  1046,  1130,  1040,
      -1,    -1,  1031,  1135,  1136,  1040,    -1,  1139,    -1,    -1,
    1043,  1040,  1144,  1046,    -1,    -1,    -1,    -1,    -1,    -1,
    1043,  1153,  1154,  1046,    -1,    -1,    -1,    -1,    -1,  1043,
      -1,    -1,  1046,  1043,    -1,  1115,  1046,    -1,    -1,    -1,
    1172,    -1,  1174,  1175,    -1,  1043,    -1,    -1,  1046,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,  1115,
      -1,  1117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1201,
      -1,    -1,    -1,    -1,  1115,  1207,  1117,  1209,    -1,    -1,
    1115,    -1,  1117,   104,   105,   106,  1115,    -1,  1117,    -1,
      -1,  1223,    -1,    -1,   115,   116,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1244,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1267,    -1,  1269,    -1,    -1,
    1272,   516,    -1,    -1,   519,   520,   521,    -1,    -1,    -1,
      -1,    -1,    -1,   528,   529,   530,    -1,   532,   533,    -1,
      -1,  1293,  1294,    -1,   539,   540,    -1,    -1,    -1,    -1,
      -1,    -1,   547,   548,   549,   550,  1308,    -1,    -1,    -1,
     555,    -1,    -1,   558,    -1,    -1,   561,    -1,    -1,   210,
     211,   212,   213,   568,   569,   570,   571,  1329,   573,    -1,
     575,    -1,    -1,    -1,    -1,   580,   581,    -1,   583,    -1,
      -1,   586,   587,    -1,    -1,    -1,   591,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   599,    -1,    -1,    -1,    -1,    -1,
     605,   606,    -1,    -1,   609,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   617,   618,    -1,   538,    -1,    -1,    -1,    -1,
     543,   544,   545,   546,   547,   548,   549,   632,   633,    -1,
      -1,    -1,    -1,   556,    -1,    -1,    -1,    -1,   561,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   569,   570,   571,    -1,
      -1,    -1,    -1,   658,    -1,   578,    -1,   580,   581,    -1,
     583,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   595,   596,    -1,   598,   599,    -1,    -1,    -1,
      -1,    -1,   687,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   629,    -1,    -1,   632,
     633,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,   741,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    -1,    -1,    -1,    74,
      75,    -1,    -1,    -1,    79,    -1,    81,    82,    83,    84,
      -1,    86,    -1,    88,    89,    90,    -1,    -1,    93,    94,
      95,    96,    97,    -1,    99,   100,   101,   102,   103,    -1,
      -1,    -1,   107,   108,   109,   110,   111,   112,   113,   114,
      -1,    -1,   837,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,    -1,   129,   130,   131,   132,   133,   134,
      -1,    -1,   137,   138,   139,   140,   141,   142,   143,    -1,
      -1,   146,   147,   148,   149,   150,   151,   152,   153,   154,
      -1,   156,   157,   158,   159,   160,   161,   162,   163,   164,
      -1,    -1,   167,   168,   169,   170,   171,   172,   173,   174,
     175,    -1,    -1,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,    -1,   193,   194,
     195,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    -1,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    -1,
      -1,    -1,    74,    75,    -1,    -1,    -1,    79,    -1,    -1,
      82,    83,    84,    -1,    86,    -1,    88,    89,    90,    -1,
      -1,    93,    94,    95,    96,    97,    -1,    99,   100,   101,
     102,   103,    -1,    -1,    -1,   107,   108,   109,   110,   111,
     112,   113,   114,    -1,    -1,    -1,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,    -1,   129,   130,   131,
     132,   133,   134,    -1,    -1,   137,   138,   139,   140,   141,
     142,   143,    -1,    -1,   146,   147,   148,   149,   150,   151,
     152,   153,   154,    -1,   156,   157,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   167,   168,   169,   170,   171,
     172,   173,   174,   175,    -1,    -1,   178,   179,   180,   181,
     182,   183,   184,   185,   186,   187,   188,   189,   190,   191,
      -1,   193,   194,   195,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    -1,    -1,    53,    54,    -1,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    -1,    -1,    -1,    74,    75,    -1,    -1,    -1,
      -1,    -1,    -1,    82,    83,    84,    -1,    86,    -1,    88,
      89,    90,    -1,    -1,    93,    94,    95,    96,    97,    -1,
      99,   100,   101,   102,   103,    -1,    -1,    -1,   107,   108,
     109,   110,   111,   112,   113,   114,    -1,    -1,    -1,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,    -1,
     129,   130,   131,   132,   133,   134,    -1,    -1,   137,   138,
     139,   140,   141,   142,   143,    -1,    -1,   146,   147,   148,
     149,   150,   151,   152,   153,   154,    -1,   156,   157,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   167,   168,
     169,   170,   171,   172,   173,   174,   175,    -1,    -1,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   188,
     189,   190,   191,    -1,   193,   194,   195,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    -1,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    -1,    -1,    -1,    74,    75,
      -1,    -1,    -1,    79,    -1,    81,    82,    83,    84,    -1,
      86,    -1,    88,    89,    90,    -1,    -1,    93,    94,    95,
      96,    97,    -1,    99,   100,   101,   102,   103,    -1,    -1,
      -1,   107,   108,   109,   110,   111,   112,   113,   114,    -1,
      -1,    -1,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,    -1,   129,   130,   131,   132,   133,   134,    -1,
      -1,   137,   138,   139,   140,   141,   142,   143,    -1,    -1,
     146,   147,   148,   149,   150,   151,   152,   153,   154,    -1,
     156,   157,   158,   159,   160,   161,   162,   163,   164,    -1,
      -1,   167,   168,   169,   170,   171,   172,   173,   174,   175,
      -1,    -1,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,    -1,   193,   194,     3,
       4,     5,     6,     7,     8,     9,    -1,    11,    12,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    47,    48,    49,    50,    -1,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    -1,    -1,    -1,
      74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    82,    83,
      84,    -1,    86,    -1,    88,    89,    90,    -1,    -1,    93,
      94,    95,    -1,    97,    -1,    99,   100,   101,   102,   103,
      -1,    -1,    -1,   107,   108,   109,   110,   111,   112,   113,
     114,    -1,    -1,    -1,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,    -1,   129,   130,   131,   132,   133,
     134,    -1,    -1,   137,   138,   139,   140,   141,   142,   143,
      -1,    -1,   146,   147,   148,   149,   150,   151,   152,   153,
     154,    -1,   156,   157,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   167,   168,   169,   170,   171,   172,   173,
     174,   175,    -1,    -1,   178,   179,   180,   181,   182,   183,
     184,   185,   186,   187,   188,   189,   190,   191,    10,   193,
      -1,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    81,
      -1,    -1,    -1,    10,    -1,    -1,    13,    14,    15,    16,
      17,    18,    19,    20,    96,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    81,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    10,   194,   195,    13,    14,    15,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    81,    -1,    -1,    -1,    10,   194,   195,    13,
      14,    15,    16,    17,    18,    19,    20,    96,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    81,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    10,   194,   195,    13,    14,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      -1,    -1,    -1,    -1,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    80,    -1,    81,    -1,    -1,    -1,    -1,
     194,   195,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      96,    98,    -1,    -1,    -1,    -1,    -1,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   115,   116,
     117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,   136,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,   145,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   165,   166,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   194,    -1,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    80,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,    -1,   104,   105,   106,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   115,   116,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   135,   136,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   144,   145,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   165,   166,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,   215,   216,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,   104,
     105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     115,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,   136,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,
     145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     165,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,    -1,   104,   105,   106,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   115,   116,   117,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,   136,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   144,   145,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   165,   166,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,   215,   216,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
      -1,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   115,   116,   117,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   135,   136,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   144,   145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   165,   166,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,   215,   216,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,    -1,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   115,   116,
     117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,   136,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,   145,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   165,   166,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    80,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,    -1,   104,   105,   106,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   115,   116,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   135,   136,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   144,   145,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   165,   166,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,   215,   216,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,   104,
     105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     115,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,   136,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,
     145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     165,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,    -1,   104,   105,   106,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   115,   116,   117,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,   136,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   144,   145,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   165,   166,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,   215,   216,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
      -1,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   115,   116,   117,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   135,   136,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   144,   145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   165,   166,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,   215,   216,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,    -1,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   115,   116,
     117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,   136,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,   145,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   165,   166,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
      51,    52,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      71,    72,    73,    -1,    -1,    76,    77,    78,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
      -1,    -1,    -1,   104,   105,   106,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   115,   116,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   135,   136,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   144,   145,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   165,   166,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   213,   214,   215,   216,    51,    52,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    71,    72,    73,    -1,
      -1,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,   104,
     105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     115,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,   136,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,
     145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     165,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,    51,    52,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    72,    73,    -1,    -1,    76,    77,    78,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,    -1,    -1,    -1,   104,   105,   106,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   115,   116,   117,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,   136,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   144,   145,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   165,   166,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,   215,   216,    51,    52,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,    72,
      73,    -1,    -1,    76,    77,    78,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,
      -1,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   115,   116,   117,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   135,   136,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   144,   145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   177,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     213,   214,   215,   216,    51,    52,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    71,    72,    73,    -1,    -1,    76,
      77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    91,    92,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,    -1,    -1,    -1,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   115,   116,
     117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,   136,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   144,   145,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   155,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   165,   166,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     177,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     197,    51,    52,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
      -1,    71,    72,    73,    -1,    -1,    76,    77,    78,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    91,    92,    -1,    -1,    -1,    -1,    -1,    98,    -1,
      -1,    -1,    -1,    -1,   104,   105,   106,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   115,   116,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   135,   136,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   144,   145,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   165,   166,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   177,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   197,    -1,    -1,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,   212,   213,   214,   215,   216,    71,    72,    73,
      -1,    -1,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,
      -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,
     104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   115,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,   136,    -1,    -1,    -1,    -1,    71,    72,    73,
     144,   145,    76,    77,    78,    -1,    80,    -1,    -1,    -1,
      -1,   155,    -1,    -1,    -1,    -1,    -1,    91,    92,    -1,
      -1,   165,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,
     104,   105,   106,   177,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   115,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   197,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,   136,   519,   520,   521,   210,   211,   212,   213,
     144,   145,   528,   529,   530,    -1,   532,   533,    -1,    -1,
      -1,   155,    -1,   539,   540,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   550,    -1,    -1,    -1,    -1,   555,
      -1,    -1,   558,   177,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   568,    -1,    -1,    -1,    -1,   573,    -1,   575,
      -1,    -1,    -1,   197,    -1,    -1,    -1,    -1,    -1,    -1,
     586,   587,    -1,    -1,    -1,   591,   210,   211,   212,   213,
      -1,    -1,    -1,    -1,    -1,    -1,   520,   521,    -1,   605,
     606,    -1,    -1,   609,   528,   529,   530,    -1,   532,   533,
      -1,   617,   618,    -1,    -1,   539,   540,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   550,    -1,    -1,    -1,
      -1,   555,    -1,    -1,   558,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   568,    -1,    -1,    -1,    -1,   573,
      -1,   575,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   586,   587,    -1,    -1,    -1,   591,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   605,   606,    -1,    -1,   609,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   617,   618
  };

  const short
  ParserGen::yystos_[] =
  {
       0,   217,   218,   219,   220,   222,   165,   223,   166,   245,
     166,   436,   166,   431,     0,   166,   224,   246,   437,   432,
     158,   159,   160,   161,   162,   163,   164,   226,   227,   228,
     229,   231,   232,   233,   234,    80,     8,    10,    13,    14,
      15,    16,    17,    18,    19,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      55,    81,    87,    96,   128,   132,   176,   192,   194,   247,
     248,   257,   260,   261,   263,   264,   265,   266,   271,   273,
     275,   316,    81,    96,   194,   195,   241,   274,   275,   438,
       3,     4,     5,     6,     7,     8,     9,    11,    12,    46,
      47,    48,    49,    50,    53,    54,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    74,    75,    79,    81,    82,    83,    84,    86,    88,
      89,    90,    93,    94,    95,    97,    99,   100,   101,   102,
     103,   107,   108,   109,   110,   111,   112,   113,   114,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   129,
     130,   131,   132,   133,   134,   137,   138,   139,   140,   141,
     142,   143,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   188,
     189,   190,   191,   193,   195,   264,   272,   273,   276,   316,
     317,   434,   435,   464,   166,    71,    72,    73,    76,    77,
      78,   104,   105,   106,   115,   116,   117,   210,   211,   212,
     213,   230,   293,   294,   295,   296,   245,   166,   166,   230,
     166,   225,    81,    51,    52,    91,    92,    98,   135,   136,
     144,   145,   155,   165,   166,   177,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,   207,   208,   209,   214,
     215,   216,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   457,   458,   459,   461,   165,   166,
     298,   300,   304,   305,   308,   309,   312,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   370,   371,   372,
     373,   374,   375,   376,   379,   380,   381,   391,   392,   393,
     394,   395,   396,   397,   398,   399,   400,   401,   402,   403,
     404,   405,   407,   408,   410,   411,   412,   415,   416,   417,
     418,   419,   420,   421,   422,   423,   424,   425,   426,   427,
     428,   446,   447,   448,   449,   450,   451,   452,   453,   454,
     455,   456,   465,   466,   467,   468,   469,   470,   471,   472,
     473,   476,   477,   478,   479,   480,   481,   482,   483,   484,
     485,   225,   277,   287,   165,   166,   249,   298,    51,    52,
      71,    72,    73,    76,    77,    78,   104,   105,   106,   115,
     116,   117,   166,   210,   211,   212,   213,   239,   277,   280,
     281,   282,   283,   284,   285,   286,   287,   288,   289,   290,
     291,   292,   305,   309,   439,   440,   441,   442,   443,   439,
      71,    72,    76,    77,   104,   105,   115,   116,   166,   430,
     433,    81,   235,    42,    15,   224,   460,   462,   299,     3,
       4,     5,     6,     7,     8,     9,    11,    12,    46,    47,
      48,    49,    50,    53,    54,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      74,    75,    82,    83,    84,    86,    88,    89,    90,    93,
      94,    95,    97,    99,   100,   101,   102,   103,   107,   108,
     109,   110,   111,   112,   113,   114,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,   129,   130,   131,   132,
     133,   134,   137,   138,   139,   140,   141,   142,   143,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   156,   157,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   188,
     189,   190,   191,   193,   313,    10,   267,   262,   250,    79,
      96,   154,   241,   318,   444,   445,   121,    81,    96,   236,
     240,   241,   230,   277,    80,   457,    81,   463,   464,    80,
     300,   165,   298,   301,   303,   304,   310,   311,   312,   311,
     311,   309,   165,   309,   165,   165,   306,   300,   311,   311,
     311,   306,   311,   311,   306,   165,   165,   165,   225,   311,
     311,   165,   165,   225,   225,   225,   225,   166,   225,   298,
     302,   304,   310,   225,   302,   310,   225,   302,   310,   311,
     165,   306,   165,   165,   311,   225,   300,   311,   306,   306,
     225,   302,   310,   306,   165,   306,   307,   165,   165,   165,
     165,   311,   225,   302,   310,   225,   302,   310,   225,   302,
     310,   165,   311,   165,   311,   306,   306,   225,    91,    92,
      98,   135,   136,   144,   145,   155,   177,   225,   302,   310,
     225,   302,   310,   165,   225,   302,   310,   165,   306,   311,
     311,   165,   309,   165,   311,   225,   414,   414,   414,   225,
     225,   165,   225,   225,   302,   310,   306,   165,   165,   306,
     165,   311,   311,   165,   306,   307,   165,   311,   165,   300,
     300,   165,   165,   165,   165,   311,   311,   300,   300,   300,
     300,   300,   300,   300,   300,   300,   300,   225,   165,   300,
     225,   302,   310,   225,   302,   310,    81,   264,   273,   314,
     315,   316,   297,    20,   268,   245,    81,    85,   124,   131,
     190,   251,   252,   256,   258,   259,   245,   165,   230,   440,
     440,    81,   445,   135,   177,   429,   166,   237,   238,   239,
     242,   304,   237,    81,    37,   457,   300,    81,    81,    81,
      81,   300,    81,   300,   300,    81,    81,    81,    81,    81,
      81,    81,    81,    81,   299,   299,   457,    25,    81,    81,
     300,   300,    19,   386,    18,    17,    17,    17,    81,    81,
      17,    81,    81,    17,    81,    81,    81,   300,    81,   300,
     300,    81,    13,   369,    81,    81,    81,    81,    17,    81,
      81,    81,   300,    81,    81,   300,   300,   300,   300,    81,
      17,    81,    81,    17,    81,    81,    17,    81,    81,   457,
      81,   300,    81,    81,    81,    14,   409,    81,    81,    81,
      81,    81,    81,    81,    81,    81,    17,    81,    81,    17,
      81,    81,   300,    17,    81,    81,   300,    81,    81,    81,
     300,    81,   300,    81,    25,    81,    81,    81,    22,    22,
     300,   409,    17,    81,    81,    81,   300,   300,    81,   300,
      81,    81,   300,    81,    81,   300,    81,   300,    81,    81,
     300,   300,   300,   300,    81,    81,    81,    81,    81,    81,
      81,    81,    81,    81,    81,    81,   409,   300,    81,    17,
      81,    81,    17,    81,    81,   300,   297,    30,   269,    80,
     457,   165,   166,   285,   165,   230,   253,   255,   277,    81,
     230,    81,    81,   240,   243,   244,   318,   295,    80,    80,
      80,   300,    80,    80,    80,   300,   300,   300,   300,    24,
     382,   300,   300,   300,   300,   300,   300,   300,   300,   300,
     277,    16,   300,   300,   300,   300,   300,   300,   300,   300,
     300,    80,   300,   300,    25,   300,   300,   300,   300,   300,
      80,   300,   300,   300,   300,   300,    25,   300,   300,   300,
     300,   300,   300,   300,   300,   300,   300,   300,    25,   300,
     300,   300,   277,    40,   270,   230,   250,   254,   230,   238,
      81,   244,   238,    81,    81,    81,    80,    81,    81,    81,
      34,   474,    80,    80,   300,    27,    31,   385,   387,    23,
     377,    26,   389,   377,    43,   378,   378,   378,    80,    80,
      80,   300,   378,   300,   300,   406,   406,    80,    80,   378,
     378,   378,    81,    80,   300,   378,   378,    80,   378,   299,
      81,    80,    36,   413,    25,    25,    80,   300,   378,   299,
     299,   299,   300,    80,    80,   300,   300,   300,    80,   300,
      80,   378,   378,   277,    81,   230,   251,    80,   255,    80,
     300,    35,   475,    81,    81,   300,   300,    32,   383,    28,
     388,   300,   378,   297,   378,   378,   300,    81,    81,    81,
      81,    81,    81,    25,    81,    80,   300,   300,    80,    80,
      81,    81,    81,    81,    81,    81,    81,    81,    81,    81,
      81,    80,    81,   300,    38,   300,   300,    81,    81,    81,
      80,    80,    80,    81,    81,    80,    80,    80,    81,    81,
      81,    81,    81,    80,    81,    81,   300,    44,   300,    33,
     390,   300,    29,   474,    81,   475,    81,    81,    81,   300,
      81,    80,    81,    81,    81,    81,    81,    81,    81,    81,
      81,    81,   300,    39,    39,    81,    81,    81,    81,    81,
      81,    81,    81,    81,    81,    81,   300,   300,    41,   384,
     300,   475,    81,    81,    81,    81,    81,   300,   300,    81,
     300,   378,   385,    81,    81,    81,    81,    81,    81,    45,
     383,    81,    81,    81,   300,   390,    81,   384,    81,   378,
      81,    81
  };

  const short
  ParserGen::yyr1_[] =
  {
       0,   221,   222,   222,   222,   222,   223,   224,   224,   225,
     226,   226,   226,   226,   226,   226,   226,   227,   228,   229,
     230,   230,   230,   230,   231,   232,   233,   234,   235,   235,
     236,   236,   237,   238,   238,   238,   239,   239,   239,   239,
     239,   239,   239,   239,   239,   239,   239,   239,   239,   239,
     239,   239,   239,   239,   239,   239,   239,   239,   239,   239,
     239,   239,   239,   239,   239,   239,   239,   239,   239,   240,
     241,   241,   241,   242,   243,   243,   244,   244,   245,   246,
     246,   247,   247,   247,   247,   247,   247,   248,   249,   249,
     250,   250,   251,   251,   251,   251,   252,   253,   254,   254,
     255,   255,   256,   256,   257,   258,   258,   259,   260,   261,
     261,   261,   262,   262,   263,   263,   263,   264,   265,   266,
     267,   267,   268,   268,   269,   269,   270,   271,   271,   272,
     272,   272,   272,   272,   272,   272,   273,   274,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   277,   277,   277,   277,
     277,   277,   277,   277,   277,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   289,   290,   291,
     292,   293,   293,   293,   293,   294,   294,   294,   294,   295,
     295,   295,   295,   296,   296,   296,   296,   297,   297,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     299,   299,   300,   300,   300,   300,   301,   301,   302,   302,
     303,   303,   304,   304,   305,   305,   305,   305,   305,   305,
     305,   305,   305,   305,   305,   306,   307,   308,   308,   309,
     310,   311,   311,   312,   313,   313,   314,   315,   315,   315,
     316,   317,   318,   319,   319,   319,   319,   319,   319,   319,
     319,   319,   319,   319,   319,   319,   319,   319,   319,   319,
     319,   319,   319,   319,   319,   319,   319,   320,   320,   320,
     320,   320,   320,   320,   320,   320,   321,   321,   321,   321,
     321,   321,   321,   321,   321,   321,   321,   321,   321,   321,
     321,   322,   323,   324,   325,   326,   327,   328,   329,   330,
     331,   332,   333,   334,   335,   336,   337,   338,   339,   340,
     341,   342,   343,   344,   345,   346,   347,   348,   349,   350,
     351,   352,   353,   354,   355,   356,   357,   358,   359,   360,
     361,   361,   361,   362,   363,   364,   365,   365,   365,   365,
     365,   365,   365,   365,   366,   367,   368,   369,   369,   370,
     371,   372,   373,   373,   373,   374,   375,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   375,   376,   377,
     377,   378,   378,   379,   380,   381,   381,   381,   381,   381,
     381,   381,   381,   381,   381,   381,   381,   381,   381,   381,
     382,   382,   383,   383,   384,   384,   385,   385,   386,   386,
     387,   387,   388,   388,   389,   389,   390,   390,   391,   391,
     392,   393,   393,   393,   394,   394,   394,   395,   395,   395,
     396,   396,   396,   397,   397,   397,   398,   398,   398,   399,
     399,   399,   400,   400,   400,   401,   401,   401,   402,   402,
     402,   403,   403,   403,   404,   404,   404,   405,   405,   405,
     406,   406,   406,   407,   408,   409,   409,   410,   411,   412,
     413,   413,   414,   415,   416,   417,   418,   419,   420,   421,
     422,   423,   424,   425,   426,   427,   428,   429,   429,   430,
     431,   432,   432,   433,   433,   433,   433,   433,   433,   433,
     433,   434,   434,   435,   435,   436,   437,   437,   438,   438,
     439,   440,   440,   440,   440,   440,   441,   442,   442,   443,
     444,   444,   445,   445,   446,   446,   446,   446,   446,   446,
     446,   447,   448,   449,   450,   451,   452,   453,   454,   454,
     455,   456,   457,   457,   458,   458,   459,   460,   460,   461,
     462,   462,   463,   464,   464,   464,   464,   464,   464,   465,
     465,   465,   465,   465,   465,   465,   466,   467,   468,   469,
     470,   471,   472,   473,   473,   473,   473,   473,   473,   473,
     473,   473,   473,   474,   474,   475,   475,   476,   477,   478,
     479,   480,   481,   482,   483,   484,   485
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
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     5,     4,     4,     3,
       3,     1,     1,     3,     0,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     4,     4,     4,     7,     4,     4,     4,     7,
       4,     7,     8,     7,     7,     7,     7,     7,     7,     4,
       4,     7,     7,     4,     7,     7,     4,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       1,     1,     1,     4,     4,     6,     1,     1,     1,     1,
       1,     1,     1,     1,     4,     4,     6,     0,     2,    10,
       4,     4,     9,     4,     4,     4,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     6,     0,
       2,     0,     2,    11,    10,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     2,     0,     2,     0,     2,     0,     2,     0,     2,
       0,     2,     0,     2,     0,     2,     0,     2,    14,    16,
       9,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       4,     8,     4,     4,     8,     4,     4,     8,     4,     4,
       8,     4,     4,     8,     4,     4,     8,     4,     4,     8,
       4,     4,     8,     4,     4,     8,     4,     4,     8,     4,
       0,     1,     2,     8,     8,     0,     2,     8,     8,     8,
       0,     2,     7,     4,     4,     4,    11,    11,     7,     4,
       4,     7,     8,     8,     8,     4,     4,     1,     1,     4,
       3,     0,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     2,     3,     0,     2,     2,     2,
       1,     1,     1,     1,     1,     1,     4,     4,     7,     3,
       1,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     6,     6,     4,     8,     8,     4,     8,     1,     1,
       6,     6,     1,     1,     1,     1,     3,     0,     2,     3,
       0,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     4,     4,     4,
       4,     4,     4,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     0,     2,     0,     2,    11,     4,     4,
       4,     4,     4,     4,     4,     4,     4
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
  "INDEX_OF_CP", "INNERPRODUCT_DISTANCE",
  "INNERPRODUCT_DISTANCE_SPARSE_VEC", "\"-1 (int)\"", "\"1 (int)\"",
  "\"zero (int)\"", "IS_ARRAY", "ISO_DAY_OF_WEEK", "ISO_WEEK",
  "ISO_WEEK_YEAR", "LITERAL", "LN", "LOG", "LOGTEN", "\"-1 (long)\"",
  "\"1 (long)\"", "\"zero (long)\"", "LT", "LTE", "LTRIM", "META",
  "MILLISECOND", "MINUTE", "MOD", "MONTH", "MULTIPLY", "NE", "NOR",
  "NORMALIZE_SPARSE_VECTOR", "NORMALIZE_VECTOR", "NOT", "OR", "POW",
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
  "cosineDistance", "cosineDistanceSparseVec", "innerProductDistance",
  "innerProductDistanceSparseVec", "euclideanDistance",
  "euclideanDistanceSparseVec", "normalizeVector", "normalizeSparseVector",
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
       0,   429,   429,   432,   435,   438,   445,   451,   452,   460,
     463,   463,   463,   463,   463,   463,   463,   466,   476,   482,
     492,   492,   492,   492,   496,   501,   506,   512,   531,   534,
     541,   544,   550,   564,   565,   566,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,   584,   587,
     590,   593,   596,   599,   602,   605,   608,   611,   614,   617,
     620,   623,   626,   629,   632,   635,   636,   637,   638,   643,
     652,   663,   664,   679,   686,   690,   698,   701,   707,   713,
     716,   723,   724,   727,   728,   729,   730,   733,   742,   743,
     749,   752,   760,   760,   760,   760,   764,   770,   776,   777,
     784,   784,   788,   797,   807,   813,   818,   827,   837,   845,
     846,   847,   850,   853,   860,   860,   860,   863,   869,   875,
     894,   897,   902,   905,   910,   913,   918,   924,   925,   931,
     934,   937,   940,   943,   946,   949,   955,   961,   977,   980,
     983,   986,   989,   992,   995,   998,  1001,  1004,  1007,  1010,
    1013,  1016,  1019,  1022,  1025,  1028,  1031,  1034,  1037,  1040,
    1043,  1046,  1049,  1052,  1055,  1058,  1061,  1064,  1067,  1070,
    1073,  1081,  1084,  1087,  1090,  1093,  1096,  1099,  1102,  1105,
    1108,  1111,  1114,  1117,  1120,  1123,  1126,  1129,  1132,  1135,
    1138,  1141,  1144,  1147,  1150,  1153,  1156,  1159,  1162,  1165,
    1168,  1171,  1174,  1177,  1180,  1183,  1186,  1189,  1192,  1195,
    1198,  1201,  1204,  1207,  1210,  1213,  1216,  1219,  1222,  1225,
    1228,  1231,  1234,  1237,  1240,  1243,  1246,  1249,  1252,  1255,
    1258,  1261,  1264,  1267,  1270,  1273,  1276,  1279,  1282,  1285,
    1288,  1291,  1294,  1297,  1300,  1303,  1306,  1309,  1312,  1315,
    1318,  1321,  1324,  1327,  1330,  1333,  1336,  1339,  1342,  1345,
    1348,  1351,  1354,  1357,  1360,  1363,  1366,  1369,  1372,  1375,
    1378,  1381,  1384,  1387,  1390,  1393,  1396,  1399,  1402,  1405,
    1408,  1411,  1414,  1417,  1420,  1423,  1430,  1435,  1438,  1441,
    1444,  1447,  1450,  1453,  1456,  1459,  1465,  1479,  1493,  1499,
    1505,  1511,  1517,  1523,  1529,  1535,  1541,  1547,  1553,  1559,
    1565,  1571,  1574,  1577,  1580,  1586,  1589,  1592,  1595,  1601,
    1604,  1607,  1610,  1616,  1619,  1622,  1625,  1631,  1634,  1640,
    1641,  1642,  1643,  1644,  1645,  1646,  1647,  1648,  1649,  1650,
    1651,  1652,  1653,  1654,  1655,  1656,  1657,  1658,  1659,  1660,
    1667,  1668,  1675,  1675,  1675,  1675,  1679,  1679,  1683,  1683,
    1687,  1687,  1691,  1691,  1695,  1695,  1695,  1695,  1695,  1695,
    1695,  1696,  1696,  1696,  1696,  1701,  1708,  1714,  1718,  1727,
    1734,  1739,  1739,  1744,  1750,  1753,  1760,  1767,  1767,  1767,
    1771,  1777,  1783,  1789,  1789,  1789,  1789,  1789,  1789,  1789,
    1789,  1789,  1789,  1789,  1789,  1789,  1790,  1790,  1790,  1791,
    1791,  1792,  1792,  1793,  1793,  1794,  1794,  1798,  1801,  1804,
    1807,  1810,  1813,  1816,  1819,  1822,  1827,  1827,  1827,  1827,
    1827,  1827,  1827,  1827,  1827,  1827,  1827,  1827,  1827,  1828,
    1828,  1832,  1839,  1845,  1850,  1855,  1861,  1866,  1871,  1876,
    1882,  1887,  1893,  1902,  1908,  1914,  1920,  1926,  1932,  1938,
    1943,  1948,  1954,  1960,  1965,  1971,  1977,  1982,  1987,  1992,
    1997,  2002,  2007,  2012,  2017,  2022,  2027,  2032,  2037,  2042,
    2048,  2048,  2048,  2052,  2059,  2066,  2073,  2073,  2073,  2073,
    2073,  2073,  2073,  2073,  2077,  2084,  2090,  2097,  2100,  2106,
    2113,  2119,  2126,  2131,  2135,  2142,  2148,  2148,  2148,  2148,
    2148,  2148,  2148,  2149,  2149,  2149,  2149,  2149,  2149,  2149,
    2149,  2150,  2150,  2150,  2150,  2150,  2150,  2150,  2154,  2161,
    2164,  2170,  2173,  2180,  2189,  2198,  2198,  2198,  2198,  2198,
    2198,  2198,  2198,  2198,  2199,  2199,  2199,  2199,  2199,  2199,
    2203,  2206,  2212,  2215,  2221,  2224,  2230,  2233,  2239,  2242,
    2248,  2251,  2257,  2260,  2266,  2269,  2275,  2278,  2284,  2290,
    2299,  2307,  2310,  2314,  2320,  2324,  2328,  2334,  2338,  2342,
    2348,  2352,  2356,  2362,  2366,  2370,  2376,  2380,  2384,  2390,
    2394,  2398,  2404,  2408,  2412,  2418,  2422,  2426,  2432,  2436,
    2440,  2446,  2450,  2454,  2460,  2464,  2468,  2474,  2478,  2482,
    2488,  2491,  2494,  2500,  2511,  2522,  2525,  2531,  2539,  2547,
    2555,  2558,  2563,  2572,  2578,  2584,  2590,  2600,  2610,  2617,
    2624,  2631,  2639,  2647,  2655,  2663,  2669,  2675,  2678,  2684,
    2690,  2695,  2698,  2705,  2708,  2711,  2714,  2717,  2720,  2723,
    2726,  2731,  2733,  2743,  2745,  2751,  2770,  2773,  2780,  2783,
    2789,  2803,  2804,  2805,  2806,  2807,  2811,  2817,  2820,  2828,
    2835,  2839,  2847,  2850,  2856,  2856,  2856,  2856,  2856,  2856,
    2857,  2861,  2867,  2873,  2880,  2891,  2902,  2909,  2920,  2920,
    2924,  2931,  2938,  2938,  2942,  2942,  2946,  2952,  2953,  2960,
    2966,  2969,  2976,  2983,  2984,  2985,  2986,  2987,  2988,  2991,
    2991,  2991,  2991,  2991,  2991,  2991,  2993,  2998,  3003,  3008,
    3013,  3018,  3023,  3029,  3030,  3031,  3032,  3033,  3034,  3035,
    3036,  3037,  3038,  3043,  3046,  3053,  3056,  3062,  3072,  3077,
    3082,  3087,  3092,  3097,  3102,  3107,  3112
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


#line 57 "grammar.yy"
} // mongo
#line 10511 "parser_gen.cpp"

#line 3116 "grammar.yy"

