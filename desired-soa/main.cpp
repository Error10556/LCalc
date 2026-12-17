#include <cassert>
#include <iostream>
#include <memory_resource>
#include <utility>

#include "annotation.hpp"
#include "ast.hpp"
#include "astinst/astinst.hpp"
#include "astinst/astlib-debug-inst.hpp"
#include "astlib.hpp"
#include "classic-pretty-printer.hpp"

using ast::lib::AST;
using namespace ast::LC;

std::array<char, 32 * 1024> tree_buf;
std::array<char, 32 * 1024> stringlist_buf;
std::array<char, 32 * 1024> annots_buf;
ast::lib::pmr::SingleVectorMemoryResource tree_mem(std::begin(tree_buf), std::size(tree_buf),
                                                   std::pmr::null_memory_resource());
ast::lib::pmr::SingleVectorMemoryResource stringlist_mem(std::begin(stringlist_buf),
                                                         std::size(stringlist_buf),
                                                         std::pmr::null_memory_resource());
ast::lib::pmr::SingleVectorMemoryResource annots_mem(std::begin(annots_buf), std::size(annots_buf),
                                                     std::pmr::null_memory_resource());

/*

FILE:

// (power (3) (3)) (prepend 'id') ([])
(l a. l b. l s. l z. a b s z) (l s. l z. s (s (s z))) (l s. l z. s (s (s z)))
(l b. l f. f (l a. a) b) (l z. z);

*/

std::pair<AST<>, Program> pseudo_parse() {
    using std::literals::operator""s;
    AST<> ast(ast::lib::pmr::CustomMemoryResources{.tree_memory = &tree_mem,
                                                   .string_list_memory = &stringlist_mem,
                                                   .extra_memory = std::pmr::null_memory_resource(),
                                                   .annotations_memory = {&annots_mem}});
    ast.reserve_at_least(256);
    // l a. l b. l s. l z. a b s z
    auto ppower = [&ast] {
        auto inner_app = Application(ast,
                                     Application(ast,
                                                 Application(ast, Variable(ast, "a").pointer(),
                                                             Variable(ast, "b").pointer())
                                                     .pointer(),
                                                 Variable(ast, "s").pointer())
                                         .pointer(),
                                     Variable(ast, "z").pointer())
                             .pointer();
        auto lz = Abstraction(ast, "z", inner_app).pointer();
        auto ls = Abstraction(ast, "s", lz).pointer();
        auto lb = Abstraction(ast, "b", ls).pointer();
        auto la = Abstraction(ast, "a", lb).pointer();
        return la;
    }();

    // l s. l z. s (s (s z))
    auto p3 = [&ast] {
        auto z = Variable(ast, "z").pointer();
        auto inner_app = z;
        for (int i = 0; i < 3; i++)
            inner_app = Application(ast, Variable(ast, "s").pointer(), inner_app).pointer();
        auto lz = Abstraction(ast, "z", inner_app).pointer();
        auto ls = Abstraction(ast, "s", lz).pointer();
        return ls;
    }();

    auto p3_right = ast::lib::deep_copy<ast::lib::DFSOrder::PreOrder, true>(ast, ast, p3);

    // l b. l f. f (l a. a) b
    auto prepender = [&ast] {
        auto f = Variable(ast, "f").pointer();
        auto id = Abstraction(ast, "a", Variable(ast, "a").pointer()).pointer();
        auto b = Variable(ast, "b").pointer();
        auto lf =
            Abstraction(ast, "f", Application(ast, Application(ast, f, id).pointer(), b).pointer())
                .pointer();
        auto lb = Abstraction(ast, "b", lf).pointer();
        return lb;
    }();

    // l z. z
    auto nul = Abstraction(ast, "z", Variable(ast, "z").pointer()).pointer();

    auto powerexpr =
        Application(
            ast,
            Application(
                ast, Application(ast, Application(ast, ppower, p3).pointer(), p3_right).pointer(),
                prepender)
                .pointer(),
            nul)
            .pointer();
    auto powerexpr2 = ast::lib::deep_copy(ast, ast, powerexpr);
    auto prog = AProgram(ast, ListExpr(ast, powerexpr, powerexpr2).pointer()).pointer();
    return {std::move(ast), prog};
}

int traverse(ast::lib::concepts::ast_annotated_by<TravTime> auto& ast,
             ast::lib::concepts::is_node_ptr auto root, int nx_time) {
    root.template annotation<TravTime>(ast).tin = nx_time++;
    if constexpr (ast::lib::concepts::is_array_ptr<decltype(root)>) {
        const auto arr = ast.get(root);
        for (auto p : arr) nx_time = traverse(ast, p, nx_time);
    } else {
        root.visit(ast) | [&](auto node) {
            static constexpr size_t n = std::tuple_size_v<decltype(node)>;
            [&]<size_t... Indices>(std::index_sequence<Indices...>) {
                (
                    [&] {
                        if constexpr (ast::lib::concepts::is_node_ptr<
                                          std::tuple_element_t<Indices, decltype(node)>>) {
                            nx_time = traverse(ast, node.template get<Indices>(), nx_time);
                        }
                    }(),
                    ...);
            }(std::make_index_sequence<n>());
        };
    }
    root.template annotation<TravTime>(ast).tout = nx_time++;
    return nx_time;
}

int main() {
    auto [ast, prog] = pseudo_parse();
    auto var [[maybe_unused]] = prog.get(ast)
                                    .ListExpr_()
                                    .get(ast)[0]
                                    .read()
                                    .unchecked_get<Application>(ast)
                                    .Expr_2()
                                    .unchecked_get<Abstraction>(ast)
                                    .Expr_()
                                    .unchecked_get<Variable>(ast);
    {
        auto printer = ast::printing::LC::ClassicPrettyPrinter(std::cout);
        auto astref = ast::lib::ASTRef<>(ast);
        astref.visit(prog) | printer;
        printer.OnNewLine().FlushWhitespace();
    }
    auto aast = std::move(ast).annotate<TravTime>({&annots_mem});
    {
        auto& core = ast::lib::detail::AST_privates::core(aast);
        assert(core.tree.get_allocator().resource() == &tree_mem);
        assert(core.string_tokens.get_allocator().resource() == &stringlist_mem);
        assert(core.extra.get_allocator().resource() == std::pmr::null_memory_resource());
        assert(ast::lib::detail::AST_privates::annots<TravTime>(aast).get_allocator().resource() ==
               &annots_mem);
    }
    traverse(aast, prog, 0);
    auto dump = ast::lib::debug::ASTDump(aast);
    dump.generate_labels(aast, prog);
    dump.interact(std::cin, std::cout);
}
