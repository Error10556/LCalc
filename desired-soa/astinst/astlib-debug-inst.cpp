#include "astlib-debug-inst.hpp"

namespace ast::lib::debug {

template ASTDump::ASTDump(const AST<>& ast);
template void ASTDump::generate_labels<AST<>, LC::Program>(AST<>&, LC::Program);
template void ASTDump::generate_labels<AST<>, LC::Expr>(AST<>&, LC::Expr);
template void ASTDump::generate_labels<AST<>, lib::NodePtr<LC::ListExpr>>(AST<>&, lib::NodePtr<LC::ListExpr>);

template ASTDump::ASTDump(const AST<TravTime>& ast);
template void ASTDump::generate_labels<AST<TravTime>, LC::Program>(AST<TravTime>&, LC::Program);
template void ASTDump::generate_labels<AST<TravTime>, LC::Expr>(AST<TravTime>&, LC::Expr);
template void ASTDump::generate_labels<AST<TravTime>, lib::NodePtr<LC::ListExpr>>(AST<TravTime>&, lib::NodePtr<LC::ListExpr>);

}
