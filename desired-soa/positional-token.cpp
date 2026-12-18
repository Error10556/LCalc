#include "positional-token.hpp"

namespace ast::lib {

PositionalToken::PositionalToken(lib::detail::ASTCore& ast,
                                 lib::detail::ASTNewNodeInfo reserved_space, std::string s)
    : base(ast, reserved_space, lib::traits::type_tag_of_v<PositionalToken>, {std::move(s)}) {}

const std::string& PositionalToken::Value() const {
    return base.template string<0>();
}
std::string& PositionalToken::Value() {
    return base.template string<0>();
}
void PositionalToken::Value(const std::string& value) {
    base.template string<0>() = value;
}
void PositionalToken::Value(std::string&& value) {
    base.template string<0>() = std::move(value);
}

}  // namespace ast::lib
