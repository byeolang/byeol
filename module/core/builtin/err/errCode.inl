// common:
PAIRX(UNKNOWN, "unknown")
PAIRX(MSG, "%s")
PAIRX(IS_NUL, "%s is null")
PAIRX(FILE_NOT_OPEN, "can't open %s file.")

// location:
PAIRX(NO_ROW_INFO, "this expr doesn't have row info")
PAIRX(NO_COL_INFO, "this expr doesn't have col info")

// node:
PAIRX(CANT_ACCESS, "there is no '%s' in '%s'")
PAIRX(AMBIGIOUS_ACCESS, "ambigious access found on '%s'")
PAIRX(DUP_VAR, "duplicated variable '%s' found")
PAIRX(ACCESS_TO_INCOMPLETE, "accesses to incomplete object")

// obj:
PAIRX(CANT_CAST_TO_NODE, "obj can't be cast into node class")
PAIRX(OBJ_WRONG_ARGS, "%s can't eval with this argument types '%s'. they should be '%s'")
PAIRX(OBJ_ALREADY_EXIST, "\'%s\' object already exists at %s")

// func:
PAIRX(FUNC_DONT_HAVE_ME, "parameters of func not included 'me'")
PAIRX(FUNC_REDIRECTED_OBJ, "all funcs should be redirected by object")
PAIRX(MAIN_FUNC_RET_TYPE, "\'main\' func return type should be int or void")
PAIRX(ALREADY_DEFINED_FUNC, "same name and params of the func '%s' was already defined in this scope")
PAIRX(ALREADY_DEFINED_IDENTIFIER, "same identifier of func '%s' was already defined in this scope")
PAIRX(RETURN_VALUE_IS_NUL, "return value of %s() was null.")

// ctor:
PAIRX(CTOR_NOT_IN_DEF_OBJ, "ctor should be inside of 'def' block.")

// parser:
PAIRX(SYNTAX_ERR, "syntax error %s expected, but %s found")
PAIRX(UNEXPECTED_TOK, "unexpected token '%s' found")
PAIRX(WRONG_INDENT_LV,
    "invalid indentation level found. expected %d columns but it was %d. I'm assuming you were "
    "trying to give %d columns")
PAIRX(PARSING_HAS_ERR, "parsing has done. but something went wrong: %d")
PAIRX(NO_SRC, "source code not provided")
PAIRX(SRC_EMPTY, "source code was empty string.")
PAIRX(NO_FUNC_REGISTERED, "there is no func info registering")

// number:
PAIRX(INT_LITERAL_TOO_BIG, "%s doesn't fit in int. write it like this: \"%s\" as ctype.int64")
PAIRX(DIVIDED_BY_ZERO, "can't divide %s by 0")
PAIRX(WRONG_SHIFT, "can't '%s' by %s bits")
PAIRX(NUL_PTR, "can't '%s' a null pointer")
PAIRX(NEGATIVE_LEN, "the length can't be negative: %d")
PAIRX(WRONG_OP, "can't use '%s' operator with %s type")

// annotation:
PAIRX(ANNOTATION_NOT_EXIST, "there is no annotation named ':%s'")
PAIRX(ANNOTATION_ARG_NOT_LITERAL, "':%s' takes only literals like a string or a number")
PAIRX(ANNOTATION_NEEDS_STR, "':%s' needs a string which isn't empty")
PAIRX(ANNOTATION_TWICE, "':%s' is already attached to this definition")

// starter:
PAIRX(NO_MAIN_FUNC, "there is 0 or more than 2 main() found.")

// thread:
PAIRX(THERE_IS_NO_FRAMES_IN_THREAD, "there is no frames in current thread.")
PAIRX(FRAME_DOESNT_HAVE_OBJ_SCOPE, "current frame doesn't have any obj scope.")
PAIRX(FRAME_DOESNT_HAVE_SCOPE_MATCHING_THIS_TYPE, "current frame doesn't have proper scope matching to %s.")

// pod:
PAIRX(POD_ONLY_ALLOW_VAR_ACCESS, "variable path only allowed when you define a pod")
PAIRX(NO_POD_TRAY, "pod tray hasn't been created before")
PAIRX(NO_POD, "no pod has been specified")
PAIRX(POD_NOT_MATCH, "pod %s expected, but it was %s")
PAIRX(POD_NOT_LOADED, "couldn't load the pod at `%s` path")

// expr:
PAIRX(NOT_EXPR, "\'%s\' isn't a expression")
PAIRX(EXPR_EVAL_NUL, "expression evaluated as null type")
//  defVar:
PAIRX(CANT_DEF_VAR, "definining variable '%s %s' wouldn't allowed here")
PAIRX(ALREADY_DEFINED_VAR, "variable '%s %s' was already defined in this scope")
PAIRX(HAS_NO_NAME, "variable should have a name")
PAIRX(NO_ORIGIN, "there is no origin %s object")
PAIRX(TYPE_NOT_EXIST, "when defines variable '%s', couldn't find the type of it.")
PAIRX(DONT_HAVE_CTOR, "%s's type doesn't have a constructor without parameter.")
PAIRX(TYPE_NOT_DEDUCED, "type can't be infered into meaningful one.")
PAIRX(NO_VOID_CONTAINER, "you can't make a void container")
PAIRX(TYPE_IS_NOT_PRE_EVALUATED, "there is something wrong in pre-evaluation to define %s variable.")
PAIRX(PROTECTED_NOT_ALLOWED_FOR_LOCAL, "you can't declare 'protected' modifier for a local variable, %s")
PAIRX(OVERRIDE_NOT_ALLOWED_FOR_LOCAL, "you can't decalre 'explicit-override' for a local varaible, %s")
PAIRX(MODIFIER_NOT_FOUND, "parser didn't make a modifier for this symbol, %s")
PAIRX(CANT_ACCESS_TO_PROTECTED_VARIABLE, "you can't access this %s variable. it's protected.")
PAIRX(EXPLICIT_TYPE_SHOULDNT_BE_NULL, "explicit type shouldn't be null when you define it.")
PAIRX(NO_VOID_VARIABLE, "you can't define a varaible as void type")
PAIRX(SHORT_DEF_VAR_ONLY_ALLOWED_TO_CUSTOM_TYPE, "short definition isn't allowed to array or primitive types")
PAIRX(COULDNT_MAKE_INSTANCE_UNEXPECTEDLY, "couldn't make an instance unexpectedly")
PAIRX(YOU_CANT_DEFINE_PROPERTY_WITH_ABSTRACT_FUNC, "you can't define property with abstract func")
//  defSeq:
PAIRX(SEQ_SHOULD_INT_COMPATIBLE, "start and end of a sequence should be sort of an int.")
//  assign:
PAIRX(TYPE_NOT_COMPATIBLE, "rhs type '%s' is not compatible to lhs '%s' of this assigment")
PAIRX(ASSIGN_TO_RVALUE, "you can't assign %s to this unamed %s. please define it first")
PAIRX(ASSIGN_TO_CONST, "to assign value to '%s' const object is not allowed")
PAIRX(ASSIGN_TO_FUNC, "you can't assign closure to a defined func")
PAIRX(COULDNT_GET_ITER_FOR_LHS, "couldn't get iterator for `%s`")
//  type:
PAIRX(CAST_NOT_AVAILABLE, "couldn't cast %s type as %s")
PAIRX(LHS_IS_NUL, "lhs of the expression is null")
PAIRX(RHS_IS_NUL, "rhs of the expression is null")
PAIRX(EXPR_SHOULDNT_BE_HERE, "expression shouldn't be here")
PAIRX(IMPLICIT_CAST_NOT_AVAILABLE, "couldn't implicit cast %s type as %s")
PAIRX(NUM_OUT_OF_RANGE, "%s is out of the range of %s type")
PAIRX(NOT_A_NUM, "'%s' isn't a number which %s type can have")
PAIRX(VOID_NOT_CAST, "casting to the void type isn't allowed")
PAIRX(CAST_TO_UNKNOWN, "cast to unknown type")
PAIRX(CTOR_CANT_CAST_TO_CLOSURE, "constructor can't be casted to a closure")
PAIRX(ARR_DOESNT_HAVE_TYPE_PARAM, "array doesn't have type parameter.")
PAIRX(ARR_RETURNING_SOMETHING, "block returning something can't be evaluated as an array.")
PAIRX(CONVERGE_INFO_IS_NULL, "couldn't converge types. some type info was null")
PAIRX(CONVERGE_INFO_NOT_ACCESSIBLE, "couldn't converge type of %s")
//  arithmetic operation:
PAIRX(LHS_IS_NOT_ARITH, "lhs '%s' is not arithmetic type")
PAIRX(RHS_IS_NOT_ARITH, "rhs '%s' is not arithmetic type")
//  defObj:
PAIRX(ORIGIN_OBJ_CANT_BE_CONST, "origin object can't be defined with 'const'")
PAIRX(COMPLETE_OBJ_BUT_NO_CTOR, "complete object should have a ctor without any parameters")
PAIRX(CANT_CALL_COMPLETE_FOR_INCOMPLETE, "incomplete object couldn't have any call complete.")
PAIRX(UNEXPECTED_ATTR, "unexpected attribute found")
//  generics:
PAIRX(SHOULD_TYPE_PARAM_NAME, "'%s' type parameter wasn't be defined as new name.")
PAIRX(MAKE_GENERIC_FAIL, "construction '%s' for generic obj has failed.")
PAIRX(GENERIC_TYPE_PARAM_DUPLICATED, "type parameter '%s' was duplicated.")
//  func-call:
PAIRX(FUNC_NOT_EXIST, "this func doesn't exist.")
PAIRX(DONT_KNOW_ME, "I don't know what the 'me' object is to call this func.")
//  retState:
PAIRX(BREAK_OUTSIDE_OF_LOOP, "use 'break' outside of a loop")
PAIRX(NEXT_OUTSIDE_OF_LOOP, "use 'next' outside of a loop")
PAIRX(LOOP_NO_RET_ARR, "loop expression didn't return an array")
//  if:
PAIRX(CONDITION_IS_EMPTY, "condition expression is empty")
PAIRX(CONDITION_CANT_CAST_TO_BOOL, "condition expression can't cast to bool type.")
//  getExpr:
PAIRX(WHAT_IS_THIS_IDENTIFIER, "I don't know what '%s' is.")
PAIRX(IDENTIFIER_ONLY, "You can't use type or generic for '%s'")
//  defAssign:
PAIRX(RHS_NOT_EVALUATED,
    "I can't define a new variable here because there is a problem with the expression on the "
    "right.")
PAIRX(VOID_CANT_DEFINED, "you can't define a variable to void type")
PAIRX(CANT_ASSIGN_RET, "rhs has 'ret' which is not appropriate to assign.")

// end:
PAIRX(END_ONLY_BE_IN_A_FUNC, "you've to use 'end' inside of a func.")

// func:("verify: arithmeticExpr: lhs & rhs should bind something.");
//
// WHEN_NUL(it.getLeft(), it.getRight())
//
PAIRX(PARAM_HAS_VAL, "parameter must take a form of '<name> <type>'")
PAIRX(FUNC_HAS_NO_NAME, "a function should have a name")
PAIRX(WRONG_RET_TYPE, "%s is not a valid return type")
PAIRX(NO_RET_TYPE, "return type is not specified")
PAIRX(NO_FUNC_INFO, "function info doesn't exist")
PAIRX(MAIN_SHOULD_HAVE_STMTS, "'main' function need to contain more than 1 statement inside")
PAIRX(RET_TYPE_NOT_MATCH, "return type is %s. and it's not valid to return type of func, %s")
PAIRX(PARAM_NOT_VOID, "parameter '%s' shouldn't be a void type")
PAIRX(FUNC_SHOULD_RETURN_SOMETHING, "function should return something")
PAIRX(RET_ERR_ON_CTOR, "returning err on function not allowed")

// closure:
PAIRX(NOT_CAPTURED, "closure don't capture any scopes.")
PAIRX(NOT_HAS_FUNC, "closure don't refer a func")
PAIRX(CANT_RETURN_A_CLOSURE, "it seems that you tried to return a closure of a func, but I couldn't")

// block:
PAIRX(RET_AT_MIDDLE_OF_BLOCK, "use 'ret' at last of block stmt.")
PAIRX(BLK_CANT_MAKE_FRAME, "block statement failed to construct frame structure")
PAIRX(THERE_IS_NO_BLOCK_STMT, "block statement expected, but couldn't find.")

// container:
PAIRX(ELEM_TYPE_IS_NUL, "there is no elem type")
PAIRX(ELEM_TYPE_DEDUCED_NUL, "elem type has been infered to null")
PAIRX(ELEM_TYPE_DEDUCED_WRONG, "elem type has been infered to %s type")
PAIRX(ELEM_TYPE_NOT_VOID, "elem type shouldn't be the void type")
PAIRX(CONTAINER_IS_NUL, "there is no container")
PAIRX(ITERATOR_IS_NUL, "null iterator has been used")
PAIRX(VALUE_IS_NUL, "tried to add/delete null value")
PAIRX(ITERATOR_NOT_BELONG_TO_CONTAINER, "this iterator is not belonged to this container.")
PAIRX(OUT_OF_RANGE, "given index '%d' is out of range. container's length is %d")
PAIRX(ITERATORS_ARENT_SAME_DIRECTION, "these iterators aren't same direction.")

// operator:
PAIRX(STRING_IS_NOT_PROPER_TO_OP, "string type isn't suitable to this operators.")
PAIRX(PARANTHESIS_WAS_TUPLE, "paranthesis was tuple only contains 1 expression")

// c binding:
PAIRX(CLIB_ONLY_FOR_DEF, "':clib' can be attached only to 'def' which has no type parameters")
PAIRX(C_WRONG_TARGET, "':c' can be attached only to 'def' or a function without a body, not to a variable")
PAIRX(C_NOT_TYPE, "`%s` isn't a type. only a typedef or a struct can be bound to 'def'")
PAIRX(C_NOT_FUNC,
    "'%s' needs exactly one declaration of a function of C, or a typedef of a pointer to a function. "
    "a typedef for others goes above the 'def' which has ':clib'")
PAIRX(C_FUNC_HAS_BODY, "'%s' has a body, but C already has it. remove one of ':c' or the body")
PAIRX(C_SYNTAX_ERR, "wrong declaration of C: %s")
PAIRX(C_NOT_SUPPORTED, "calling C isn't supported on this platform")
PAIRX(C_UNKNOWN_TYPE,
    "unknown type `%s` of C. is it a typo? if not, write its typedef by ':c' above the 'def' which has ':clib'")
PAIRX(C_FUNC_WITHOUT_LIB, "which library has `%s`? the 'def' around it needs ':clib'")
PAIRX(C_LIB_NOT_FOUND, "couldn't load the library `%s`. these were tried:%s")
PAIRX(C_FUNC_NOT_FOUND, "the library `%s` doesn't have `%s`")
PAIRX(C_PARAM_LEN_NOT_MATCH, "`%s` of C has %d param(s), but the one of byeol has %d")
PAIRX(C_PARAM_NOT_MATCH, "param '%s' is '%s', but it can't be `%s` of C%s")
PAIRX(C_RET_NOT_MATCH, "return type is '%s', but it can't have `%s` of C%s")
PAIRX(C_WRONG_VARIADIC,
    "param '%s' is '%s', which can't be passed as `...` of C. use int, ctype.int64, ctype.uint64, ctype.float64, str, "
    "ctype.ptr, or what has ':c' with a typedef")
PAIRX(C_ARG_FAILED, "couldn't pass '%s' to `%s` of C. see the error before this")
PAIRX(C_RET_FAILED, "couldn't take what `%s` of C returned. see the error before this")
PAIRX(C_WRONG_VALUE, "can't pass %s as `%s` of C")
PAIRX(C_STR_HAS_NUL, "a string of C ends at the first 0, but this has 0 in the middle. use ctype.buf instead")
PAIRX(C_NUL_STR, "C returned NULL instead of a string. declare the return type as ctype.ptr and check isNul() first")
PAIRX(C_TOO_LONG, "length %d is too long for `%s`. it should be %d at most")
PAIRX(C_FIELD_NOT_EXIST, "'%s' doesn't have the field '%s', which is `%s` in C%s")
PAIRX(C_FIELD_NOT_MATCH, "field '%s.%s' is '%s', but it can't be `%s` of C%s")
PAIRX(C_FIELD_EXTRA, "field '%s.%s' isn't in `%s` of C")
PAIRX(C_CALLBACK_NOT_MATCH, "'%s' is `%s`, but `%s` of C is needed")
PAIRX(C_CALLED_ON_WRONG_THREAD, "C called a function of byeol on another thread, which isn't supported. it got 0")
PAIRX(C_NOT_LINKED, "what '%s' is in C isn't known yet. declare all types it uses by ':c'")

// signal:
PAIRX(SIG_SEGV, "segmentation fault")
PAIRX(SIG_INT, "external interrupt")
PAIRX(SIG_ILL, "invalid program image")
PAIRX(SIG_ABORT, "abonormal termination condition")
PAIRX(SIG_FPE, "erroneous arithmetic operation")
PAIRX(SIG_TERM, "termination request")

// flag:
PAIRX(NO_SRC_FOUND_ON_THE_PATH, "there is no src file in the given path, `%s`")
