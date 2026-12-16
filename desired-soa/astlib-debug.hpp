#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iosfwd>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <vector>

#include "astlib.hpp"

namespace ast::lib {
namespace debug {

class ASTDump {
    static std::string show_argument(std::string s);
    static std::string show_argument(uint32_t v);

public:
    struct Blob {
        std::size_t size;
        std::unique_ptr<unsigned char[]> container;
        template <class T>
        Blob(const T& obj) : size{sizeof(T)} {
            container = std::make_unique<unsigned char[]>(sizeof(T));
            std::memcpy(container.get(), &obj, sizeof(T));
        }
        std::span<unsigned char> span() const { return {container.get(), size}; }
    };
    std::vector<std::array<std::uint32_t, 4>> tree;
    std::vector<std::string> tree_labels;
    std::vector<std::uint32_t> extras;
    std::vector<std::string> strings;
    std::vector<std::vector<Blob>> annots;
    std::vector<std::string> annot_names;
    template <class... Annots>
    ASTDump(const AST<Annots...>& ast);
    template <concepts::is_ast TAst, concepts::is_node_ptr TPtr>
    void generate_labels(TAst& ast, TPtr ptr);
    void interact(std::istream& in, std::ostream& out);
};

template <class... Annots>
ASTDump::ASTDump(const AST<Annots...>& ast) {
    {
        auto&& asttree = detail::AST_privates::tree(ast);
        tree.resize(asttree.size());
        for (std::size_t i = 0; i < tree.size(); i++)
            tree[i] = std::bit_cast<std::array<std::uint32_t, 4>>(asttree[i]);
    }
    tree_labels.resize(tree.size());
    auto no_allocator = [](auto&& v) {
        using orig_t = std::remove_cvref_t<decltype(v)>;
        using ret_t = std::vector<std::ranges::range_value_t<orig_t>>;
        return ret_t(v.begin(), v.end());
    };
    extras = no_allocator(detail::AST_privates::extra(ast));
    strings = no_allocator(detail::AST_privates::string_tokens(ast));
    annot_names = {typeid(Annots).name()...};
    [[maybe_unused]] auto blobify_vector =
        []<class T, class Alloc>(const std::vector<T, Alloc>& v) {
            std::vector<Blob> res;
            res.reserve(v.size());
            for (const T& item : v) res.emplace_back(item);
            return res;
        };
    annots.reserve(sizeof...(Annots));
    (annots.push_back(blobify_vector(detail::AST_privates::annots<Annots>(ast))), ...);
}

template <concepts::is_ast TAst, concepts::is_node_ptr TPtr>
void ASTDump::generate_labels(TAst& ast, TPtr ptr) {
    std::string& res = tree_labels[detail::NodePtr_privates::Index(ptr)];
    if (res.size()) return;
    auto to_str = [](auto val) {
        using val_t = decltype(val);
        if constexpr (std::is_same_v<val_t, std::string>)
            return show_argument(val);
        else if constexpr (concepts::is_node_ptr<val_t>)
            return show_argument(detail::NodePtr_privates::Index(val));
        else
            return std::to_string(val);
    };
    if constexpr (concepts::is_variant_ptr<decltype(ptr)>) {
        ast.visit(ptr) | [&](auto node) {
            using obj_t = decltype(node);
            res = traits::lbnf_name<obj_t>::get_name();
            res.push_back('(');
            res += [&]<size_t... Indices>(std::index_sequence<Indices...>) {
                return (... + [&] {
                    auto cur = node.template get<Indices>();
                    if constexpr (concepts::is_node_ptr<decltype(cur)>) generate_labels(ast, cur);
                    if constexpr (Indices > 0)
                        return ", " + to_str(cur);
                    else
                        return to_str(cur);
                }());
            }(std::make_index_sequence<std::tuple_size_v<obj_t>>());
            res.push_back(')');
        };
    } else {  // array
        const auto node = ptr.get(ast);
        res = traits::lbnf_name<std::remove_const_t<decltype(node)>>::get_name();
        res.push_back('[');
        res.append(std::to_string(std::size(node)));
        res.append("]{");
        bool first = true;
        for (auto i : node) {
            if constexpr (concepts::is_node_ptr<decltype(i)>) generate_labels(ast, i);
            if (first)
                first = false;
            else
                res.append(", ");
            res.append(to_str(i));
        }
        res.push_back('}');
    }
}

std::ostream& operator<<(std::ostream& out, const ASTDump::Blob& blob);

}  // namespace debug
}  // namespace ast::lib
