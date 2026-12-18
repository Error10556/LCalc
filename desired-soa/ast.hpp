#pragma once
#include "astlib-define-macros.include"
#include "astlib-loc-primitives.hpp"
#include "astlib.hpp"
#include "positional-token.hpp"
#define BNFC_ASTLIB_USER_NSENTER namespace LC {
#define BNFC_ASTLIB_USER_NSEXIT }
#define BNFC_ASTLIB_USER_NSPREFIX LC::

namespace ast {

/*******************/
/*  Custom Tokens  */
/*******************/

namespace LC {

using SpecialBegin = String;
using SpecialEnd = lib::PositionalTokenPtr;

}  // namespace LC

/****************/
/*  Categories  */
/****************/

BNFC_ASTLIB_PREDEF_LABEL(Abstraction);
BNFC_ASTLIB_PREDEF_LABEL(Application);
BNFC_ASTLIB_PREDEF_LABEL(Variable);
BNFC_ASTLIB_PREDEF_LABEL(StringExpr);
BNFC_ASTLIB_PREDEF_LABEL(IntegerExpr);
BNFC_ASTLIB_PREDEF_LABEL(DoubleExpr);
BNFC_ASTLIB_PREDEF_LABEL(CharExpr);
BNFC_ASTLIB_PREDEF_LABEL(SpecialExpr);

BNFC_ASTLIB_DEFINE_CAT(Expr, Abstraction, Application, Variable, StringExpr, IntegerExpr,
                       DoubleExpr, CharExpr, SpecialExpr);

BNFC_ASTLIB_PREDEF_LABEL(AProgram);
BNFC_ASTLIB_DEFINE_CAT(Program, AProgram);

/*********************/
/*  List Categories  */
/*********************/

namespace LC {

using ListExpr = lib::Array<Expr>;

}  // namespace LC

/*****************/
/*  Rule Labels  */
/*****************/

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(AProgram, Program, 0, 1)

namespace LC {
class AProgram final {
    BNFC_ASTLIB_DEFINE_LABEL(AProgram, Program, false, 1, 0, 0, 0, 0, 0,
                             lib::NodePtr<ListExpr> ListExpr_)
        : BNFC_ASTLIB_CONSTRUCTOR(AProgram, ListExpr_);

    lib::NodePtr<ListExpr> ListExpr_() const;
    void ListExpr_(lib::NodePtr<ListExpr> value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        return ListExpr_();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(Abstraction, Expr, 0, 2);

namespace LC {
class Abstraction final {
    BNFC_ASTLIB_DEFINE_LABEL(Abstraction, Expr, true, 1, 1, 0, 0, 0, 0, Ident Ident_, Expr Expr_)
        : BNFC_ASTLIB_CONSTRUCTOR(Abstraction, Ident_, Expr_);

    const Ident& Ident_() const;
    Ident& Ident_();
    void Ident_(const Ident& value);
    void Ident_(Ident&& value);
    Expr Expr_() const;
    void Expr_(Expr value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 2)
    decltype(auto) get() const {
        if constexpr (I == 0) {
            if constexpr (StringsByRefs)
                return base.template string<0>();
            else
                return Ident(Ident_());
        } else
            return Expr_();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(Application, Expr, 1, 2);

namespace LC {
class Application final {
    BNFC_ASTLIB_DEFINE_LABEL(Application, Expr, true, 2, 0, 0, 0, 0, 0, Expr Expr_1, Expr Expr_2)
        : BNFC_ASTLIB_CONSTRUCTOR(Application, Expr_1, Expr_2);

    Expr Expr_1() const;
    void Expr_1(Expr value);
    Expr Expr_2() const;
    void Expr_2(Expr value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 2)
    decltype(auto) get() const {
        if constexpr (I == 0)
            return Expr_1();
        else
            return Expr_2();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(Variable, Expr, 2, 1);

namespace LC {
class Variable final {
    BNFC_ASTLIB_DEFINE_LABEL(Variable, Expr, true, 0, 1, 0, 0, 0, 0, Ident Ident_)
        : BNFC_ASTLIB_CONSTRUCTOR(Variable, Ident_);

    const Ident& Ident_() const;
    Ident& Ident_();
    void Ident_(const Ident& value);
    void Ident_(Ident&& value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        {
            if constexpr (StringsByRefs)
                return base.template string<0>();
            else
                return Ident(Ident_());
        }
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(StringExpr, Expr, 0, 1);

namespace LC {
class StringExpr final {
    BNFC_ASTLIB_DEFINE_LABEL(StringExpr, Expr, true, 0, 1, 0, 0, 0, 0, String String_)
        : BNFC_ASTLIB_CONSTRUCTOR(StringExpr, String_);

    const String& String_() const;
    String& String_();
    void String_(const String& value);
    void String_(String&& value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        {
            if constexpr (StringsByRefs)
                return base.template string<0>();
            else
                return String(String_());
        }
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(IntegerExpr, Expr, 0, 1);

namespace LC {
class IntegerExpr final {
    BNFC_ASTLIB_DEFINE_LABEL(IntegerExpr, Expr, true, 0, 0, 0, 1, 0, 0, Integer Integer_)
        : BNFC_ASTLIB_CONSTRUCTOR(IntegerExpr, Integer_);

    Integer Integer_() const;
    void Integer_(Integer value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        return Integer_();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(DoubleExpr, Expr, 0, 1);

namespace LC {
class DoubleExpr final {
    BNFC_ASTLIB_DEFINE_LABEL(DoubleExpr, Expr, true, 0, 0, 1, 0, 0, 0, Double Double_)
        : BNFC_ASTLIB_CONSTRUCTOR(DoubleExpr, Double_);

    Double Double_() const;
    void Double_(Double value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        return Double_();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(CharExpr, Expr, 0, 1);

namespace LC {
class CharExpr final {
    BNFC_ASTLIB_DEFINE_LABEL(CharExpr, Expr, true, 0, 0, 0, 0, 1, 0, Char Char_)
        : BNFC_ASTLIB_CONSTRUCTOR(CharExpr, Char_);

    Char Char_() const;
    void Char_(Char value);
    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        return Char_();
    }
};

}  // namespace LC

BNFC_ASTLIB_DEFINE_LABEL_TRAITS(SpecialExpr, Expr, 0, 3);

namespace LC {
class SpecialExpr final {
    BNFC_ASTLIB_DEFINE_LABEL(SpecialExpr, Expr, true, 2, 1, 0, 0, 0, 0, SpecialBegin SpecialBegin_,
                             Expr Expr_, SpecialEnd SpecialEnd_)
        : BNFC_ASTLIB_CONSTRUCTOR(SpecialExpr, std::move(SpecialBegin_), Expr_, SpecialEnd_);

    const SpecialBegin& SpecialBegin_() const;
    SpecialBegin& SpecialBegin_();
    void SpecialBegin_(const SpecialBegin& value);
    void SpecialBegin_(SpecialBegin&& value);
    Expr Expr_() const;
    void Expr_(Expr value);
    SpecialEnd SpecialEnd_() const;
    void SpecialEnd_(SpecialEnd value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 3)
    decltype(auto) get() const {
        if constexpr (I == 0) {
            if constexpr (StringsByRefs)
                return base.template string<0>();
            else
                return SpecialBegin(SpecialBegin_());
        } else if constexpr (I == 1)
            return Expr_();
        else
            return SpecialEnd_();
    }
};

}  // namespace LC

/***************/
/*  Functions  */
/***************/

namespace LC {
template <lib::concepts::is_ast_primary TAst, lib::concepts::is_location_struct Location>
inline Expr fn_id(TAst& ast [[maybe_unused]], const Location& loc, Ident ident) {
    auto construct = [&]<lib::concepts::is_node TNode>(auto&&... args) {
        auto res = TNode(ast, std::forward<decltype(args)>(args)...).pointer();
        ast.template annotation<Location>(res) = loc;
        return res;
    };
    struct {
        auto operator()(lib::concepts::is_node_ptr auto p) { return lib::deep_copy(ast, ast, p); }
        auto operator()(lib::concepts::is_token auto& t) { return t; }
    } clone;
    auto ident_2 = clone(ident);
    return construct<Abstraction>(std::move(ident), construct<Variable>(std::move(ident_2)));
}

template <lib::concepts::is_ast_primary TAst, lib::concepts::is_location_struct Location>
inline Expr fn_const(TAst& ast [[maybe_unused]], Ident ident) {
    auto construct = [&]<lib::concepts::is_node TNode>(auto&&... args) {
        auto res = TNode(ast, std::forward<decltype(args)>(args)...).pointer();
        ast.template annotation<Location>(res) = loc;
        return res;
    };
    struct Clone {
        TAst* ast;
        explicit Clone(TAst& ast) : ast(&ast) {}
        auto operator()(lib::concepts::is_node_ptr auto p) { return lib::deep_copy(ast, ast, p); }
        auto operator()(lib::concepts::is_token auto& t) { return t; }
    } clone;
    auto ident_2 = clone(ident);
    return construct<Abstraction>(std::move(ident), fn_id(ast, loc, std::move(ident_2)));
}
}  // namespace LC

}  // namespace ast

#include "astlib-undef-macros.include"
