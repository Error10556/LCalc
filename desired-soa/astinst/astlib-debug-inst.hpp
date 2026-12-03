#pragma once
#include "../astlib-debug.hpp"
#include "../annotation.hpp"
#include "../ast.hpp"

namespace ast::lib::debug {

extern template ASTDump::ASTDump(const AST<>& ast);
extern template ASTDump::ASTDump(const AST<TravTime>& ast);
extern template void ASTDump::generate_labels<AST<>, LC::Program>(AST<>&, LC::Program);
extern template void ASTDump::generate_labels<AST<>, LC::Expr>(AST<>&, LC::Expr);
extern template void ASTDump::generate_labels<AST<>, lib::NodePtr<LC::ListExpr>>(AST<>&, lib::NodePtr<LC::ListExpr>);
extern template void ASTDump::generate_labels<AST<TravTime>, LC::Program>(AST<TravTime>&, LC::Program);
extern template void ASTDump::generate_labels<AST<TravTime>, LC::Expr>(AST<TravTime>&, LC::Expr);
extern template void ASTDump::generate_labels<AST<TravTime>, lib::NodePtr<LC::ListExpr>>(AST<TravTime>&, lib::NodePtr<LC::ListExpr>);

}
