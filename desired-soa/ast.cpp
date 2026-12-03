#include "ast.hpp"

namespace ast::LC {

AProgram::AProgram(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                   lib::NodePtr<ListExpr> ListExpr_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<AProgram>,
           {lib::detail::NodePtr_privates::Index(ListExpr_)}) {}
lib::NodePtr<ListExpr> AProgram::ListExpr_() const {
    return lib::detail::NodePtr_privates::Create<lib::NodePtr<ListExpr>>(
        base.template pointer<0>());
}
void AProgram::ListExpr_(lib::NodePtr<ListExpr> value) {
    base.template pointer<0>(lib::detail::NodePtr_privates::Index(value));
}
Abstraction::Abstraction(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                         Ident Ident_, Expr Expr_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<Abstraction>,
           {lib::detail::NodePtr_privates::Index(Expr_), std::move(Ident_)}) {}
const Ident& Abstraction::Ident_() const { return base.template string<0>(); }
Ident& Abstraction::Ident_() { return base.template string<0>(); }
void Abstraction::Ident_(const Ident& value) { base.template string<0>() = value; }
void Abstraction::Ident_(Ident&& value) { base.template string<0>() = std::move(value); }
Expr Abstraction::Expr_() const {
    return lib::detail::NodePtr_privates::Create<Expr>(base.template pointer<0>());
}
void Abstraction::Expr_(Expr value) {
    base.template pointer<0>(lib::detail::NodePtr_privates::Index(value));
}
Application::Application(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                         Expr Expr_1, Expr Expr_2)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<Application>,
           {lib::detail::NodePtr_privates::Index(Expr_1),
            lib::detail::NodePtr_privates::Index(Expr_2)}) {}
Expr Application::Expr_1() const {
    return lib::detail::NodePtr_privates::Create<Expr>(base.template pointer<0>());
}
void Application::Expr_1(Expr value) {
    base.template pointer<0>(lib::detail::NodePtr_privates::Index(value));
}
Expr Application::Expr_2() const {
    return lib::detail::NodePtr_privates::Create<Expr>(base.template pointer<1>());
}
void Application::Expr_2(Expr value) {
    base.template pointer<1>(lib::detail::NodePtr_privates::Index(value));
}

Variable::Variable(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                   Ident Ident_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<Variable>, {std::move(Ident_)}) {}
const Ident& Variable::Ident_() const { return base.template string<0>(); }
Ident& Variable::Ident_() { return base.template string<0>(); }
void Variable::Ident_(const Ident& value) { base.template string<0>() = value; }
void Variable::Ident_(Ident&& value) { base.template string<0>() = std::move(value); }

StringExpr::StringExpr(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                       String String_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<StringExpr>, {std::move(String_)}) {}
const String& StringExpr::String_() const { return base.template string<0>(); }
String& StringExpr::String_() { return base.template string<0>(); }
void StringExpr::String_(const String& value) { base.template string<0>() = value; }
void StringExpr::String_(String&& value) { base.template string<0>() = std::move(value); }

IntegerExpr::IntegerExpr(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                         Integer Integer_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<IntegerExpr>, {Integer_}) {}
Integer IntegerExpr::Integer_() const { return base.template get_scalar_token<Integer, 0>(); }
void IntegerExpr::Integer_(Integer value) { base.template set_scalar_token<Integer, 0>(value); }

DoubleExpr::DoubleExpr(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                       Double Double_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<DoubleExpr>, {Double_}) {}
Double DoubleExpr::Double_() const { return base.template get_scalar_token<Double, 0>(); }
void DoubleExpr::Double_(Double value) { base.template set_scalar_token<Double, 0>(value); }

CharExpr::CharExpr(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                   Char Char_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<CharExpr>, {Char_}) {}
Char CharExpr::Char_() const { return base.template get_scalar_token<Char, 0>(); }
void CharExpr::Char_(Char value) { base.template set_scalar_token<Char, 0>(value); }

SpecialExpr::SpecialExpr(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo reserved_space,
                         SpecialBegin SpecialBegin_, Expr Expr_, SpecialEnd SpecialEnd_)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<SpecialExpr>,
           {lib::detail::NodePtr_privates::Index(Expr_), std::move(SpecialBegin_),
            std::move(SpecialEnd_)}) {}
const SpecialBegin& SpecialExpr::SpecialBegin_() const { return base.template string<0>(); }
SpecialBegin& SpecialExpr::SpecialBegin_() { return base.template string<0>(); }
void SpecialExpr::SpecialBegin_(const SpecialBegin& value) { base.template string<0>() = value; }
void SpecialExpr::SpecialBegin_(SpecialBegin&& value) {
    base.template string<0>() = std::move(value);
}
Expr SpecialExpr::Expr_() const {
    return lib::detail::NodePtr_privates::Create<Expr>(base.template pointer<0>());
}
void SpecialExpr::Expr_(Expr value) {
    base.template pointer<0>(lib::detail::NodePtr_privates::Index(value));
}
const SpecialEnd& SpecialExpr::SpecialEnd_() const { return base.template string<1>(); }
SpecialEnd& SpecialExpr::SpecialEnd_() { return base.template string<1>(); }
void SpecialExpr::SpecialEnd_(const SpecialEnd& value) { base.template string<1>() = value; }
void SpecialExpr::SpecialEnd_(SpecialEnd&& value) { base.template string<1>() = std::move(value); }

}  // namespace ast::LC
