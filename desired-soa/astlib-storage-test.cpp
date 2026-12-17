#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <sstream>

#include "astlib-debug.hpp"

// Exercise the same label machinery as the LC grammar without extending its language.
#include "astlib-define-macros.include"
#define BNFC_ASTLIB_USER_NSENTER namespace storage_test {
#define BNFC_ASTLIB_USER_NSEXIT }
#define BNFC_ASTLIB_USER_NSPREFIX storage_test::

namespace ast {
BNFC_ASTLIB_PREDEF_LABEL(Literal);
BNFC_ASTLIB_PREDEF_LABEL(Quad);
BNFC_ASTLIB_DEFINE_CAT(Expr, Literal, Quad);
BNFC_ASTLIB_DEFINE_LABEL_TRAITS(Literal, Expr, 0, 1)
BNFC_ASTLIB_DEFINE_LABEL_TRAITS(Quad, Expr, 0, 4)

namespace storage_test {
using Ptr = lib::detail::NodePtr_privates;

class Literal {
    BNFC_ASTLIB_DEFINE_LABEL(Literal, Expr, true, 0, 0, 0, 1, 0, 0, Integer n)
        : BNFC_ASTLIB_CONSTRUCTOR(Literal, n);

    template <size_t I, bool = false>
    Integer get() const {
        return base.get_scalar_token<Integer, I>();
    }
};

Literal::Literal(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo space, Integer n)
    : base(ast, space, lib::traits::type_tag_of_v<Literal>, {n}) {}

class Quad {
    BNFC_ASTLIB_DEFINE_LABEL(Quad, Expr, true, 4, 0, 0, 0, 0, 0, Expr a, Expr b, Expr c, Expr d)
        : BNFC_ASTLIB_CONSTRUCTOR(Quad, a, b, c, d);

    template <size_t I, bool = false>
    Expr get() const {
        return Ptr::Create<Expr>(base.pointer<I>());
    }
    template <size_t I>
    void set(Expr value) {
        base.pointer<I>(Ptr::Index(value));
    }
};

Quad::Quad(lib::detail::ASTCore& ast, lib::detail::ASTNewNodeInfo space, Expr a, Expr b, Expr c,
           Expr d)
    : base(ast, space, lib::traits::type_tag_of_v<Quad>,
           {Ptr::Index(a), Ptr::Index(b), Ptr::Index(c), Ptr::Index(d)}) {}
}  // namespace storage_test
}  // namespace ast
#include "astlib-undef-macros.include"

namespace ast::storage_test {
using namespace lib;

void check(bool condition, std::source_location where = std::source_location::current()) {
    if (!condition) {
        std::fprintf(stderr, "AST storage check failed at %s:%u\n", where.file_name(),
                     where.line());
        std::abort();
    }
}

void check_labels() {
    alignas(8) std::array<std::byte, 8192> buffer;
    pmr::SingleVectorMemoryResource resource(buffer.data() + 1, buffer.size() - 1,
                                             std::pmr::null_memory_resource());
    AST<> ast(pmr::CustomMemoryResources{.extra_memory = &resource});
    auto& core = detail::AST_privates::core(ast);
    auto a = Literal(ast, 11).pointer();
    auto b = Literal(ast, 22).pointer();
    auto c = Literal(ast, 33).pointer();
    auto d = Literal(ast, 44).pointer();
    Quad quad(ast, a, b, c, d);
    check(core.extra.size() == 1);
    using Mixed = detail::Label<true, 4, 1, 1, 1, 1, 2>;
    Mixed mixed(ast, 0, {1, 2, 3, 4, "name", 3.25, -1234567890123LL, U'λ', true, false});
    const auto index = mixed.index();
    for (int i = 0; i < 160; ++i) Quad(ast, d, c, b, a);
    check(core.extra.size() == 161 + Mixed::layout_t::ExtraWords);
    check(mixed.get_scalar_token<Integer, 0>() == -1234567890123LL);
    check(mixed.get_scalar_token<Double, 0>() == 3.25);
    mixed.set_scalar_token<Double, 0>(-1.5);
    mixed.set_scalar_token<Bool, 1>(true);
    Mixed reread(core, index);
    check(reread.get_scalar_token<Double, 0>() == -1.5);
    check(reread.get_scalar_token<Char, 0>() == U'λ');
    check(reread.get_scalar_token<Bool, 0>() && reread.get_scalar_token<Bool, 1>());
    check(reread.string<0>() == "name" && reread.pointer<3>() == 4);
    quad.set<0>(d);
    quad.set<3>(a);
    auto [copy, root] = ast.preorder(quad.pointer());
    auto q = copy.checked_get<Quad>(root).value();
    auto value = [&](Expr e) { return copy.checked_get<Literal>(e).value().get<0>(); };
    check(value(q.get<0>()) == 44 && value(q.get<1>()) == 22);
    check(value(q.get<2>()) == 33 && value(q.get<3>()) == 11);
    debug::ASTDump dump(copy);
    check(dump.extras.size() == 1);
    std::istringstream input("extras 0\nquit\n");
    std::ostringstream output;
    dump.interact(input, output);
    check(output.str().find("00000003 00000004") != std::string::npos);
}

template <class T>
void check_arrays() {
    for (size_t n = 0; n <= 25; ++n) {
        AST<> ast;
        std::vector<T> values;
        for (size_t i = 0; i < n; ++i) values.push_back(static_cast<T>(i % 2));
        Array<T> array(ast, values);
        const size_t words = n * sizeof(T) <= 12 ? 0 : (n * sizeof(T) - 8 + 7) / 8;
        check(detail::AST_privates::extra(ast).size() == words);
        if (!n) continue;
        ast.extras_reserve_at_least(128);
        ast.reserve_at_least(512);
        for (size_t i = 0; i < n; ++i) {
            check(array[i].read() == values[i]);
            array[i] = static_cast<T>((i + 1) % 2);
        }
        array[0] = array[n - 1];
        const auto read = ast.get(array.pointer());
        check(*read.rbegin() == static_cast<T>(n % 2));
        check(read[0] == read[n - 1]);
        for (size_t i = 1; i < n; ++i) check(read[i] == static_cast<T>((i + 1) % 2));
    }
}
}  // namespace ast::storage_test

int main() {
    using namespace ast;
    using namespace storage_test;
    check_labels();
    check_arrays<Bool>();
    check_arrays<Char>();
    check_arrays<Integer>();
    check_arrays<Double>();
    lib::AST<> ast;
    lib::Array<std::string> first(ast, {"hello"});
    lib::Array<std::string> strings(ast, {"one", "two"});
    check(ast.get(strings.pointer())[1] == "two");
    lib::Array<Integer> numbers(ast, Integer{13}, Integer{21}, Integer{34});
    check(numbers[2].read() == 34);
    auto a = Literal(ast, 1).pointer();
    auto b = Literal(ast, 2).pointer();
    lib::Array<Expr> list(ast, a, b, b, a, b);
    list[3] = list[1];
    check(Ptr::Index(ast.get(list.pointer())[3].read()) == Ptr::Index(b));
}
