#include "astinst.hpp"

namespace ast {

template class lib::AST<>;

template LC::Program lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<>, lib::AST<>, LC::Program>(lib::AST<>&, lib::AST<>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<>, lib::AST<>, LC::Program>(lib::AST<>&, lib::AST<>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<>, lib::AST<>, LC::Program>(lib::AST<>&, lib::AST<>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<>, lib::AST<>, LC::Program>(lib::AST<>&, lib::AST<>&, LC::Program ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<>, lib::AST<>, LC::Expr>(lib::AST<>&, lib::AST<>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<>, lib::AST<>, LC::Expr>(lib::AST<>&, lib::AST<>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<>, lib::AST<>, LC::Expr>(lib::AST<>&, lib::AST<>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<>, lib::AST<>, LC::Expr>(lib::AST<>&, lib::AST<>&, LC::Expr ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<>, lib::AST<>, lib::NodePtr<LC::ListExpr>>(lib::AST<>&, lib::AST<>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<>, lib::AST<>, lib::NodePtr<LC::ListExpr>>(lib::AST<>&, lib::AST<>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<>, lib::AST<>, lib::NodePtr<LC::ListExpr>>(lib::AST<>&, lib::AST<>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<>, lib::AST<>, lib::NodePtr<LC::ListExpr>>(lib::AST<>&, lib::AST<>&, lib::NodePtr<LC::ListExpr> ptr);

template class lib::AST<TravTime>;

template LC::Program lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, LC::Program>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, LC::Program>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, LC::Program>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Program ptr);
template LC::Program lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, LC::Program>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Program ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, LC::Expr>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, LC::Expr>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, LC::Expr>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Expr ptr);
template LC::Expr lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, LC::Expr>(lib::AST<TravTime>&, lib::AST<TravTime>&, LC::Expr ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PreOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, lib::NodePtr<LC::ListExpr>>(lib::AST<TravTime>&, lib::AST<TravTime>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PreOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, lib::NodePtr<LC::ListExpr>>(lib::AST<TravTime>&, lib::AST<TravTime>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PostOrder, false, lib::AST<TravTime>, lib::AST<TravTime>, lib::NodePtr<LC::ListExpr>>(lib::AST<TravTime>&, lib::AST<TravTime>&, lib::NodePtr<LC::ListExpr> ptr);
template lib::NodePtr<LC::ListExpr> lib::deep_copy<lib::DFSOrder::PostOrder, true, lib::AST<TravTime>, lib::AST<TravTime>, lib::NodePtr<LC::ListExpr>>(lib::AST<TravTime>&, lib::AST<TravTime>&, lib::NodePtr<LC::ListExpr> ptr);

template class lib::ASTRef<>;

namespace lib {

extern template class Visit<LC::Program>;
extern template class Visit<LC::Expr>;

}

}
