%code top {
/*  ============================================================================================
    |                                          PROLOGUE                                        |
    ============================================================================================  */
    #include <iostream>
    #include <sstream>
    #include "core/worker/parser.hpp"
    #include "core/builtin.hpp"
    using namespace by;

    #define YYLLOC_DEFAULT(Current, Rhs, N) \
        do { \
          if(N) { \
              (Current).start = YYRHSLOC (Rhs, 1).start; \
              (Current).end = YYRHSLOC (Rhs, N).end; \
          } else { \
              (Current).start.row = (Current).end.row = YYRHSLOC (Rhs, 0).end.row; \
              (Current).start.col = (Current).end.col = YYRHSLOC (Rhs, 0).end.col; \
          } \
          PS.onSrcArea(Current); \
        } while(0)

    #define PS (*yyget_extra(scanner))

    static void _onEndParse(yyscan_t scanner);
}

/*  ============================================================================================
    |                                          C++ DECLS                                       |
    ============================================================================================  */

%code requires {
    #include "core/ast/args.hpp"
    #include "core/worker/defBlock.hpp"
    #include "core/ast/modifier.hpp"
    #include "core/worker/annotation.hpp"

    typedef void* yyscan_t;

    namespace by {
        class node;
        class obj;
        class immutableTactic;
        template <typename K, typename V, typename TACTIC> class tnmap;
        typedef tstr<node> str;
        template <typename T, typename WRP> class tnarr;
        typedef tnarr<node> narr;
    }

    struct lloc : public by::area {
        int colcnt;
        int strCol; // column position when it starts to parse string.

        void rel() {
            colcnt = 0;
            by::area::rel();
        }
    };
}

%code provides {
    extern int yylineno;
    extern char* yytext;
    namespace by {
        class parser;
    }

    extern "C" {
        int yylex(YYSTYPE* val, YYLTYPE* loc, yyscan_t scanner);
        void yyset_lineno(int linenumber, yyscan_t scanner);
        by::parser* yyget_extra(yyscan_t scanner);
        char* yyget_text(yyscan_t scanner);
        void yyerror(YYLTYPE* loc, yyscan_t scanner, const char* msg);
    }
    std::string getTokenName(int tok);
}

/*  ============================================================================================
    |                                         BISON FLAGS                                      |
    ============================================================================================  */

%union {
    int asInt;
    std::string* asStr;
    bool asBool;
    float asFlt;
    by::node* asNode;
    by::obj* asObj;
    by::narr* asNarr;
    by::scope* asScope;
    by::defBlock* asDefBlock;
    by::args* asArgs;
    by::modifier* asModifier;
    by::annotation* asAnnotation;
    by::annotations* asAnnotations;
}

%define api.pure
%define parse.error custom
%glr-parser
%locations

%lex-param {yyscan_t scanner}
%parse-param {yyscan_t scanner}
%define api.location.type {lloc}
%expect 9
%require "3.8.1"

/*  ============================================================================================
    |                                        BISON SYMBOLS                                     |
    ============================================================================================  */

%start compilation-unit

// mode:
%token SCAN_AGAIN SCAN_EXIT SCAN_MODE_NORMAL SCAN_MODE_INDENT SCAN_MODE_INDENT_IGNORE SCAN_MODE_END

// terminal:
//  reserved-keyword:
//      use prefix '_' on some tokens for windows compatibility.
//      branch:
%token IF _ELSE_ RET NEXT BREAK
//      check:
%token _IN_ IS
//      loop:
%token _WHILE_ FOR
//      define:
%token DEF WITH AS ENUM ONLY END
//  predefined-type:
%token _VOID_ _INT_ _STR_ _BOOL_ FLT NUL _BYTE_ ME SUPER IT POD
//  valueless-token:
%token NEWLINE INDENT DEDENT ENDOFFILE DOUBLE_MINUS DOUBLE_PLUS DOUBLE_DOT ARROW TAB ASSIGN DEFASSIGN
%token OPEN_CLOSE_SQUARE_BRACKET GE LE EQ NE LOGICAL_AND LOGICAL_OR LSHIFT RSHIFT
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN OR_ASSIGN AND_ASSIGN XOR_ASSIGN
//  value-holding-token:
%token <asInt> INTVAL
%token <asFlt> FLTVAL
%token <asBool> BOOLVAL
%token <asStr> NAME STRVAL
//      special func:
%token <asStr> GET SET
%token CTOR

// nonterminal:
//  basic component:
%type <asNode> compilation-unit unary postfix primary
%type <asModifier> visibility
//      expr:
//          normal:
%type <asNode> expr-inline expr-inline1 expr-inline2 expr-inline3 expr-inline4 expr-inline5 expr-inline6 expr-inline7 expr-inline8 expr-inline9
%type <asNode> expr-compound all-expr-compound
%type <asNode> assign-compound
//          def:
%type <asNode> def-expr-inline def-expr-compound
//      stmt:
//          normal:
%type <asNode> allstmt stmt stmt-inline stmt-compound
%type <asNode> allstmt-chain allstmt-chain-item
//          def:
%type <asNode> def-stmt
%type <asAnnotation> annotation
%type <asAnnotations> annotations
//          decl:
//      block:
%type<asNode> block indentblock
//          normal:
//          def:
%type <asDefBlock> indentDefBlock defblock
%type <asDefBlock> def-stmt-chain
//          decl:
%type <asDefBlock> declBlock indentDeclBlock
//      access:
%type <asNode> access call-access
%type <asNode> name-access
//      func:
%type <asNode> func-call callable-special-func-name
//      tuple:
%type <asArgs> tuple tuple-items
%type <asArgs> func-call-tuple func-call-tuple-items
%type <asNode> func-call-tuple-item tuple-item
%type <asNarr> params param-items
//      type:
%type <asNode> type dot-type any-type
%type <asArgs> typenames typeparams
//  keyword:
//      branch:
%type <asNode> if ret-inline ret-compound next break
%type <asNode> matching matchers matcher-item
%type <asNarr> matcher-equal-rhs
//      loop
%type <asNode> while for
//      end
%type <asNode> end
//      define:
//          value:
%type <asNode> def-prop-inline def-prop-value def-prop-without-value def-prop-accessor def-prop-accessor-item
%type <asNarr> def-prop-accessor-items
%type <asNode> def-prop-compound
//          func:
%type <asNode> abstract-func def-func def-ctor
%type <asNode> lambda lambda-default lambda-deduction
//          obj:
%type <asNode> def-obj def-obj-default def-obj-call-complete
%type <asNode> def-obj-generic-default def-obj-generic-call-complete
//              container:
%type <asNode> def-array-value
//              with:
%type <asNode> with-inline with-compound
//  predefined-type:
%type <asObj> pod

/*  ============================================================================================
    |                                     OPERATOR PRECEDENCE                                  |
    ============================================================================================  */
%precedence IF
%precedence _ELSE_






/*  ============================================================================================
    |                                           RULES                                          |
    ============================================================================================  */
%%

// basic component:
compilation-unit: pod defblock {
                tstr<obj> pak($1);
                tstr<defBlock> lifeBlock($2);
                PS.onCompilationUnit(pak.get(), lifeBlock.get());
                _onEndParse(scanner);
              } | pod {
                tstr<obj> pak($1);
                PS.onCompilationUnit(pak.get());
                _onEndParse(scanner);
              }

// basic component:
unary: postfix { $$ = $1; }
     | DOUBLE_PLUS unary { $$ = PS.onUnaryDoublePlus(*$2); }
     | DOUBLE_MINUS unary { $$ = PS.onUnaryDoubleMinus(*$2); }
     | '-' unary { $$ = PS.onUnaryMinus(*$2); }
     | '!' unary { $$ = PS.onUnaryNot(*$2); }
     | '~' unary { $$ = PS.onUnaryBitwiseNot(*$2); }

name-access: NAME '.' NAME {
            $$ = PS.onGet(*$1, *$3);
            delete $1;
            delete $3;
         } | name-access '.' NAME {
            $$ = PS.onGet(*$1, *$3);
            delete $3;
         }

postfix: primary { $$ = $1; }
       | postfix DOUBLE_MINUS { $$ = PS.onUnaryPostfixDoubleMinus(*$1); }
       | postfix DOUBLE_PLUS { $$ = PS.onUnaryPostfixDoublePlus(*$1); }
       | postfix '.' access { $$ = PS.onGet(*$1, *$3); }
       | postfix '.' func-call {
        $$ = PS.onFillFromOfFuncCall(*$1, *$3->cast<evalExpr>());
     } | func-call { $$ = $1; }
       | postfix '[' expr-inline9 ']' { $$ = PS.onGetElem(*$1, *$3); }

primary: INTVAL { $$ = PS.onPrimitive<nInt>($1); }
       | STRVAL {
        $$ = PS.onPrimitive<nStr>(*$1);
        delete $1;
     } | FLTVAL { $$ = PS.onPrimitive<nFlt>($1); }
       | BOOLVAL { $$ = PS.onPrimitive<nBool>($1); }
       | tuple { $$ = PS.onParanthesisAsTuple(*$1); }
       | NUL {
        // ??
     } | def-array-value { $$ = $1; }
       | access { $$ = $1; }
visibility: '_' '+' { $$ = PS.onModifier(false, true); }
          | '+' '_' { $$ = PS.onModifier(false, true); }
          | '_' { $$ = PS.onModifier(false, false); }
          | '+' { $$ = PS.onModifier(true, true); }

//  expr:
//      inline:
expr-inline9: expr-inline8 { $$ = $1; }
          | expr-inline9 LOGICAL_OR expr-inline8 { $$ = PS.onOr(*$1, *$3); }
          | expr-inline9 LOGICAL_AND expr-inline8 { $$ = PS.onAnd(*$1, *$3); }
expr-inline8: expr-inline7 { $$ = $1; }
          | expr-inline8 LSHIFT expr-inline7 { $$ = PS.onLShift(*$1, *$3); }
          | expr-inline8 RSHIFT expr-inline7 { $$ = PS.onRShift(*$1, *$3); }
expr-inline7: expr-inline6 { $$ = $1; }
          | expr-inline6 '>' expr-inline6 { $$ = PS.onGt(*$1, *$3); }
          | expr-inline6 '<' expr-inline6 { $$ = PS.onLt(*$1, *$3); }
          | expr-inline6 GE expr-inline6 { $$ = PS.onGe(*$1, *$3); }
          | expr-inline6 LE expr-inline6 { $$ = PS.onLe(*$1, *$3); }
          | expr-inline6 EQ expr-inline6 { $$ = PS.onEq(*$1, *$3); }
          | expr-inline6 NE expr-inline6 { $$ = PS.onNe(*$1, *$3); }
expr-inline6: expr-inline5 { $$ = $1; }
          | expr-inline6 '|' expr-inline5 { $$ = PS.onBitwiseOr(*$1, *$3); }
          | expr-inline6 IS any-type { $$ = PS.onIs(*$1, *$3); }
          | expr-inline6 _IN_ expr-inline5 { $$ = PS.onIn(*$1, *$3); }
expr-inline5: expr-inline4 { $$ = $1; }
          | expr-inline5 '^' expr-inline4 { $$ = PS.onBitwiseXor(*$1, *$3); }
expr-inline4: expr-inline3 { $$ = $1; }
          | expr-inline4 '&' expr-inline3 { $$ = PS.onBitwiseAnd(*$1, *$3); }
expr-inline3: expr-inline2 { $$ = $1; }
          | expr-inline3 '+' expr-inline2 { $$ = PS.onAdd(*$1, *$3); }
          | expr-inline3 '-' expr-inline2 { $$ = PS.onSub(*$1, *$3); }
expr-inline2: expr-inline1 { $$ = $1; }
          | expr-inline2 '*' expr-inline1 { $$ = PS.onMul(*$1, *$3); }
          | expr-inline2 '/' expr-inline1 { $$ = PS.onDiv(*$1, *$3); }
          | expr-inline2 '%' expr-inline1 { $$ = PS.onMod(*$1, *$3); }
expr-inline1: unary { $$ = $1; }
          | expr-inline1 AS any-type { $$ = PS.onAs(*$1, *$3); }
          | unary DOUBLE_DOT unary { $$ = PS.onDefSeq(*$1, *$3); }
//      compound:
expr-compound: if { $$ = $1; }
             | for { $$ = $1; }
             | while { $$ = $1; }
             | end { $$ = $1; }
// kept out of expr-compound, which value positions such as arguments also accept.
assign-compound: expr-inline9 ASSIGN expr-compound { $$ = PS.onAssign(*$1, *$3); }
               | expr-inline9 ASSIGN assign-compound { $$ = PS.onAssign(*$1, *$3); }
               //| expr-inline9 ASSIGN lambda { $$ = PS.onAssign(*$1, *$3); }

block: allstmt { $$ = PS.onBlock($1); }
     | block allstmt { $$ = PS.onBlock($1->cast<blockExpr>(), $2); }

indentblock: NEWLINE INDENT block DEDENT { $$ = $3; }
           | ':' allstmt-chain NEWLINE { $$ = $2; }
           | ':' all-expr-compound { $$ = PS.onBlock($2); }
           | ':' allstmt-chain ';' all-expr-compound {
            $$ = PS.onBlock($2->cast<blockExpr>(), $4);
         } | ':' ';' NEWLINE { $$ = PS.onBlock(); }

indentDefBlock: NEWLINE INDENT defblock DEDENT { $$ = $3; }
              | ':' def-stmt-chain NEWLINE { $$ = $2; }
              | ':' def-expr-compound { $$ = PS.onDefBlock($2); }
              | ':' def-stmt-chain ';' def-expr-compound {
                str exprLife($4);
                $$ = PS.onDefBlock($2, exprLife.get());
            } | ':' ';' NEWLINE { $$ = PS.onDefBlock(); }

defblock: def-stmt { $$ = PS.onDefBlock($1); }
        | defblock def-stmt {
        str lifeStmt($2);
        $$ = PS.onDefBlock($1, lifeStmt.get());
      }

declBlock: access NEWLINE {
            // ??
       } | declBlock access NEWLINE {
            // ??
       }
indentDeclBlock: NEWLINE INDENT declBlock DEDENT {
                // ??
             } | ':' allstmt-chain NEWLINE {
                // TODO: allstmt should be declstmt.
                // for preventing reduce/reduce conflict, I need to declare allstmt on here rule.
                // ??
             }

//  stmt:
//      normal:
expr-inline: expr-inline9 { $$ = $1; }
         | expr-inline9 ASSIGN expr-inline { $$ = PS.onAssign(*$1, *$3); }
         | expr-inline9 ADD_ASSIGN expr-inline9 { $$ = PS.onAddAssign(*$1, *$3); }
         | expr-inline9 SUB_ASSIGN expr-inline9 { $$ = PS.onSubAssign(*$1, *$3); }
         | expr-inline9 MUL_ASSIGN expr-inline9 { $$ = PS.onMulAssign(*$1, *$3); }
         | expr-inline9 DIV_ASSIGN expr-inline9 { $$ = PS.onDivAssign(*$1, *$3); }
         | expr-inline9 MOD_ASSIGN expr-inline9 { $$ = PS.onModAssign(*$1, *$3); }
         | ret-inline { $$ = $1; }
         | break { $$ = $1; }
         | next { $$ = $1; }
stmt: stmt-inline { $$ = $1; }
    | stmt-compound { $$ = $1; }
stmt-inline: expr-inline NEWLINE { $$ = $1; }
stmt-compound: ret-compound { $$ = $1; }
             | expr-compound { $$ = $1; }
             | matching { $$ = $1; }
             | assign-compound { $$ = $1; }

//      def:
def-expr-inline: with-inline { $$ = $1; }
               | def-prop-inline { $$ = $1; }
               | abstract-func {
                $$ = PS.onAbstractFunc(*$1->cast<func>());
             }
def-expr-compound: with-compound { $$ = $1; }
                 | def-obj { $$ = $1; }
                 | def-func { $$ = $1; }
                 | def-ctor { $$ = $1; }
                 | def-prop-compound { $$ = $1; }
def-stmt: def-expr-inline NEWLINE { $$ = $1; }
        | def-expr-compound { $$ = $1; }
        | annotations def-expr-inline NEWLINE {
            tstr<annotations> annosLife($1);
            $$ = PS.onAnnotate(*annosLife, $2);
      } | annotations def-expr-compound {
            tstr<annotations> annosLife($1);
            $$ = PS.onAnnotate(*annosLife, $2);
      }
annotations: annotation { $$ = PS.onAnnotations($1); }
           | annotations annotation { $$ = PS.onAnnotations(*$1, $2); }
annotation: ':' NAME NEWLINE {
            $$ = PS.onAnnotation(*$2, *new args());
            delete $2;
        } | ':' NAME func-call-tuple NEWLINE {
            $$ = PS.onAnnotation(*$2, *$3);
            delete $2;
        }
def-stmt-chain: def-expr-inline { $$ = PS.onDefBlock($1); }
              | def-stmt-chain ';' def-expr-inline {
                str lifeItem($3);
                $$ = PS.onDefBlock($1, lifeItem.get());
            }

//      all:
all-expr-compound: expr-compound { $$ = $1; }
                 | def-expr-compound { $$ = $1; }
                 | assign-compound { $$ = $1; }
allstmt: stmt { $$ = $1; }
       | def-stmt { $$ = $1; }
allstmt-chain: allstmt-chain-item { $$ = PS.onBlock($1); }
             | allstmt-chain ';' allstmt-chain-item {
                $$ = PS.onBlock($1->cast<blockExpr>(), $3);
           }
allstmt-chain-item: expr-inline { $$ = $1; }
                  | def-expr-inline { $$ = $1; }

//  access:
access: call-access { $$ = $1; }
      | type { $$ = $1; }
call-access: type params {
            tstr<narr> paramsLife(*$2);
            $$ = PS.onCallAccess(*$1, *paramsLife);
         }

callable-special-func-name: GET {
                            $$ = PS.onGet(*$1);
                            delete $1;
                        } | SET {
                            $$ = PS.onGet(*$1);
                            delete $1;
                        }

//  func:
func-call: type func-call-tuple {
        tstr<narr> argsLife($2);
        str typeLife($1);
        $$ = PS.onEvalExpr(*typeLife, *argsLife);
       } | func-call func-call-tuple {
        tstr<narr> argsLife($2);
        str exprLife($1);
        $$ = PS.onEvalExpr(*$1, *$2);
       } | callable-special-func-name func-call-tuple {
        tstr<narr> argsLife($2);
        str nameLife($1);
        $$ = PS.onEvalExpr(*nameLife, *argsLife);
       }

//  tuple:
tuple: '(' tuple-items ')' { $$ = $2; }
     | '(' ')' { $$ = PS.onTuple(); }
tuple-item: expr-inline9 { $$ = $1; }
          | expr-compound { $$ = $1; }
tuple-items: tuple-item { $$ = PS.onTuple(*$1); }
           | tuple-items ',' tuple-item { $$ = PS.onTuple(*$1, *$3); }
func-call-tuple: '(' func-call-tuple-items ')' { $$ = $2; }
               | '(' ')' { $$ = PS.onFuncCallTuple(); }
func-call-tuple-item: expr-inline9 { $$ = $1; }
                    | expr-compound { $$ = $1; }
                    | lambda { $$ = $1; }
func-call-tuple-items: func-call-tuple-item {
                        $$ = PS.onFuncCallTuple(*$1);
                   } | func-call-tuple-items ',' func-call-tuple-item {
                        $$ = PS.onFuncCallTuple(*$1, *$3);
                   }
params: '(' param-items ')' { $$ = $2; }
param-items: def-prop-without-value {
            $$ = PS.onParams($1 TO(template cast<defPropExpr>()));
         } | param-items ',' def-prop-without-value {
            $$ = PS.onParams(*$1, $3 TO(template cast<defPropExpr>()));
         }

//  type:
type: _VOID_ { $$ = PS.onPrimitive<nVoid>(); }
    | _INT_ { $$ = PS.onPrimitive<nInt>(); }
    | _BYTE_ { $$ = PS.onPrimitive<nByte>(); }
    | _STR_ { $$ = PS.onPrimitive<nStr>(); }
    | _BOOL_ { $$ = PS.onPrimitive<nBool>(); }
    | FLT { $$ = PS.onPrimitive<nFlt>(); }
    | NAME {
        $$ = PS.onGet(*$1);
        delete $1;
  } | type OPEN_CLOSE_SQUARE_BRACKET { $$ = PS.onGetArray(*$1); }
    | NAME typeparams {
        tstr<args> argsLife($2);
        $$ = PS.onGetGeneric(*$1, *argsLife);
        delete $1;
  }

typeparams: '<' typenames '>' { $$ = $2; }
//          a type inside of other object. only for where nothing but a type may come,
//          since it can't be told from accessing a property.
dot-type: name-access { $$ = $1; }
        | dot-type OPEN_CLOSE_SQUARE_BRACKET { $$ = PS.onGetArray(*$1); }
any-type: type { $$ = $1; }
        | dot-type { $$ = $1; }
typenames: any-type { $$ = PS.onTypeNames(*$1); }
         | typenames ',' any-type { $$ = PS.onTypeNames(*$1, *$3); }

//  keyword:
//      branch:
if: IF expr-inline9 indentblock {
    $$ = PS.onIf(*$2, *$3->cast<blockExpr>());
} | IF expr-inline9 indentblock _ELSE_ indentblock {
    $$ = PS.onIf(*$2, *$3->cast<blockExpr>(), *$5->cast<blockExpr>());
} | IF expr-inline9 indentblock _ELSE_ if {
    $$ = PS.onIf(*$2, *$3->cast<blockExpr>(), *$5->cast<ifExpr>());
}

ret-inline: RET { $$ = PS.onRet(); }
          | RET expr-inline9 { $$ = PS.onRet(*$2); }
ret-compound: RET expr-compound { $$ = PS.onRet(*$2); }

next: NEXT { $$ = PS.onNext(); }

break: BREAK { $$ = PS.onBreak(); }

matching: expr-inline9 NEWLINE INDENT matchers DEDENT {
            // ??
      }
matchers: matcher-item {
            // ??
      } | matchers matcher-item {
            // ??
      }
matcher-item: _IN_ expr-inline5 indentblock {
                // ??
          } | IS any-type indentblock {
                // ??
          } | matcher-equal-rhs indentblock {
                // ??
          } | '>' expr-inline6 indentblock {
                // ??
          } | '<' expr-inline6 indentblock {
                // ??
          } | GE expr-inline6 indentblock {
                // ??
          } | LE expr-inline6 indentblock {
                // ??
          } | EQ expr-inline6 indentblock {
                // ??
          } | NE expr-inline6 indentblock {
                // ??
          }
matcher-equal-rhs: expr-inline9 {
                    // ??
               } | matcher-equal-rhs ',' expr-inline9 {
                    // ??
               }

//      loop:
while: _WHILE_ expr-inline9 indentblock {
     $$ = PS.onWhile(*$2, *$3->cast<blockExpr>());
   }

for: FOR NAME _IN_ expr-inline9 indentblock {
    $$ = PS.onFor(std::string(*$2), *$4, *$5->cast<blockExpr>());
    delete $2;
 }

//      define:
//          value:
def-prop-inline: def-prop-without-value { $$ = $1; }
              | def-prop-value { $$ = $1; }
def-prop-without-value: visibility NAME dot-type {
                        $$ = PS.onDefProp(*$1, *$2, *$3);
                        delete $2;
                    } | NAME dot-type {
                        $$ = PS.onDefProp(*$1, *$2);
                        delete $1;
                    } | NAME type {
                        $$ = PS.onDefProp(*$1, *$2);
                        delete $1;
                    } | visibility NAME type {
                        $$ = PS.onDefProp(*$1, *$2, *$3);
                        delete $2;
                    } | type '`' {
                        $$ = PS.onDefProp(*$1);
                    } | visibility type '`' {
                        $$ = PS.onDefProp(*$1, *$2);
                    }
def-prop-value: visibility NAME DEFASSIGN expr-inline9 {
                $$ = PS.onDefAssign(*$1, *$2, $4);
                delete $2;
            } | def-prop-without-value DEFASSIGN expr-inline9 {
                str propLife($1);
                $$ = PS.onDefAssign(propLife->cast<defPropExpr>(), $3);
            } | NAME DEFASSIGN expr-inline9 {
                $$ = PS.onDefAssign(*$1, $3);
                delete $1;
            }
def-prop-accessor: NEWLINE INDENT def-prop-accessor-items DEDENT {
                   // ??
               }
def-prop-accessor-item: visibility NAME indentblock {
                        // ??
                        // TODO: NAME should 'get' or 'set'
                    } | NAME indentblock {
                        // ??
                        // TODO: NAME should 'get' or 'set'
                    }
def-prop-accessor-items: def-prop-accessor-item {
                        // ??
                     } | def-prop-accessor-items def-prop-accessor-item {
                        // ??
                     }

def-prop-compound: visibility NAME DEFASSIGN expr-compound {
                    $$ = PS.onDefAssign(*$1, *$2, $4);
                    delete $2;
               } | NAME DEFASSIGN expr-compound {
                    $$ = PS.onDefAssign(*$1, $3);
                    delete $1;
               } | def-prop-inline def-prop-accessor {
                    // ??
               }

//          func:
abstract-func: visibility call-access any-type {
                str accessLife(*$2);
                $$ = PS.onFuncSignature(*$1, *accessLife->cast<getExpr>(), $3);
           } | call-access any-type {
                str accessLife(*$1);
                $$ = PS.onFuncSignature(*accessLife->cast<getExpr>(), $2);
           } | visibility type '(' ')' any-type {
                $$ = PS.onFuncSignature(*$1, *$2, $5);
           } | type '(' ')' any-type {
                $$ = PS.onFuncSignature(*$1, $4);
           }

def-func: abstract-func indentblock {
        $$ = PS.onFunc(*($1->cast<func>()), *$2->cast<blockExpr>());
     }

def-ctor: visibility CTOR params indentblock {
        tstr<narr> paramsLife(*$3);
        $$ = PS.onCtor(*$1, *$3, *$4->cast<blockExpr>());
      } | CTOR params indentblock {
        tstr<narr> paramsLife(*$2);
        $$ = PS.onCtor(*$2, *$3->cast<blockExpr>());
      } | visibility CTOR '(' ')' indentblock {
        $$ = PS.onCtor(*$1, *$5->cast<blockExpr>());
      } | CTOR '(' ')' indentblock {
        $$ = PS.onCtor(*$4->cast<blockExpr>());
      }

end: END indentblock {
    $$ = PS.onEnd(*$2->cast<blockExpr>());
 }

lambda: lambda-default { $$ = $1; }
      | lambda-deduction {
      // ??
    }
lambda-default: tuple any-type indentblock {
                // TODO: tuple should be checked whether it's defPropExpr or getExpr.
                // ??
            } | params any-type indentblock {
                tstr<narr> paramsLife(*$1);
                $$ = PS.onLambda(*$1, *$2, *$3->cast<blockExpr>());
            }
lambda-deduction: tuple indentblock {
                // TODO: tuple should be checked whether it's defPropExpr or getExpr.
                // ??
              } | params indentblock {
                // ??
              }

//          obj:
def-obj: def-obj-default { $$ = $1; }
       | def-obj-call-complete { $$ = $1; }
       | def-obj-generic-default { $$ = $1; }
       | def-obj-generic-call-complete { $$ = $1; }
def-obj-default: DEF NAME indentDefBlock {
                $$ = PS.onDefOrigin(std::string(*$2), *$3);
                delete $2;
             }
def-obj-call-complete: DEF NAME func-call-tuple indentDefBlock {
                        tstr<narr> argsLife($3);
                        $$ = PS.onDefOrigin(std::string(*$2), *argsLife, *$4);
                   }
def-obj-generic-default: DEF NAME typeparams indentDefBlock {
                        tstr<args> argsLife($3);
                        $$ = PS.onDefObjGeneric(*$2, *argsLife, *$4);
                        delete $2;
                     }
def-obj-generic-call-complete: DEF NAME typeparams func-call-tuple indentDefBlock {
                                tstr<args> paramsLife($3);
                                tstr<narr> argsLife($4);
                                $$ = PS.onDefObjGeneric(*$2, *paramsLife, *argsLife, *$5);
                            }

//              container:
def-array-value: '{' tuple-items '}' { $$ = PS.onDefArray(*$2); }
               | '{' tuple-items ',' '}' { $$ = PS.onDefArray(*$2); }
               | '{' '}' {
                    tstr<args> emptyArgs(PS.onTuple());
                    $$ = PS.onDefArray(*emptyArgs);
                }

//              with:
with-inline: WITH expr-inline9 {
            // ??
         }

with-compound: with-inline indentblock {
                // ??
           } | with-inline ONLY indentDeclBlock {
                // ??
           }

//  predefined-type:
pod: POD name-access NEWLINE { $$ = PS.onPod(*$2); }
    | POD NAME NEWLINE {
        $$ = PS.onPod(*$2);
        delete $2;
  } | %empty { $$ = PS.onPod(); }

%%

/*  ============================================================================================
    |                                         EPILOGUE                                         |
    ============================================================================================  */

static std::string traceErr(const yypcontext_t* ctx, yyscan_t scanner) {
    constexpr nint TOKEN_MAX = 5;
    yysymbol_kind_t tokens[TOKEN_MAX];
    ncnt expected = yypcontext_expected_tokens(ctx, tokens, TOKEN_MAX);
    WHEN(expected <= 0).ret("nothing");

    std::stringstream ss;
    ss << "'" << yysymbol_name(tokens[0]) << "'";
    for(int n=1; n < expected ;n++)
        ss << ", '" << yysymbol_name(tokens[n]) << "'";
    return ss.str();

    // TODO: high quality error trace..
}

// when bison claims that it can't parse any further, this func will be called.
// it means that error recovery has been failed already.
static int yyreport_syntax_error(const yypcontext_t* ctx, yyscan_t scanner) {
    yysymbol_kind_t symbol = yypcontext_token(ctx);
    PS.onSrcArea(*yypcontext_location(ctx));
    PS.onParseErr(traceErr(ctx, scanner), yysymbol_name(symbol));

    return _onEndParse(scanner), 0;
}

static void _onEndParse(yyscan_t scanner) {
    yyset_lineno(0, scanner);
}

std::string getTokenName(int tok) {
    WHEN(tok <= 127).ret(std::string(1, tok));

    auto token = YYTRANSLATE(tok);
    return std::string(yysymbol_name(token));
}

// errors except syntax will come here. for instance, when available memory doesn't exist.
void yyerror(YYLTYPE* loc, yyscan_t scanner, const char* msg) {
    BY_WHEN.exErr(errCode::MSG, PS.getReport(), msg);
}
