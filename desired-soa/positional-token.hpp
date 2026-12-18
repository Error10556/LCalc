#pragma once
#include "astlib-define-macros.include"
#include "astlib.hpp"

#define BNFC_ASTLIB_USER_NSENTER namespace lib {
#define BNFC_ASTLIB_USER_NSEXIT }
#define BNFC_ASTLIB_USER_NSPREFIX lib::

namespace ast {

BNFC_ASTLIB_PREDEF_LABEL(PositionalToken);
BNFC_ASTLIB_DEFINE_CAT(PositionalTokenNode, PositionalToken);
BNFC_ASTLIB_DEFINE_LABEL_TRAITS(PositionalToken, PositionalTokenNode, 0, 1);
namespace lib {
class PositionalToken final {
    BNFC_ASTLIB_DEFINE_LABEL(PositionalToken, PositionalTokenNode, false, 0, 1, 0, 0, 0, 0,
                             std::string s)
        : BNFC_ASTLIB_CONSTRUCTOR(PositionalToken, std::move(s));

    const std::string& Value() const;
    std::string& Value();
    void Value(const std::string& value);
    void Value(std::string&& value);

    template <size_t I, bool StringsByRefs = false>
        requires(I < 1)
    decltype(auto) get() const {
        {
            if constexpr (StringsByRefs)
                return base.template string<0>();
            else
                return std::string(Value());
        }
    }
};
}  // namespace lib

}  // namespace ast

#include "astlib-undef-macros.include"
