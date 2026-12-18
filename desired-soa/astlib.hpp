/*******************/
/*  DOCUMENTATION  */
/*******************/

/* Overview of the ast namespace:
('detail' namespaces contain internal implementation details and are therefore omitted)

== namespace ast { =================================================================================
  Contains classes encapsulating the AST data structure.

using Ident = std::string
  The identifier built-in token.

using String = std::string
  The UTF-8-encoded string literal built-in token.

using Integer = long
  The 64-bit signed integer literal built-in token.

using Double = double
  The double-precision floating point literal built-in token.

using Char = char32_t
  The UTF-32-encoded (UCS-4) character literal built-in token.

using Bool = bool
  The boolean value literal built-in token.

}  // namespace ast

== namespace ast::lib { ============================================================================
  Abstractions accessible to the user and automatically used by the generator.

auto deep_copy<DFSOrder = PreOrder, Move = false>
    (concepts::is_ast auto& source_ast, concepts::is_ast_primary auto& dest_ast,
        concepts::is_node_ptr auto ptr) -> decltype(ptr)
  Copies the subtree. The source and destination AST data structures may be the same.
  New nodes will be stored in depth-first pre- or post-order depending on the DFSOrder
  template value parameter.
  If Move is true, string token values and annotations will be `std::move`d to the destination.
  Returns the pointer to the cloned subtree root in dest_ast.

auto shallow_copy<Move = false>
    (concepts::is_ast_primary auto& ast, concepts::is_node_ptr auto ptr) -> decltype(ptr)
  Copies just the node identified by ptr, re-using the pointers used by that node.
  Token and annotation values, however, will be copied or `std::move`d,
  depending on the value of Move.
  Returns the pointer to the cloned node.

class AST<TAnnotations...>
│ Represents the entire Abstract Syntax Tree. Encapsulates node access.
│ If annotation structs are specified, creates one of each for every syntax node.
│ Token values are not syntax nodes and cannot be annotated.
│
├── AST(uint32_t reserved = 128)
├── explicit AST(ast::lib::pmr::CustomMemoryResources mr, uint32_t reserved = 128)
│     New empty syntax tree. Optionally specify custom memory resources to allocate vectors in.
│     The default memory resource is std::pmr::get_default_resource(),
│     which uses ::new and ::delete/::delete[] unless configured otherwise.
│     Initially reserves some space for tree nodes, 128 nodes by default.
│
├── AST(const AST&) = default
│     A copy-constructed AST uses the default memory resource: std::pmr::get_default_resource(),
│     which uses ::new and ::delete/::delete[] unless configured otherwise.
│
├── AST(const AST&, ast::lib::pmr::CustomMemoryResources mr)
│     Copies the given AST but uses the provided memory resources to allocate the copied data.
│
├── AST(AST&&) = default
│     A move-constructed AST uses the same memory resources as the moved-from data structure.
│
├── AST(AST&&, pmr::CustomMemoryResources mr)
│     Moves the data into new memory resources.
│
├── AST& operator=(const AST&) = default
├── AST& operator=(AST&&) = default
│     Assignment does not replace allocators!
│
├── AST(AST<TOtherAnnots...>&& rvalue_old_tree)                                           (1)
├── AST(AST<TOtherAnnots...>&& rvalue_old_tree,
│       std::initializer_list<std::pmr::memory_resource*> annotations_memory)             (2)
├── AST(AST<TOtherAnnots...>&& rvalue_old_tree, ast::lib::pmr::CustomMemoryResources mr)  (3)
│     Changes the annotation list: default-constructs new annotations and keeps existing ones.
│     The old AST data structure must be discarded after the call.
│     In (1, 2): preserves custom allocators used in all internal structures
│                (including vectors of kept annotations),
│                but uses the specified memory resources for the new ones.
│                See CustomMemoryResources::annotations_memory for allocator assignment rules.
│     In (3):    moves all the data into given memory resources and uses them for new annotations.
│     The default is std::pmr::get_default_resource(),
│     which uses ::new and ::delete/::delete[] unless configured otherwise.
│
├── void reserve_at_least(uint32_t count)
│     Pre-allocates memory for the given number of AST nodes and their annotations.
│     Note that no space is pre-allocated for stringlike token values and extra data.
│
├── void strings_reserve_at_least(uint32_t count)
│     Pre-allocates memory for the given number of stringlike token values.
│
├── void extras_reserve_at_least(uint32_t count)
│     Pre-allocates the given number of 8-byte words for extra data.
│
├── uint32_t size() const
│     The number of syntax nodes (list nodes and polymorphic nodes) in the AST.
│     Token values do not count as nodes.
│
├── AST<TAnnotations..., TMore...> annotate<TMore...>() &&
├── AST<TAnnotations..., TMore...> annotate<TMore...>(
│       std::initializer_list<std::pmr::memory_resource*> new_annotations_memory) &&
│     Adds more annotations, returns a new tree with all existing and additional annotations.
│     Annotation objects are default-constructed for each node. Must be called on an rvalue.
│     Uses the specified memory resources for new annotation data.
│     The default is std::pmr::get_default_resource(),
│     which uses ::new and ::delete/::delete[] unless configured otherwise.
│     See CustomMemoryResources::annotations_memory for allocator assignment rules.
│     Note that the indices of new annotations start from sizeof...(TAnnotations) and not 0!
│
├──       TAnnot& annotation<TAnnot>(TPtr node_pointer)
├── const TAnnot& annotation<TAnnot>(TPtr node_pointer) const
│     Accesses an annotation object of a syntax node identified by node_pointer.
│
├── Visit<TPtr...> visit(TPtr... ptrs)
│     Allows dynamic dispatch on one or more polymorphic syntax nodes (see operator|).
│
├── TLabel unchecked_get<TLabel>(TPtr ptr)
│     Returns a node accessor for a labelled rule object without checking if TLabel is
│     the correct type for it. If the type does not match, the behavior is undefined!!
│
├── std::optional<TLabel> checked_get<TLabel>(TPtr ptr)
│     Returns a node accessor for a labelled rule object, checking if TLabel is
│     the correct type for it. If the type does not match, returns an empty optional.
│
├── TLabel get(NodePtr<TLabel> ptr)
│     Returns a node accessor for a labelled rule object.
│     Only defined for pointers representing LBNF categories with exactly one rule.
│
├── TArray get(NodePtr<TArray> ptr)
│     Returns a list accessor.
│
├── std::pair<AST, TPtr> preorder(TPtr ptr) &
└── std::pair<AST, TPtr> preorder(TPtr ptr) &&
      Returns a subtree of this tree rooted at the node identified by ptr, with the nodes
      ordered in depth-first pre-order.
      If called on a non-const rvalue, moves the values of string literals and annotations;
      the current AST object should be discarded after the call.
      If not, copies values of involved string literals.
      The returned pair contains the subtree as a separate AST and
      the root node pointer for the returned tree.

class ASTRef<TAnnotations...>
│ References a mutable existing AST object (see above).
│ The pack of annotations may be a subset of the full set of types in the original AST.
│ Useful to limit the number of template instantiations of algorithms templated on an AST
│ (for example, pretty-printers do not access annotations anyway, so they may accept an ASTRef<>
│ of the real AST object, which may be annotated arbitrarily).
│ ASTRef satisfies 'concepts::is_ast'; therefore, accessors can work with it
│ (see LabelledRuleObject and Array).
│ Does not allow to create new nodes.
│
├── ASTRef(AST<TSupersetOfAnnotations...>&)
├── ASTRef(ASTRef<TSupersetOfAnnotations...>&)
│     Takes pointers to internal data structures of an existing AST
│     or copies pointers of another ASTRef.
│     This object's 'TAnnotations...' must be a subset of
│     the argument's 'TSupersetOfAnnotations...'.
│
├── uint32_t size() const
│     The number of syntax nodes (list nodes and polymorphic nodes) in the AST.
│     Token values do not count as nodes.
│
├── TAnnot& annotation<TAnnot>(TPtr node_pointer) const
│     Accesses an annotation object of a syntax node identified by node_pointer.
│
├── Visit<TPtr...> visit(TPtr... ptrs) const
│     Allows dynamic dispatch on one or more polymorphic syntax nodes (see operator|).
│
├── TLabel unchecked_get<TLabel>(TPtr ptr) const
│     Returns a node accessor for a labelled rule object without checking if TLabel is
│     the correct type for it. If the type does not match, the behavior is undefined!!
│
├── std::optional<TLabel> checked_get<TLabel>(TPtr ptr) const
│     Returns a node accessor for a labelled rule object, checking if TLabel is
│     the correct type for it. If the type does not match, returns an empty optional.
│
├── TLabel get(NodePtr<TLabel> ptr) const
│     Returns a node accessor for a labelled rule object.
│     Only defined for pointers representing LBNF categories with exactly one rule.
│
├── TArray get(NodePtr<TArray> ptr) const
│     Returns a list accessor.
│
└── std::pair<AST, TPtr> preorder<bool Move = false>(TPtr ptr) const
      Returns a subtree of this tree rooted at the node identified by ptr, with the nodes
      ordered in depth-first pre-order.
      If 'Move' is 'true', moves the values of string literals and annotations;
      the referenced AST object should be discarded after the call, alongside any references to it.
      If not, copies values of involved string literals and annotations.
      The returned pair contains the subtree as a separate AST and
      the root node pointer for the returned tree.

class NodePtr<...>
│ Has several specializations:
│ 1. NodePtr<TLabels...> (with 2 or more type parameters)
│    A polymorphic syntax node generated from an LBNF category with 2 or more labelled
│    rules. To access the node, use dynamic dispatch via visitation
│    (see operator|(Visit, Visitor)).
│ 2. NodePtr<TLabel>
│    A syntax node pointer generated from an LBNF category with only 1 labelled rule.
│    However, traits::ast_class_type_v<> still gives ASTClassType::VariantPtr.
│ 3. NodePtr<TArray>
│    A pointer to a BNFC list.
│
├── Visit<NodePtr> visit(TAst& ast) const  (if specialization 1 or 2)
│     Allows dynamic dispatch.
│
├── TLabel unchecked_get<TLabel>(TAst& ast)     (if specialization 1)
│     Returns a node accessor for a labelled rule object without checking if TLabel is
│     the correct type for it. If the type does not match, the behavior is undefined!!
│
├── std::optional<TLabel> checked_get<TLabel>(TAst& ast)  (if specialization 1)
│     Returns a node accessor for a labelled rule object, checking if TLabel is
│     the correct type for it. If the type does not match, returns an empty optional.
│
├── TLabel get(TAst& ast)  (if specialization 2)
│     Returns a node accessor to the labelled rule object.
│
├── TArray get(TAst& ast)  (if specialization 3)
│     Returns a node accessor to the list object.
│
├── TAnnot&       annotation<TAnnot>(      AST<TAnnotations...>&)
├── const TAnnot& annotation<TAnnot>(const AST<TAnnotations...>&)
│     Returns an annotation of this node.
│
├── NodePtr<...> update_annotations<TNewAst>() const
└── NodePtr<...> update_annotations(const TNewAst&) const
      Returns the same pointer for the AST with new annotations.

class Visit<TVariantPtr...>
│ Contains the AST object reference and the pointers.
│ Used to dynamically dispatch visitation of one or several polymorphic nodes.
│
├── Visit(AST or ASTRef& ast, TVariantPtr... pointers)
│     Stores the reference and the node addresses;
│     does not determine dynamic types of nodes.
│
├── decltype(auto) operator()(Visitor&& visitor_forwarding_reference)
│     Performs dynamic dispatch (similarly to std::visit).
│
└── decltype(auto) visit(Visitor&& visitor_forwarding_reference)
      Performs dynamic dispatch (similarly to std::visit).

decltype(auto) operator|(Visit&& visited_fwd_ref, Visitor&& visitor_fwd_ref)
  Performs dynamic dispatch (similarly to std::visit).

class Array<TAst, TItem>
│ Accesses a list of syntax node pointers or token values.
│ TItem can be an NodePtr or any token value type.
│ The list size cannot be changed, hence the name.
│
├── Array(TAst&, TItem...)
│     Creates a new array syntax node in the tree with the provided items.
│     In particular, Array(TAst&) creates an empty array.
│
├── Array(TAst&, Range&& container_fwd_ref)
├── Array(TAst&, std::initializer_list<TItem>)
├── Array(TAst&, std::initializer_list<std::string_view>)  (if TItem == std::string)
├── Array(TAst&, std::initializer_list<const char*>)       (if TItem == std::string)
│     Creates a new array syntax node in the tree with the items taken from the range.
│     Use ranges::subrange(make_move_iterator(begin), make_move_iterator(end))
│     to avoid copying strings from a container.
│
├── TAst& ast() const
│     Returns the owning AST data structure.
│
├── uint32_t size() const
│     Returns the number of elements in the array.
│
├── bool empty() const
│     Equivalent to `size() == 0`.
│
├── NodePtr<Array> pointer() const
│     Returns the pointer.
│
├── Array<TNewAst, ...> update_annotations(TNewAst& ast) const
│     Changes the stored AST reference. Use after calling the method AST::annotate or
│     the constructor AST(std::move(old_ast)).
│
├── struct [const_][reverse_]iterator
│     A random access read-write iterator.
│     If TItem != std::string, implements all operators except operator->().
│     If TItem == std::string, implements all operators.
│
├── struct ItemRefWrapper  (provided if TItem != std::string)
│   │ Returned instead of non-const item references.
│   │ The array accessor must outlive the wrapper. Structural changes invalidate it.
│   │ This is necessary because we have to implement cache write-through and, in case of TItem being
│   │ a NodePtr, to cast raw indices to typed pointers.
│   │
│   ├── TItem read() const
│   ├── operator TItem() const
│   │     Gets the list item.
│   │
│   ├── void assign(TItem)
│   └── ItemRefWrapper& operator=(TItem)
│         Assigns to the list item.
│
├── ItemRefWrapper     at(uint32_t index)        (if TItem != std::string)
├── TItem              at(uint32_t index) const  (if TItem != std::string)
├── std::string&       at(uint32_t index)        (if TItem == std::string)
├── const std::string& at(uint32_t index) const  (if TItem == std::string)
│     Performs bounds checking and returns an element or throws std::range_error.
│
├── ItemRefWrapper     operator[](uint32_t index)        (if TItem != std::string)
├── TItem              operator[](uint32_t index) const  (if TItem != std::string)
├── std::string&       operator[](uint32_t index)        (if TItem == std::string)
├── const std::string& operator[](uint32_t index) const  (if TItem == std::string)
│     Returns an element. Does not perform bounds checking.
│     Out-of-bounds errors can be catastrophic and/or difficult to
│     debug since all objects are packed together contiguously in memory.
│
└── [const_][reverse_]iterator [c][r]begin(), [c][r]end()
      Iterators pointing to the first (begin) and past-the-last (end) elements.
      Dereferencing end(), cend(), rend(), and rcend() invokes undefined behavior
      (see warning for operator[]).

class LabelledRuleObject<TAst>
│ Accesses a concrete node variant corresponding to a grammar rule.
│ Not part of the library; generated from definitions in the grammar file.
│
├── LabelledRuleObject(TAst&, ...args)
│     Creates a new rule object in the AST from the values of its subtree pointers and/or
│     token values. The order of arguments is the same as in the grammar production.
│
├── TAst& ast() const
│     Returns the owning AST data structure.
│
├── NodePtr<LabelledRuleObject> pointer() const
│     Returns the pointer to this object.
│
├── LabelledRuleObject<TNewAst> update_annotations(TNewAst& ast) const
│     Changes the stored AST reference. Use after calling the method AST::annotate or
│     the constructor AST(std::move(old_ast)).
│
├── MemberType Member_() const
├── void Member_(MemberType)
│     Gets/sets a field.
│
└── const auto& [new_variables] = labelledRuleObject;
      Decomposes the object into its constructor arguments (without the AST&
      reference).

}  // namespace ast::lib

== namespace ast::lib::pmr { =======================================================================
  Memory resources for resource allocation by the AST class.

struct CustomMemoryResources
│ Allows to specify custom memory to hold the AST tree data. Helper.
│ WARNING: do not store this struct!
│ UB if the backing array of annotations_memory goes out of scope.
│
├── std::pmr::memory_resource* tree_memory
│     Used to store the vector of AST nodes.
│
├── std::pmr::memory_resource* string_list_memory
│     Used to store the vector of std::string objects that represent values of stringlike tokens.
│     Note that the actual string data are not allocated in this memory resource.
│
├── std::pmr::memory_resource* extra_memory
│     Used to store the vector of additional data which did not fit into standard tree nodes.
│
└── std::initializer_list<std::pmr::memory_resource*> annotations_memory
      Used to store vectors of annotation structures.
      The i-th vector of annotations (counting from 0) uses the (i % n)-th resource,
      where n is annotations_memory.size().
      If n is 0, std::pmr::get_default_resource() is used,
      which uses ::new and ::delete/::delete[] unless configured otherwise.

class SingleVectorMemoryResource
│ Consumes less memory than a std::pmr::monotonic_buffer_resource if used by a **single** vector
│ and reallocations take place.
│ Initially allocates the vector data at the start of the buffer.
│ On each reallocation, alternates between the start and the end of the buffer.
│ Using SingleVectorMemoryResource for anything other than a single vector is misuse.
│ Falls back to the provided upstream resource if misused or if buffer capacity is exhausted.
│
│ Remember to link with single-vector-memory-resource.cpp when using this class!
│
└── SingleVectorMemoryResource(void* buffer, std::size_t size,
        std::pmr::memory_resource* upstream = std::pmr::get_default_resource()) noexcept

}  // namespace ast::lib::pmr

== namespace ast::lib::traits { ====================================================================
  Information about AST classes.

bool is_ast_v<T>
  'true' if T is an instantiation of ast::lib::AST<...> or ast::lib::ASTRef<...>.

bool is_ast_primary_v<T>
  'true' if T is an instantiation of ast::lib::AST<...>.

bool is_ast_ref_v<T>
  'true' if T is an instantiation of ast::lib::ASTRef<...>.

enum class ASTClassType
│ Kinds of objects used in this module.
├── VariantPtr  = pointer (NodePtr) to a polymorphic node object (LBNF category)
├── ArrayPtr    = pointer (NodePtr) to a list of nodes or tokens
├── Array       = accessor representing a list of nodes or tokens
├── Label       = accessor representing a node of known type (LBNF labelled rule)
├── StringToken = any token represented as a std::string (Ident, String, and custom tokens)
├── ScalarToken = any token represented as a fundamental type (Double, Integer, Bool, Char)
└── Unknown     = the type is unrelated

ASTClassType ast_class_type_v<T>
  Classifies the type T as one of the above.

using lbnf_category_of_t<TLabel>
  The LBNF category that the labelled rule belongs to.

int lbnf_coercion_level_v<TLabel/TArray>
  The "coercion level" of a rule (represents operator priority).
  Always 0 for arrays.

std::string lbnf_name<T>::get_name() requires (ast_class_type_v<T> != Unknown)
  The name of a BNFC-generated type as seen in the grammar file.
  Returns "<stringlike>" when ast_class_type_v<T> is StringToken.

uint32_t type_tag_of_v<TLabel>
  The rule index in the LBNF category that the labelled rule belongs to.
  Internally used as the tag for dynamic dispatch.

using array_value_t<TArray>
  The type of items in the array.

bool is_ast_annotated_by_v<AST<...> or ASTRef<...>, Annotations...>
  True iff the AST or ASTRef instantiation contains each of the listed annotation structs.

}  // namespace ast::lib::traits

== namespace ast::lib::concepts { ==================================================================
  Contains useful concepts for template definitions.

is_ast<T>
  T must be an instantiation of ast::lib::AST<...> or ast::lib::ASTRef<...>.

is_ast_primary<T>
  T must be an instantiation of ast::lib::AST<...>.

is_ast_ref<T>
  T must be an instantiation of ast::lib::ASTRef<...>.

ast_annotated_by<AST<...>, Annotations...>
  The AST instantiation must contain each of the listed annotation structs
  (perhaps in a different order; perhaps alongside other structs).

is_variant_ptr<T>
  T must be a pointer (NodePtr) to a polymorphic node object (LBNF category).

is_array_ptr<T>
  T must be a pointer (NodePtr) to a list of syntax nodes or token values.

is_node_ptr<T>
  T must be an AST object pointer (NodePtr).

is_label<T>
  T must be an accessor to a polymorphic node object (LBNF category).

is_array<T>
  T must be an accessor to a list of syntax nodes or token values.

is_node<T>
  T must be an accessor to a list or label.

is_scalar_token<T>
  T must be a token value represented as a fundamental type (Double, Integer, Char, Bool).

is_string_token<T>
  T must be a token value represented as a std::string.

is_token<T>
  T must be a type of a token value (std::string, Double, Integer, Char, Bool).

}  // namespace ast::lib::concepts

== namespace ast::lib::func { ======================================================================
  Function objects for when you'd normally define a capturing lambda.

std::type_identity<T> type<T>
  Helper; used to pass type tags. We recommend to use with `using namespace ast::lib::func;`.

class Construct<concepts::is_ast_primary TAst, Annotations...>
│ Creates nodes within the captured AST and immediately assigns given annotations.
│
├── explicit Construct(TAst& ast, Annotations... annot_values)
│     Capture the destination AST and the annotation values.
│
├── auto operator()(std::type_identity<TNode>, Args&&... args) const
│     Calls the TNode constructor that creates a new node in the captured AST.
│     Immediately assigns a copy of every captured annotation to the new node.
│     Returns the *pointer* to the new node.
│
├── Annot& annotation<Annot>()
└── const Annot& annotation<Annot>() const
      Access a captured annotation.

class ConstructAndAnnotate<concepts::is_ast_primary TAst, Annotations...>
│ Creates nodes with annotation values supplied on each call.
│
├── explicit ConstructAndAnnotate(TAst& ast)
│     Capture only the destination AST. Class template argument deduction selects
│     all its annotations in declaration order. Specify the types explicitly to
│     select a subset or change their order.
│
└── auto operator()(std::type_identity<TNode>, Annotations... annot_values, Args&&... args) const
      Constructs TNode in the AST using args, assigns annot_values to the new node
      and returns its pointer. Other annotations retain their default values.

class Clone<concepts::is_ast_primary TAst, DFSOrder TOrder = DFSOrder::PreOrder, bool TMove = false>
│ Deep-copies a node or a token value into the same AST.
│
├── explicit Clone(TAst& ast)
│     The source and destination of deep-copied subtrees.
│
├── auto operator()(concepts::is_node_ptr auto ptr) const -> decltype(ptr)
│     Calls deep_copy<TOrder, TMove>(ast, ast, ptr). Returns the pointer to the root of the clone.
│
└── auto operator()(const concepts::is_token auto& token) const
      Returns a copy-constructed token.

}  // namespace ast::lib::func

 */

#pragma once
// we assume read-write access to the AST (TODO: implement read-only labels)
#include <pthread.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <iterator>
#include <memory_resource>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace ast {

/**********/
/* Tokens */
/**********/

using Ident = std::string;
using String = std::string;
using Integer = int64_t;
using Double = double;
using Char = char32_t;
using Bool = bool;
static_assert(sizeof(Double) == 8);
static_assert(sizeof(Bool) == 1);

namespace lib {

/*******************/
/* Metaprogramming */
/*******************/

namespace concepts::detail {
template <class T>
concept default_constructible = std::is_default_constructible_v<T>;
template <class T, class... Ts>
concept same_as_any_of = (std::same_as<T, Ts> || ...);
}  // namespace concepts::detail

namespace detail {

template <class... Ts>
struct pairwise_different {};

template <>
struct pairwise_different<> {
    static constexpr bool value = true;
};

template <class T>
struct pairwise_different<T> {
    static constexpr bool value = true;
};

template <class T, class... Ts>
struct pairwise_different<T, Ts...> {
    static constexpr bool value =
        !concepts::detail::same_as_any_of<T, Ts...> && pairwise_different<Ts...>::value;
};

template <class... Ts>
static constexpr bool pairwise_different_v = pairwise_different<Ts...>::value;

template <size_t Index, class T, class... Ts>
struct pack_index {
    using type = pack_index<Index - 1, Ts...>::type;
};

template <class T, class... Ts>
struct pack_index<0ULL, T, Ts...> {
    using type = T;
};

template <size_t Index, class... Ts>
using pack_index_t = pack_index<Index, Ts...>::type;

template <class T, class... Ts>
struct pack_find {};

template <class T>
struct pack_find<T> {
    static constexpr int value = -1;
};

template <class T, class U, class... Ts>
struct pack_find<T, U, Ts...> {
private:
    static consteval int inc_if_valid(int val) { return val + (val >= 0); }

public:
    static constexpr int value =
        (std::same_as<T, U> ? 0 : inc_if_valid(pack_find<T, Ts...>::value));
};

template <class T, class... Ts>
static constexpr int pack_find_v = pack_find<T, Ts...>::value;

template <class... Ts>
struct pack_of_types {};

template <size_t Index, class Pack>
struct pack_of_types_index;

template <size_t Index, class... Ts>
struct pack_of_types_index<Index, pack_of_types<Ts...>> {
    using type = pack_index<Index, Ts...>::type;
};

template <class T, class Pack>
struct pack_of_types_find;

template <class T, class... Ts>
struct pack_of_types_find<T, pack_of_types<Ts...>> {
    static constexpr int value = pack_find<T, Ts...>::value;
};

template <class T, class Pack>
constexpr int pack_of_types_find_v = pack_of_types_find<T, Pack>::value;

template <class Pack>
struct pack_of_types_size {};

template <class... Ts>
struct pack_of_types_size<pack_of_types<Ts...>> {
    static constexpr size_t value = sizeof...(Ts);
};

template <class Pack>
constexpr size_t pack_of_types_size_v = pack_of_types_size<Pack>::value;

template <size_t Index, class... Ts>
using pack_of_types_index_t = pack_of_types_index<Index, Ts...>::type;

template <size_t Index, class... Packs>
struct packs_mdindex {};

template <size_t Index, class... Ts, class... Packs>
struct packs_mdindex<Index, pack_of_types<Ts...>, Packs...> {
private:
    static constexpr size_t coef = (pack_of_types_size_v<Packs> * ...);
    using rest_t = packs_mdindex<Index % coef, Packs...>::type;
    template <class, class>
    struct Prepender {};
    template <class L, class... Rs>
    struct Prepender<L, pack_of_types<Rs...>> {
        using type = pack_of_types<L, Rs...>;
    };

public:
    using type = Prepender<pack_index_t<Index / coef, Ts...>, rest_t>::type;
};

template <size_t Index, class... Ts>
struct packs_mdindex<Index, pack_of_types<Ts...>> {
    using type = pack_of_types<pack_index_t<Index, Ts...>>;
};

template <size_t Index, class... Packs>
using packs_mdindex_t = packs_mdindex<Index, Packs...>::type;

template <class... Packs>
struct concat_packs;

template <class... Ts, class... Packs>
struct concat_packs<pack_of_types<Ts...>, Packs...> {
private:
    template <class Pack>
    struct helper;
    template <class... Us>
    struct helper<pack_of_types<Us...>> {
        using type = pack_of_types<Ts..., Us...>;
    };

public:
    using type = helper<typename concat_packs<Packs...>::type>::type;
};

template <>
struct concat_packs<> {
    using type = pack_of_types<>;
};

template <class... Packs>
using concat_packs_t = concat_packs<Packs...>::type;

template <class Pack>
struct pack_to_tuple;

template <class... Ts>
struct pack_to_tuple<pack_of_types<Ts...>> {
    using type = std::tuple<Ts...>;
};

template <class Pack>
using pack_to_tuple_t = pack_to_tuple<Pack>::type;

template <size_t N, class T>
struct repeat_pack {
private:
    template <class Pack>
    struct helper;
    template <class... Ts>
    struct helper<pack_of_types<Ts...>> {
        using type =
            std::conditional_t<N & 1, pack_of_types<T, Ts..., Ts...>, pack_of_types<Ts..., Ts...>>;
    };

public:
    using type = helper<typename repeat_pack<N / 2, T>::type>::type;
};
template <class T>
struct repeat_pack<0, T> {
    using type = pack_of_types<>;
};
template <class T>
struct repeat_pack<1, T> {
    using type = pack_of_types<T>;
};
template <class T>
struct repeat_pack<2, T> {
    using type = pack_of_types<T, T>;
};

template <size_t N, class T>
using repeat_pack_t = repeat_pack<N, T>::type;

}  // namespace detail

/*******************/
/* AST type traits */
/*******************/

namespace traits {

template <class T>
struct is_ast_primary {
    static constexpr bool value = false;
};

template <class T>
struct is_ast_ref {
    static constexpr bool value = false;
};

template <class T>
struct is_ast {
    static constexpr bool value = is_ast_primary<T>::value || is_ast_ref<T>::value;
};

template <class T>
static constexpr bool is_ast_v = is_ast<T>::value;

template <class T>
static constexpr bool is_ast_primary_v = is_ast_primary<T>::value;

template <class T>
static constexpr bool is_ast_ref_v = is_ast_ref<T>::value;

enum class ASTClassType {
    VariantPtr,
    ArrayPtr,
    Array,
    Label,
    StringToken,
    ScalarToken,
    Unknown,
};

template <class T>
struct ast_class_type {
    static constexpr ASTClassType value = ASTClassType::Unknown;
};

template <class T>
static constexpr ASTClassType ast_class_type_v = ast_class_type<T>::value;

template <>
struct ast_class_type<std::string> {
    static constexpr ASTClassType value = ASTClassType::StringToken;
};

template <>
struct ast_class_type<Integer> {
    static constexpr ASTClassType value = ASTClassType::ScalarToken;
};

template <>
struct ast_class_type<bool> {
    static constexpr ASTClassType value = ASTClassType::ScalarToken;
};

template <>
struct ast_class_type<Double> {
    static constexpr ASTClassType value = ASTClassType::ScalarToken;
};

template <>
struct ast_class_type<Char> {
    static constexpr ASTClassType value = ASTClassType::ScalarToken;
};

template <class TAst, class... Annots>
struct is_ast_annotated_by {
    static constexpr bool value = false;
};

// Definition of is_ast_annotated_by is after class AST

template <class TAst, class... Annots>
constexpr bool is_ast_annotated_by_v = is_ast_annotated_by<TAst, Annots...>::value;

}  // namespace traits

namespace concepts {

template <class T>
concept is_ast = traits::is_ast_v<T>;

template <class T>
concept is_ast_primary = traits::is_ast_primary_v<T>;

template <class T>
concept is_ast_ref = traits::is_ast_ref_v<T>;

template <class TAst, class... Annots>
concept ast_annotated_by = traits::is_ast_annotated_by_v<TAst, Annots...>;

template <class T>
concept is_variant_ptr = traits::ast_class_type_v<T> == traits::ASTClassType::VariantPtr;

template <class T>
concept is_array_ptr = traits::ast_class_type_v<T> == traits::ASTClassType::ArrayPtr;

template <class T>
concept is_node_ptr = is_variant_ptr<T> || is_array_ptr<T>;

template <class T>
concept is_label = traits::ast_class_type_v<T> == traits::ASTClassType::Label;

template <class T>
concept is_array = traits::ast_class_type_v<T> == traits::ASTClassType::Array;

template <class T>
concept is_node = is_label<T> || is_array<T>;

template <class T>
concept is_scalar_token = traits::ast_class_type_v<T> == traits::ASTClassType::ScalarToken;

template <class T>
concept is_string_token = traits::ast_class_type_v<T> == traits::ASTClassType::StringToken;

template <class T>
concept is_token = is_string_token<T> || is_scalar_token<T>;

}  // namespace concepts

namespace traits {

template <concepts::is_label TLabel>
struct lbnf_category_of;

template <concepts::is_label TLabel>
using lbnf_category_of_t = lbnf_category_of<TLabel>::type;

template <concepts::is_label TLabel>
struct type_tag_of {
private:
    using cat_t = lbnf_category_of_t<TLabel>;
    static constexpr int signed_val = detail::pack_of_types_find_v<TLabel, cat_t>;
    static_assert(signed_val >= 0);

public:
    static constexpr uint32_t value = signed_val;
};

template <concepts::is_label TLabel>
constexpr uint32_t type_tag_of_v = type_tag_of<TLabel>::value;

template <concepts::is_array TArray>
struct array_value;

template <concepts::is_array TArray>
using ast_array_value_t = array_value<TArray>::type;

template <concepts::is_node T>
struct lbnf_coercion_level;

template <concepts::is_array T>
struct lbnf_coercion_level<T> {
    static constexpr int value = 0;
};

template <concepts::is_node T>
constexpr int lbnf_coercion_level_v = lbnf_coercion_level<T>::value;

template <class T>
    requires(ast_class_type_v<T> != ASTClassType::Unknown)
struct lbnf_name;

template <>
struct lbnf_name<std::string> {
    static constexpr std::string get_name() { return "<stringlike>"; }
};

template <>
struct lbnf_name<Integer> {
    static constexpr std::string get_name() { return "Integer"; }
};

template <>
struct lbnf_name<Double> {
    static constexpr std::string get_name() { return "Double"; }
};

template <>
struct lbnf_name<Char> {
    static constexpr std::string get_name() { return "Char"; }
};

template <>
struct lbnf_name<Bool> {
    static constexpr std::string get_name() { return "Bool"; }
};

// lbnf_name<Array<>> after Array definition

}  // namespace traits

/************************/
/* Abstract Syntax Tree */
/************************/

namespace pmr {

// DO NOT STORE
struct CustomMemoryResources {
    std::pmr::memory_resource* tree_memory{std::pmr::get_default_resource()};
    std::pmr::memory_resource* string_list_memory{std::pmr::get_default_resource()};
    std::pmr::memory_resource* extra_memory{std::pmr::get_default_resource()};
    // BEWARE of the backing array lifetime!
    std::initializer_list<std::pmr::memory_resource*> annotations_memory{
        std::pmr::get_default_resource()};
};

class SingleVectorMemoryResource final : public std::pmr::memory_resource {
public:
    SingleVectorMemoryResource(
        void* buffer, std::size_t size,
        std::pmr::memory_resource* upstream = std::pmr::get_default_resource()) noexcept;
    SingleVectorMemoryResource(const SingleVectorMemoryResource&) = delete;
    SingleVectorMemoryResource& operator=(const SingleVectorMemoryResource&) = delete;

private:
    void* try_alloc_front(std::size_t length, std::size_t alignment) noexcept;
    void* try_alloc_back(std::size_t length, std::size_t alignment) noexcept;

    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

    std::byte* m_buffer;
    std::size_t m_size;
    std::pmr::memory_resource* m_upstream;

    void* m_front = nullptr;
    void* m_back = nullptr;
    std::size_t m_front_end = 0;
    std::size_t m_back_begin;
};

}  // namespace pmr

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
class AST;
template <class... TAnnotations>
class ASTRef;

namespace detail {

template <class T, size_t N>
    requires std::is_trivially_copyable_v<T>
[[maybe_unused]] inline T load(const std::array<std::byte, N>& bytes, size_t offset) noexcept {
    static_assert(sizeof(T) <= N);
    assert(offset <= N - sizeof(T));
    T value;
    std::memcpy(&value, bytes.data() + offset, sizeof(T));
    return value;
}

template <class T, size_t N>
    requires std::is_trivially_copyable_v<T>
[[maybe_unused]] inline void store(std::array<std::byte, N>& bytes, size_t offset,
                                   T value) noexcept {
    static_assert(sizeof(T) <= N);
    assert(offset <= N - sizeof(T));
    std::memcpy(bytes.data() + offset, &value, sizeof(T));
}

struct alignas(8) ASTNodeItem {
    std::array<std::byte, 16> data{};

    uint32_t info() const { return load<uint32_t>(data, 0); }
    void info(uint32_t value) { store(data, 0, value); }
    uint32_t payload_index() const { return load<uint32_t>(data, 4); }
    void payload_index(uint32_t value) { store(data, 4, value); }
};

struct alignas(8) Word8 {
    std::array<std::byte, 8> data{};
};

static_assert(sizeof(ASTNodeItem) == 16 && sizeof(Word8) == 8);

constexpr inline size_t extra_words(size_t bytes) {
    return (bytes + sizeof(Word8) - 1) / sizeof(Word8);
}

struct ASTNewNodeInfo {
    uint32_t node_index;
    uint32_t extras_index;
    uint32_t strings_index;
};

template <class T, class Alloc>
constexpr inline void reserve_at_least(std::vector<T, Alloc>& vec, size_t cap) {
    size_t curcap = vec.capacity();
    if (curcap >= cap) return;
    const size_t mxsize = vec.max_size();
    if (cap > mxsize) cap = mxsize;
    if ((curcap & (static_cast<size_t>(1) << (sizeof(size_t) * 8 - 1))) || curcap * 2 < cap)
        curcap = cap;
    else
        curcap *= 2;
    vec.reserve(curcap);
}

struct ASTCore {
    std::pmr::vector<detail::ASTNodeItem> tree;
    std::pmr::vector<std::string> string_tokens;
    std::pmr::vector<detail::Word8> extra;

    // The extra index counts Word8 elements. Byte offsets are relative to that index.
    template <class T>
    T load_extra(uint32_t start, size_t offset) const {
        return load<T>(extra[start + offset / sizeof(Word8)].data, offset % sizeof(Word8));
    }
    template <class T>
    void store_extra(uint32_t start, size_t offset, T value) {
        store(extra[start + offset / sizeof(Word8)].data, offset % sizeof(Word8), value);
    }

    ASTCore() = default;
    explicit ASTCore(pmr::CustomMemoryResources mr)
        : tree(mr.tree_memory), string_tokens(mr.string_list_memory), extra(mr.extra_memory) {}

    ASTCore(const ASTCore&) = default;
    ASTCore(const ASTCore& other, pmr::CustomMemoryResources mr)
        : tree(other.tree, mr.tree_memory),
          string_tokens(other.string_tokens, mr.string_list_memory),
          extra(other.extra, mr.extra_memory) {}

    ASTCore(ASTCore&&) = default;
    ASTCore(ASTCore&& other, pmr::CustomMemoryResources mr)
        : tree(std::move(other.tree), mr.tree_memory),
          string_tokens(std::move(other.string_tokens), mr.string_list_memory),
          extra(std::move(other.extra), mr.extra_memory) {}

    ASTCore& operator=(const ASTCore&) = default;
    ASTCore& operator=(ASTCore&&) = default;

    ASTCore(std::pmr::vector<detail::ASTNodeItem> tree, std::pmr::vector<std::string> string_tokens,
            std::pmr::vector<detail::Word8> extra)
        : tree(std::move(tree)), string_tokens(std::move(string_tokens)), extra(std::move(extra)) {}

    ~ASTCore() = default;
};

struct AST_privates {
    template <concepts::is_ast_primary TAst>
    static ASTCore& core(TAst& ast) {
        return ast.core;
    }
    template <concepts::is_ast_primary TAst>
    static const ASTCore& core(const TAst& ast) {
        return ast.core;
    }
    template <concepts::is_ast_ref TAst>
    static ASTCore& core(const TAst& ast) {
        return *ast.core;
    };
    template <concepts::is_ast_primary TAst>
    static std::pmr::vector<detail::ASTNodeItem>& tree(TAst& ast) {
        return ast.core.tree;
    }
    template <concepts::is_ast_primary TAst>
    static const std::pmr::vector<detail::ASTNodeItem>& tree(const TAst& ast) {
        return ast.core.tree;
    }
    template <concepts::is_ast_ref TAst>
    static std::pmr::vector<detail::ASTNodeItem>& tree(const TAst& ast) {
        return ast.core->tree;
    }
    template <concepts::is_ast_primary TAst>
    static std::pmr::vector<std::string>& string_tokens(TAst& ast) {
        return ast.core.string_tokens;
    }
    template <concepts::is_ast_primary TAst>
    static const std::pmr::vector<std::string>& string_tokens(const TAst& ast) {
        return ast.core.string_tokens;
    }
    template <concepts::is_ast_ref TAst>
    static std::pmr::vector<std::string>& string_tokens(const TAst& ast) {
        return ast.core->string_tokens;
    }
    template <concepts::is_ast_primary TAst>
    static std::pmr::vector<detail::Word8>& extra(TAst& ast) {
        return ast.core.extra;
    }
    template <concepts::is_ast_primary TAst>
    static const std::pmr::vector<detail::Word8>& extra(const TAst& ast) {
        return ast.core.extra;
    }
    template <concepts::is_ast_ref TAst>
    static std::pmr::vector<detail::Word8>& extra(const TAst& ast) {
        return ast.core->extra;
    }
    template <class TAnnot, class... Annots>
        requires concepts::detail::same_as_any_of<TAnnot, Annots...>
    static std::pmr::vector<TAnnot>& annots(AST<Annots...>& ast) {
        return std::get<std::pmr::vector<TAnnot>>(ast.annots);
    }
    template <class TAnnot, class... Annots>
        requires concepts::detail::same_as_any_of<TAnnot, Annots...>
    static const std::pmr::vector<TAnnot>& annots(const AST<Annots...>& ast) {
        return std::get<std::pmr::vector<TAnnot>>(ast.annots);
    }
    template <class TAnnot, class... Annots>
        requires concepts::detail::same_as_any_of<TAnnot, Annots...>
    static std::pmr::vector<TAnnot>& annots(const ASTRef<Annots...>& ast) {
        return *std::get<std::pmr::vector<TAnnot>*>(ast.annots);
    }
    template <concepts::is_ast_primary TAst>
    static auto& annots_tuple(TAst& ast) {
        return ast.annots;
    }
    template <concepts::is_ast_primary TAst>
    static const auto& annots_tuple(const TAst& ast) {
        return ast.annots;
    }
    template <concepts::is_ast_primary TAst>
    static ASTNewNodeInfo emplace_back(TAst& ast, uint32_t nextra, uint32_t nstrings) {
        return ast.emplace_back(nextra, nstrings);
    }
};

}  // namespace detail

template <concepts::is_variant_ptr... TNodePtr>
    requires(sizeof...(TNodePtr) > 0)
class Visit;
template <class...>
class NodePtr;
template <class>
class Array;

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
class AST {
    detail::ASTCore core;
    std::tuple<std::pmr::vector<TAnnotations>...> annots;

    template <bool ReplaceAllocators, class... TOtherAnnots>
    static inline std::tuple<std::pmr::vector<TAnnotations>...> transform_annotations(
        std::tuple<TOtherAnnots...>&& other, uint32_t default_size,
        std::initializer_list<std::pmr::memory_resource*> new_annotations_memory);

    detail::ASTNewNodeInfo emplace_back(uint32_t nextra, uint32_t nstrings);
    friend detail::AST_privates;

public:
    AST(uint32_t reserved_space = 128) : AST(pmr::CustomMemoryResources{}, reserved_space) {}
    explicit AST(pmr::CustomMemoryResources mr, uint32_t reserved_space = 128)
        : core(mr), annots([&]<size_t... I>(std::index_sequence<I...>) {
              using annots_t = decltype(annots);
              const size_t n_annot_resources = mr.annotations_memory.size();
              if (!n_annot_resources)
                  return annots_t();
              else
                  return annots_t{std::tuple_element_t<I, annots_t>(
                      {mr.annotations_memory.begin()[I % n_annot_resources]})...};
          }(std::make_index_sequence<sizeof...(TAnnotations)>())) {
        reserve_at_least(reserved_space);
    }

    AST(const AST& other) = default;
    AST(const AST& other, pmr::CustomMemoryResources mr)
        : core(other.core, mr), annots([&]<size_t... I>(std::index_sequence<I...>) {
              using annots_t = decltype(annots);
              const size_t n_annot_resources = mr.annotations_memory.size();
              if (!n_annot_resources)
                  return annots_t(other.annots);
              else
                  return annots_t{std::tuple_element_t<I, annots_t>(
                      std::get<I>(other.annots),
                      {mr.annotations_memory.begin()[I % n_annot_resources]})...};
          }(std::make_index_sequence<sizeof...(TAnnotations)>())) {}

    AST(AST&& other) = default;
    AST(AST&& other, pmr::CustomMemoryResources mr)
        : core(std::move(other.core), mr), annots([&]<size_t... I>(std::index_sequence<I...>) {
              using annots_t = decltype(annots);
              const size_t n_annot_resources = mr.annotations_memory.size();
              if (!n_annot_resources)
                  return annots_t(std::move(other.annots));
              else
                  return annots_t{std::tuple_element_t<I, annots_t>(
                      std::get<I>(std::move(other.annots)),
                      {mr.annotations_memory.begin()[I % n_annot_resources]})...};
          }(std::make_index_sequence<sizeof...(TAnnotations)>())) {}

    AST& operator=(const AST&) = default;
    AST& operator=(AST&&) = default;

    ~AST() = default;

    template <class... TOtherAnnots>
    AST(AST<TOtherAnnots...>&& other,
        std::initializer_list<std::pmr::memory_resource*> new_annotations_memory = {})
        : core(std::move(detail::AST_privates::core(other))),
          annots{transform_annotations<false>(std::move(detail::AST_privates::annots_tuple(other)),
                                              core.tree.size(), new_annotations_memory)} {}
    template <class... TOtherAnnots>
    AST(AST<TOtherAnnots...>&& other, pmr::CustomMemoryResources mr)
        : core(std::move(detail::AST_privates::core(other)), mr),
          annots{transform_annotations<true>(std::move(detail::AST_privates::annots_tuple(other)),
                                             core.tree.size(), mr.annotations_memory)} {}

    void reserve_at_least(uint32_t count) {
        detail::reserve_at_least(core.tree, count);
        [&]<size_t... I>(std::index_sequence<I...>) {
            (detail::reserve_at_least(std::get<I>(annots), count), ...);
        }(std::make_index_sequence<sizeof...(TAnnotations)>());
    }
    void strings_reserve_at_least(uint32_t count) {
        detail::reserve_at_least(core.string_tokens, count);
    }
    void extras_reserve_at_least(uint32_t count) { detail::reserve_at_least(core.extra, count); }

    uint32_t size() const { return core.tree.size(); }
    template <concepts::detail::default_constructible... T>
        requires(sizeof...(T) > 0)
    AST<TAnnotations..., T...> annotate(
        std::initializer_list<std::pmr::memory_resource*> new_annotations_memory = {
            std::pmr::get_default_resource()}) && {
        return AST<TAnnotations..., T...>(std::move(*this), new_annotations_memory);
    }

    template <class TAnnot, concepts::is_node_ptr TPtr>
        requires(std::same_as<TAnnot, TAnnotations> || ...)
    inline TAnnot& annotation(TPtr ptr)
        requires(sizeof...(TAnnotations) > 0);
    template <class TAnnot, concepts::is_node_ptr TPtr>
        requires(std::same_as<TAnnot, TAnnotations> || ...)
    inline const TAnnot& annotation(TPtr ptr) const
        requires(sizeof...(TAnnotations) > 0);

    template <concepts::is_variant_ptr... TPtr>
        requires(sizeof...(TPtr) > 0)
    inline Visit<TPtr...> visit(TPtr... ptrs) {
        return {*this, ptrs...};
    }
    template <concepts::is_label TLabel, concepts::is_label... TLs>
        requires(concepts::detail::same_as_any_of<TLabel, TLs...> && sizeof...(TLs) > 1)
    inline TLabel unchecked_get(NodePtr<TLs...> ptr);
    template <concepts::is_label TLabel, concepts::is_label... TLs>
        requires(concepts::detail::same_as_any_of<TLabel, TLs...>)
    inline std::optional<TLabel> checked_get(NodePtr<TLs...> ptr);
    template <concepts::is_label TLabel>
    inline TLabel get(NodePtr<TLabel> ptr);
    template <concepts::is_array TArray>
    inline TArray get(NodePtr<TArray> ptr);

    template <concepts::is_node_ptr TPtr>
    inline std::pair<AST, TPtr> preorder(TPtr root) &;
    template <concepts::is_node_ptr TPtr>
    inline std::pair<AST, TPtr> preorder(TPtr root) &&;
};

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
detail::ASTNewNodeInfo AST<TAnnotations...>::emplace_back(uint32_t nextra, uint32_t nstrings) {
    uint32_t res_index = core.tree.size();
    core.tree.emplace_back();
    uint32_t extra_index = core.extra.size();
    uint32_t strings_index = core.string_tokens.size();
    core.extra.resize(extra_index + nextra);
    core.string_tokens.resize(strings_index + nstrings);
    [this]<size_t... Indices>(std::index_sequence<Indices...>) {
        (std::get<Indices>(annots).emplace_back(), ...);
    }(std::make_index_sequence<sizeof...(TAnnotations)>());
    return {res_index, extra_index, strings_index};
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <bool ReplaceAllocators, class... TOtherAnnots>
inline std::tuple<std::pmr::vector<TAnnotations>...> AST<TAnnotations...>::transform_annotations(
    std::tuple<TOtherAnnots...>&& other, uint32_t default_size,
    std::initializer_list<std::pmr::memory_resource*> new_annotations_memory) {
    const size_t n_annot_resources = new_annotations_memory.size();
    using return_type = std::tuple<std::pmr::vector<TAnnotations>...>;
    static constexpr auto other_indices = std::integer_sequence<
        int, detail::pack_find_v<std::pmr::vector<TAnnotations>, TOtherAnnots...>...>();
    return [&]<int... OtherIndices, size_t... MyIndices>(
               std::integer_sequence<int, OtherIndices...>,
               std::index_sequence<MyIndices...>) -> return_type {
        return {[&]() -> std::pmr::vector<TAnnotations> {
            if constexpr (OtherIndices == -1) {
                return std::pmr::vector<TAnnotations>(
                    default_size,
                    n_annot_resources
                        ? new_annotations_memory.begin()[MyIndices % n_annot_resources]
                        : std::pmr::get_default_resource());
            } else {
                if constexpr (ReplaceAllocators)
                    return std::pmr::vector<TAnnotations>(
                        std::move(std::get<OtherIndices>(other)),
                        n_annot_resources
                            ? new_annotations_memory.begin()[MyIndices % n_annot_resources]
                            : std::pmr::get_default_resource());
                else
                    return std::move(std::get<OtherIndices>(other));
            }
        }()...};
    }(other_indices, std::make_index_sequence<sizeof...(TAnnotations)>());
}

namespace traits {

template <class... Ts>
struct is_ast_primary<AST<Ts...>> {
    static constexpr bool value = true;
};

template <class... RealAnnots, class... NeededAnnots>
struct is_ast_annotated_by<AST<RealAnnots...>, NeededAnnots...> {
    static constexpr bool value = (... && (detail::pack_find_v<NeededAnnots, RealAnnots...> >= 0));
};

}  // namespace traits

template <class... TAnnotations>
class ASTRef {
    friend detail::AST_privates;
    detail::ASTCore* core;
    std::tuple<std::pmr::vector<TAnnotations>*...> annots;

public:
    template <concepts::ast_annotated_by<TAnnotations...> TAst>
    explicit ASTRef(TAst& ast)
        : core{&detail::AST_privates::core(ast)},
          annots{&detail::AST_privates::annots<TAnnotations>(ast)...} {}
    explicit ASTRef(detail::ASTCore& core)
        requires(sizeof...(TAnnotations) == 0)
        : core{&core} {}
    ASTRef() = delete;
    uint32_t size() const { return core->tree.size(); }

    template <class TAnnot, concepts::is_node_ptr TPtr>
        requires(std::same_as<TAnnot, TAnnotations> || ...)
    inline TAnnot& annotation(TPtr ptr) const
        requires(sizeof...(TAnnotations) > 0);

    template <concepts::is_variant_ptr... TPtr>
        requires(sizeof...(TPtr) > 0)
    inline Visit<TPtr...> visit(TPtr... ptrs) const {
        return {const_cast<ASTRef&>(*this), ptrs...};
    }
    template <concepts::is_label TLabel, concepts::is_label... TLs>
        requires(concepts::detail::same_as_any_of<TLabel, TLs...> && sizeof...(TLs) > 1)
    inline TLabel unchecked_get(NodePtr<TLs...> ptr) const;
    template <concepts::is_label TLabel, concepts::is_label... TLs>
        requires(concepts::detail::same_as_any_of<TLabel, TLs...>)
    inline std::optional<TLabel> checked_get(NodePtr<TLs...> ptr) const;
    template <concepts::is_label TLabel>
    inline TLabel get(NodePtr<TLabel> ptr) const;
    template <concepts::is_array TArray>
    inline TArray get(NodePtr<TArray> ptr) const;

    template <bool Move = false, concepts::is_node_ptr TPtr>
    inline std::pair<AST<TAnnotations...>, TPtr> preorder(TPtr root) const;
};

namespace traits {

template <class... TAnnotations>
struct is_ast_ref<ASTRef<TAnnotations...>> {
    static constexpr bool value = true;
};

template <class... RealAnnots, class... NeededAnnots>
struct is_ast_annotated_by<ASTRef<RealAnnots...>, NeededAnnots...> {
    static constexpr bool value = (... && (detail::pack_find_v<NeededAnnots, RealAnnots...> >= 0));
};

}  // namespace traits

/**************************/
/* Node Pointer (general) */
/**************************/

template <class...>
class NodePtr {
    static_assert(false, "This kind of AST pointer is not supported");
};

template <concepts::is_array TArray>
class NodePtr<TArray>;

namespace detail {
struct NodePtr_privates {
    template <concepts::is_node_ptr TPtr>
    static uint32_t Index(TPtr ptr) {
        return ptr.index;
    }
    template <concepts::is_node_ptr TPtr>
    static TPtr Create(uint32_t index) {
        return TPtr(index);
    }
};

}  // namespace detail

/************************/
/* Variant Node Pointer */
/************************/

namespace detail {

template <size_t Index, class... Ts>
struct pack_of_types_index<Index, NodePtr<Ts...>> {
    using type = pack_index<Index, Ts...>::type;
};

template <class T, class... Ts>
struct pack_of_types_find<T, NodePtr<Ts...>> {
    static constexpr int value = pack_find<T, Ts...>::value;
};

template <class... Ts>
struct pack_of_types_size<NodePtr<Ts...>> {
    static constexpr size_t value = sizeof...(Ts);
};

template <size_t Index, class... Ts, class... Packs>
struct packs_mdindex<Index, NodePtr<Ts...>, Packs...> {
private:
    static constexpr size_t coef = (pack_of_types_size_v<Packs> * ...);
    using rest_t = packs_mdindex<Index % coef, Packs...>::type;
    template <class, class>
    struct Prepender {};
    template <class L, class... Rs>
    struct Prepender<L, pack_of_types<Rs...>> {
        using type = pack_of_types<L, Rs...>;
    };

public:
    using type = Prepender<pack_index_t<Index / coef, Ts...>, rest_t>::type;
};

template <size_t Index, class... Ts>
struct packs_mdindex<Index, NodePtr<Ts...>> {
    using type = pack_of_types<pack_index_t<Index, Ts...>>;
};

}  // namespace detail

template <concepts::is_label... Ts>
    requires(sizeof...(Ts) > 1)
class NodePtr<Ts...> {
    uint32_t index;
    NodePtr(uint32_t index) : index{index} {}
    friend detail::NodePtr_privates;

public:
    template <concepts::is_ast TAst>
    Visit<NodePtr> visit(TAst& ast) const {
        return {ast, *this};
    }
    template <concepts::detail::same_as_any_of<Ts...> TLabel, concepts::is_ast TAst>
    std::optional<TLabel> checked_get(TAst& ast) const {
        return ast.template checked_get<TLabel>(*this);
    }
    template <concepts::detail::same_as_any_of<Ts...> TLabel, concepts::is_ast TAst>
    TLabel unchecked_get(TAst& ast) const {
        return ast.template unchecked_get<TLabel>(*this);
    }
    template <concepts::detail::default_constructible TAnnot, class... TAnnots>
        requires concepts::detail::same_as_any_of<TAnnot, TAnnots...>
    TAnnot& annotation(AST<TAnnots...>& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
    template <concepts::detail::default_constructible TAnnot, class... TAnnots>
        requires concepts::detail::same_as_any_of<TAnnot, TAnnots...>
    const TAnnot& annotation(const AST<TAnnots...>& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
};

template <concepts::is_label TLabel>
class NodePtr<TLabel> {
    uint32_t index;
    NodePtr(uint32_t index) : index{index} {}
    friend detail::NodePtr_privates;

public:
    template <concepts::is_ast TAst>
    Visit<NodePtr> visit(TAst& ast) const {
        return {ast, *this};
    }
    template <concepts::is_ast TAst>
    TLabel get(TAst& ast) const {
        return ast.get(*this);
    }
    template <concepts::detail::default_constructible TAnnot, class... TAnnots>
        requires concepts::detail::same_as_any_of<TAnnot, TAnnots...>
    TAnnot& annotation(AST<TAnnots...>& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
    template <concepts::detail::default_constructible TAnnot, class... TAnnots>
        requires concepts::detail::same_as_any_of<TAnnot, TAnnots...>
    const TAnnot& annotation(const AST<TAnnots...>& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
};

namespace traits {
template <concepts::is_label... Ts>
struct ast_class_type<NodePtr<Ts...>> {
    static constexpr ASTClassType value = ASTClassType::VariantPtr;
};
}  // namespace traits

template <class... Funcs>
class Cases : private Funcs... {
public:
    using Funcs::operator()...;
};
template <class... Funcs>
Cases(Funcs&&...) -> Cases<Funcs...>;

template <concepts::is_variant_ptr... TNodePtr>
    requires(sizeof...(TNodePtr) > 0)
class Visit {
    detail::ASTCore* ast;
    std::array<uint32_t, sizeof...(TNodePtr)> indices;

    Visit(detail::ASTCore& ast, TNodePtr... ptrs)
        : ast{&ast}, indices{detail::NodePtr_privates::Index(ptrs)...} {}

public:
    template <concepts::is_ast TAst>
    Visit(TAst& ast, TNodePtr... ptrs) : Visit(detail::AST_privates::core(ast), ptrs...) {}
    template <class Visitor>
    auto operator()(Visitor&&)
        -> std::invoke_result_t<Visitor&&, detail::pack_of_types_index_t<0ULL, TNodePtr>...>;
    template <class Visitor>
    decltype(auto) visit(Visitor&& visitor) {
        return (*this)(std::forward<Visitor>(visitor));
    }
};

template <class... TNodePtr, class Visitor>
inline decltype(auto) operator|(Visit<TNodePtr...>&& visited, Visitor&& f) {
    return std::move(visited)(std::forward<Visitor>(f));
}

namespace detail {

struct AnyAstNode_privates {
    template <concepts::is_label Label, class... Args>
    static Label create_label(Args&&... args) {
        return Label(std::forward<Args>(args)...);
    }
    template <concepts::is_array TArray, class... Args>
    static TArray create_array(Args&&... args) {
        return TArray(std::forward<Args>(args)...);
    }
    template <concepts::is_label TLabel, concepts::is_ast TAst>
    static ASTNewNodeInfo reserve_space(TAst& ast) {
        return TLabel::base_t::reserve_space(ast);
    }
    template <concepts::is_array TArray, concepts::is_ast TAst>
    static ASTNewNodeInfo reserve_space(TAst& ast, uint32_t size) {
        return TArray::reserve_space(ast, size);
    }
    template <concepts::is_label TLabel>
    using label_base_t = TLabel::base_t;
};

}  // namespace detail

template <concepts::is_variant_ptr... TNodePtr>
    requires(sizeof...(TNodePtr) > 0)
template <class Visitor>
auto Visit<TNodePtr...>::operator()(Visitor&& visitor)
    -> std::invoke_result_t<Visitor&&, detail::pack_of_types_index_t<0ULL, TNodePtr>...> {
    using namespace detail;
    constexpr size_t npacks = sizeof...(TNodePtr);
    using proxy_t = std::invoke_result_t<Visitor&&, pack_of_types_index_t<0ULL, TNodePtr>...> (*)(
        Visitor&&, ASTCore&, const std::array<uint32_t, npacks>&);
    static constexpr std::array vtable = []<size_t... TIndices>(
                                             std::integer_sequence<size_t, TIndices...>) {
        return std::array<proxy_t, sizeof...(TIndices)>{
            [](Visitor&& vis, ASTCore& ast,
               const std::array<uint32_t, npacks>& indices) -> decltype(auto) {
                using MyTypesPack = packs_mdindex_t<TIndices, TNodePtr...>;
                return [&]<class... MyTypes, size_t... MyTypeIndices>(
                           pack_of_types<MyTypes...>,
                           std::integer_sequence<size_t, MyTypeIndices...>) -> decltype(auto) {
                    return std::forward<Visitor>(vis)(
                        AnyAstNode_privates::create_label<MyTypes>(ast, indices[MyTypeIndices])...);
                }(MyTypesPack(), std::make_index_sequence<pack_of_types_size_v<MyTypesPack>>());
            }...};
    }(std::make_index_sequence<(pack_of_types_size_v<TNodePtr> * ...)>());
    static constexpr std::array<size_t, npacks> coefs{pack_of_types_size_v<TNodePtr>...};
    size_t totalindex = 0;
    const auto& treenodes = ast->tree;
    for (size_t i = 0; i < std::size(indices); i++) {
        if (coefs[i] == 1) continue;  // Must not access treenodes[i].info() of a singleton variant
        totalindex = totalindex * coefs[i] + treenodes[indices[i]].info();
    }
    return vtable[totalindex](std::forward<Visitor>(visitor), *ast, indices);
}

/**********************/
/* Array Node Pointer */
/**********************/

namespace traits {

template <concepts::is_array TArray>
struct ast_class_type<NodePtr<TArray>> {
    static constexpr ASTClassType value = ASTClassType::ArrayPtr;
};

}  // namespace traits

template <concepts::is_array TArray>
class NodePtr<TArray> {
    uint32_t index;
    NodePtr(uint32_t index) : index{index} {}
    friend detail::NodePtr_privates;

public:
    template <concepts::is_ast TAst>
    TArray get(TAst& ast) {
        return ast.get(*this);
    }
    template <class TAnnot, concepts::ast_annotated_by<TAnnot> TAst>
    TAnnot& annotation(TAst& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
    template <class TAnnot, concepts::ast_annotated_by<TAnnot> TAst>
    const TAnnot& annotation(const TAst& ast) {
        return ast.template annotation<TAnnot>(*this);
    }
};

/**********/
/* Arrays */
/**********/

template <class>
class Array {
    static_assert(false, "Arrays of this type are not supported in the AST");
};

namespace traits {
template <class Item>
struct ast_class_type<Array<Item>> {
    static constexpr ASTClassType value = ASTClassType::Array;
};
template <class T>
struct array_value<Array<T>> {
    using type = T;
};
template <class T>
struct lbnf_name<Array<T>> {
public:
    static constexpr std::string get_name() {
        return std::string("List") + lbnf_name<T>::get_name();
    }
};
template <class T>
struct lbnf_name<NodePtr<Array<T>>> {
public:
    static constexpr std::string get_name() { return lbnf_name<Array<T>>::get_name(); }
};

}  // namespace traits

namespace detail {
template <class TOwner, bool IsReverse>
struct iterator_templated {
private:
    static constexpr bool IsConst = std::is_same_v<TOwner, const TOwner>;
    using ItemRefWrapper = typename TOwner::ItemRefWrapper;
    using T = decltype(std::declval<ItemRefWrapper>().read());
    friend iterator_templated<const TOwner, IsReverse>;

public:
    // Do not use the default constructor.
    // std::ranges::end requires that iterator satisfies std::sentinel_for, which requires
    // std::default_constructible.
    // stdlibc++ solves this by defining the constructor anyway, so we do the same.
    iterator_templated() = default;
    iterator_templated(const iterator_templated&) = default;
    iterator_templated(iterator_templated&&) = default;
    iterator_templated& operator=(const iterator_templated&) = default;
    iterator_templated& operator=(iterator_templated&&) = default;
    ~iterator_templated() = default;
    iterator_templated(const iterator_templated<std::remove_const_t<TOwner>, IsReverse>& other)
        requires(IsConst)
        : owner{other.owner}, index{other.index} {}
    iterator_templated& operator=(
        const iterator_templated<std::remove_const_t<TOwner>, IsReverse>& other)
        requires(IsConst)
    {
        owner = other.owner;
        index = other.index;
        return *this;
    }
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = int32_t;
    using pointer = T*;
    using reference = std::conditional_t<IsConst, T, ItemRefWrapper>;
    using value_type = T;

private:
    TOwner* owner = nullptr;
    uint32_t index{};

    static constexpr int IndexIncrement = (!IsReverse) * 2 - 1;

    iterator_templated(TOwner& owner, uint32_t index) : owner{&owner}, index{index} {}
    friend std::remove_const_t<TOwner>;

public:
    reference operator*() const { return (*owner)[index - !!IsReverse]; }
    iterator_templated& operator--() {
        index -= IndexIncrement;
        return *this;
    }
    iterator_templated operator--(int) {
        auto res = *this;
        index -= IndexIncrement;
        return res;
    }
    iterator_templated& operator++() {
        index += IndexIncrement;
        return *this;
    }
    iterator_templated operator++(int) {
        auto res = *this;
        index += IndexIncrement;
        return res;
    }
    iterator_templated& operator+=(difference_type d) {
        index += IndexIncrement * static_cast<int32_t>(d);
        return *this;
    }
    iterator_templated& operator-=(difference_type d) {
        index -= IndexIncrement * static_cast<int32_t>(d);
        return *this;
    }
    iterator_templated operator+(difference_type d) const { return iterator_templated{*this} += d; }
    iterator_templated operator-(difference_type d) const { return iterator_templated{*this} -= d; }
    std::strong_ordering operator<=>(const iterator_templated& other) const {
        if constexpr (IsReverse)
            return other.index <=> index;
        else
            return index <=> other.index;
    }
    bool operator==(const iterator_templated& other) const { return index == other.index; }
    bool operator!=(const iterator_templated& other) const { return index != other.index; }
};

template <class T>
class ArrayOfScalars {
    // Short lists use all bytes after the size (with padding for 8-byte elements).
    // Long lists reserve the second uint32_t for the starting Word8 index.
    static_assert(sizeof(Word8) % sizeof(T) == 0);
    static constexpr size_t ShortStart = sizeof(T) == 8 ? 8 : 4;
    static constexpr size_t LongStart = 8;
    static constexpr size_t ShortInlineCapacity = (sizeof(ASTNodeItem) - ShortStart) / sizeof(T);
    static constexpr size_t LongInlineCapacity = (sizeof(ASTNodeItem) - LongStart) / sizeof(T);

protected:
    detail::ASTCore* ast;

private:
    ASTNodeItem fields{};

protected:
    uint32_t myindex;

private:
    static constexpr bool is_short_list(uint32_t size) { return size <= ShortInlineCapacity; }

    size_t inline_capacity() const {
        return is_short_list(size()) ? ShortInlineCapacity : LongInlineCapacity;
    }
    size_t inline_offset(uint32_t index) const {
        return (is_short_list(size()) ? ShortStart : LongStart) + index * sizeof(T);
    }

    T get_by_index(uint32_t index) const {
        if (index >= inline_capacity())
            return ast->load_extra<T>(fields.payload_index(),
                                      (index - LongInlineCapacity) * sizeof(T));
        return load<T>(fields.data, inline_offset(index));
    }

    template <bool Commit = true>
    void set_by_index(uint32_t index, T value) {
        if (index >= inline_capacity()) {
            ast->store_extra(fields.payload_index(), (index - LongInlineCapacity) * sizeof(T),
                             value);
            return;
        }
        const auto offset = inline_offset(index);
        store(fields.data, offset, value);
        if constexpr (Commit) store(ast->tree[myindex].data, offset, value);
    }

public:
    ArrayOfScalars(ASTCore& ast, uint32_t index)
        : ast{&ast}, fields{ast.tree[index]}, myindex{index} {}
    ArrayOfScalars(ASTCore& ast, detail::ASTNodeItem fields, uint32_t index)
        : ast{&ast}, fields{fields}, myindex{index} {}

    using iterator = iterator_templated<ArrayOfScalars, false>;
    using const_iterator = iterator_templated<const ArrayOfScalars, false>;
    using reverse_iterator = iterator_templated<ArrayOfScalars, true>;
    using const_reverse_iterator = iterator_templated<const ArrayOfScalars, true>;

    struct ItemRefWrapper {
        operator T() const { return read(); }
        T read() const { return owner->get_by_index(index); }
        ItemRefWrapper& operator=(T other) {
            owner->set_by_index(index, other);
            return *this;
        }
        ItemRefWrapper(const ItemRefWrapper&) = default;
        ItemRefWrapper& operator=(const ItemRefWrapper& other) { return *this = other.read(); }
        ItemRefWrapper& assign(T other) { return *this = other; }

    private:
        friend ArrayOfScalars;
        ArrayOfScalars* owner;
        uint32_t index;
        ItemRefWrapper(ArrayOfScalars& owner, uint32_t index) : owner{&owner}, index{index} {}
    };

    uint32_t size() const { return fields.info(); }
    bool empty() const { return !size(); }
    ItemRefWrapper at(uint32_t index) {
        if (index >= size()) throw std::range_error("AST List access: index out of range");
        return (*this)[index];
    }
    ItemRefWrapper operator[](uint32_t index) { return ItemRefWrapper(*this, index); }
    T at(uint32_t index) const {
        if (index >= size()) throw std::range_error("AST List access: index out of range");
        return (*this)[index];
    }
    T operator[](uint32_t index) const { return get_by_index(index); }

    iterator begin() { return {*this, 0}; }
    iterator end() { return {*this, size()}; }
    const_iterator begin() const { return {*this, 0}; }
    const_iterator end() const { return {*this, size()}; }
    const_iterator cbegin() const { return {*this, 0}; }
    const_iterator cend() const { return {*this, size()}; }
    reverse_iterator rbegin() { return {*this, size()}; }
    reverse_iterator rend() { return {*this, 0}; }
    const_reverse_iterator rbegin() const { return {*this, size()}; }
    const_reverse_iterator rend() const { return {*this, 0}; }
    const_reverse_iterator crbegin() const { return {*this, size()}; }
    const_reverse_iterator crend() const { return {*this, 0}; }

    template <class U>
    U& annotation() {
        return AST_privates::annots<U>(this->ast)[myindex];
    }
    template <class U>
    const U& annotation() const {
        return AST_privates::annots<U>(this->ast)[myindex];
    }

    template <concepts::is_ast_primary TAst>
    static ASTNewNodeInfo reserve_space(TAst& ast, uint32_t size) {
        const auto words =
            is_short_list(size) ? 0 : extra_words((size - LongInlineCapacity) * sizeof(T));
        return AST_privates::emplace_back(ast, words, 0);
    }

    template <std::ranges::sized_range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, T>)
    ArrayOfScalars(ASTCore& ast, ASTNewNodeInfo reserved_space, Range&& range) : ast{&ast} {
        const uint32_t n = std::ranges::size(range);
        fields.info(n);
        if (!is_short_list(n)) fields.payload_index(reserved_space.extras_index);
        myindex = reserved_space.node_index;
        uint32_t index = 0;
        for (auto&& value : range) set_by_index<false>(index++, value);
        ast.tree[reserved_space.node_index] = fields;
    }

    template <concepts::is_ast_primary TAst, std::ranges::sized_range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, T>)
    ArrayOfScalars(TAst& ast, Range&& range)
        : ArrayOfScalars(AST_privates::core(ast), reserve_space(ast, std::ranges::size(range)),
                         std::forward<Range>(range)) {}
    template <concepts::is_ast_primary TAst, std::same_as<T>... Items>
    ArrayOfScalars(TAst& ast, Items... items)
        : ArrayOfScalars(ast, std::array<T, sizeof...(Items)>{items...}) {}
    template <concepts::is_ast_primary TAst, std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, T> &&
                 !std::ranges::sized_range<Range>)
    ArrayOfScalars(TAst& ast, Range&& range)
        : ArrayOfScalars(ast, std::vector(std::forward<Range>(range).begin(),
                                          std::forward<Range>(range).end())) {}
    template <std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, T> &&
                 !std::ranges::sized_range<Range>)
    ArrayOfScalars(ASTCore& ast, ASTNewNodeInfo reserved_space, Range&& range)
        : ArrayOfScalars(
              ast, reserved_space,
              std::vector(std::forward<Range>(range).begin(), std::forward<Range>(range).end())) {}
};

}  // namespace detail

template <concepts::is_node_ptr Item>
class Array<Item> : private detail::ArrayOfScalars<uint32_t> {
    using base_t = detail::ArrayOfScalars<uint32_t>;

private:
    using base_t::base_t;
    using base_t::reserve_space;
    friend detail::AnyAstNode_privates;

public:
    using base_t::empty;
    using base_t::size;

    ASTRef<> ast() const { return ASTRef<>(*base_t::ast); }

    NodePtr<Array> pointer() const {
        return detail::NodePtr_privates::Create<NodePtr<Array>>(this->myindex);
    }

    using iterator = detail::iterator_templated<Array, false>;
    using const_iterator = detail::iterator_templated<const Array, false>;
    using reverse_iterator = detail::iterator_templated<Array, true>;
    using const_reverse_iterator = detail::iterator_templated<const Array, true>;

    struct ItemRefWrapper {
    private:
        friend Array;
        friend iterator;
        friend reverse_iterator;
        base_t::ItemRefWrapper w;
        ItemRefWrapper(base_t::ItemRefWrapper w) : w{w} {}

    public:
        ItemRefWrapper& operator=(Item ptr) {
            w = detail::NodePtr_privates::Index(ptr);
            return *this;
        }
        operator Item() const { return read(); }
        Item read() const {
            return detail::NodePtr_privates::Create<Item>(static_cast<uint32_t>(w));
        }
        void assign(Item val) { (*this) = val; }
    };

    Item at(uint32_t index) const {
        return detail::NodePtr_privates::Create<Item>(base_t::at(index));
    }
    ItemRefWrapper at(uint32_t index) { return {base_t::at(index)}; }
    Item operator[](uint32_t index) const {
        return detail::NodePtr_privates::Create<Item>(base_t::operator[](index));
    }
    ItemRefWrapper operator[](uint32_t index) { return {base_t::operator[](index)}; }

    iterator begin() { return {*this, 0}; }
    iterator end() { return {*this, size()}; }
    const_iterator begin() const { return {*this, 0}; }
    const_iterator end() const { return {*this, size()}; }
    const_iterator cbegin() const { return {*this, 0}; }
    const_iterator cend() const { return {*this, size()}; }
    reverse_iterator rbegin() { return {*this, size()}; }
    reverse_iterator rend() { return {*this, 0}; }
    const_reverse_iterator rbegin() const { return {*this, size()}; }
    const_reverse_iterator rend() const { return {*this, 0}; }
    const_reverse_iterator crbegin() const { return {*this, size()}; }
    const_reverse_iterator crend() const { return {*this, 0}; }

private:
    static constexpr auto ExtractIndicesFromPointers =
        std::ranges::views::transform(detail::NodePtr_privates::Index<Item>);
    template <std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, Item>)
    Array(detail::ASTCore& ast, detail::ASTNewNodeInfo reserved_space, Range&& range)
        : base_t(ast, reserved_space, std::forward<Range>(range) | ExtractIndicesFromPointers) {}

public:
    template <concepts::is_ast_primary TAst, std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, Item>)
    Array(TAst& ast, Range&& range)
        : base_t(ast, std::forward<Range>(range) | ExtractIndicesFromPointers) {}
    template <concepts::is_ast_primary TAst>
    Array(TAst& ast, std::initializer_list<Item> items)
        : base_t(ast, items | ExtractIndicesFromPointers) {}
    template <concepts::is_ast_primary TAst, std::same_as<Item>... Items>
    Array(TAst& ast, Items... items) : base_t(ast, detail::NodePtr_privates::Index(items)...) {}
};

template <concepts::is_scalar_token Token>
class Array<Token> : private detail::ArrayOfScalars<Token> {
    using base_t = detail::ArrayOfScalars<Token>;

private:
    using base_t::base_t;
    using base_t::reserve_space;
    friend detail::AnyAstNode_privates;

public:
    ASTRef<> ast() const { return ASTRef<>(*base_t::ast); }

    NodePtr<Array> pointer() const {
        return detail::NodePtr_privates::Create<NodePtr<Array>>(this->myindex);
    }

    // clang-format off
    using base_t::begin;
    using base_t::end;
    using base_t::cbegin;
    using base_t::cend;
    using base_t::rbegin;
    using base_t::rend;
    using base_t::crbegin;
    using base_t::crend;
    // clang-format on

    using base_t::at;
    using typename base_t::ItemRefWrapper;
    using typename base_t::iterator;
    using base_t::operator[];
    using base_t::empty;
    using base_t::size;

    template <concepts::is_ast_primary TAst, std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, Token>)
    Array(TAst& ast, Range&& range) : base_t(ast, std::forward<Range>(range)) {}
    template <concepts::is_ast_primary TAst>
    Array(TAst& ast, std::initializer_list<Token> items) : base_t(ast, items) {}
    template <concepts::is_ast_primary TAst, std::same_as<Token>... Tokens>
    Array(TAst& ast, Tokens... tks) : base_t(ast, tks...) {}
};

template <>
class Array<std::string> {
    // ast node: {size, {strings_ptr, 0, 0}}
    detail::ASTCore* m_ast;
    uint32_t m_size;
    uint32_t strings_ptr;
    uint32_t myindex;
    auto strings() const { return m_ast->string_tokens.begin() + strings_ptr; }
    Array(detail::ASTCore& ast, uint32_t index) : Array(ast, ast.tree[index], index) {}
    Array(detail::ASTCore& ast, detail::ASTNodeItem data, uint32_t index)
        : m_ast{&ast}, m_size{data.info()}, strings_ptr{data.payload_index()}, myindex{index} {}
    Array(detail::ASTCore& ast, uint32_t size, uint32_t strings_ptr, uint32_t index)
        : m_ast{&ast}, m_size{size}, strings_ptr{strings_ptr}, myindex{index} {}

    friend detail::AnyAstNode_privates;

public:
    ASTRef<> ast() const { return ASTRef<>(*m_ast); }

    using iterator = std::pmr::vector<std::string>::iterator;
    using const_iterator = std::pmr::vector<std::string>::const_iterator;
    using reverse_iterator = std::pmr::vector<std::string>::reverse_iterator;
    using const_reverse_iterator = std::pmr::vector<std::string>::const_reverse_iterator;

    uint32_t size() const { return m_size; }
    bool empty() const { return !m_size; }
    std::string& at(uint32_t index) {
        if (index >= size())
            throw std::range_error("Array<std::string> access: index out of range");
        return strings()[index];
    }
    const std::string& at(uint32_t index) const {
        if (index >= size())
            throw std::range_error("Array<std::string> access: index out of range");
        return strings()[index];
    }
    std::string& operator[](uint32_t index) { return strings()[index]; }
    const std::string& operator[](uint32_t index) const { return strings()[index]; }

    iterator begin() { return strings(); }
    iterator end() { return strings() + size(); }
    const_iterator begin() const { return m_ast->string_tokens.cbegin() + strings_ptr; }
    const_iterator end() const { return m_ast->string_tokens.cbegin() + (strings_ptr + m_size); }
    const_iterator cbegin() const { return m_ast->string_tokens.cbegin() + strings_ptr; }
    const_iterator cend() const { return m_ast->string_tokens.cbegin() + (strings_ptr + m_size); }
    reverse_iterator rbegin() { return m_ast->string_tokens.rend() - (strings_ptr + m_size); }
    reverse_iterator rend() { return m_ast->string_tokens.rend() - strings_ptr; }
    const_reverse_iterator rbegin() const {
        return m_ast->string_tokens.crend() - (strings_ptr + m_size);
    }
    const_reverse_iterator rend() const { return m_ast->string_tokens.crend() - strings_ptr; }
    const_reverse_iterator crbegin() const {
        return m_ast->string_tokens.crend() - (strings_ptr + m_size);
    }
    const_reverse_iterator crend() const { return m_ast->string_tokens.crend() - strings_ptr; }

    NodePtr<Array> pointer() const {
        return lib::detail::NodePtr_privates::Create<NodePtr<Array>>(myindex);
    }

private:
    struct private_tag_t {};

    template <concepts::is_ast_primary TAst>
    static detail::ASTNewNodeInfo reserve_space(TAst& ast, uint32_t size) {
        return detail::AST_privates::emplace_back(ast, 0, size);
    }

    template <std::ranges::sized_range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, std::string>)
    Array(detail::ASTCore& ast, detail::ASTNewNodeInfo reserved_space, Range&& range)
        : m_ast{&ast}, m_size{static_cast<uint32_t>(std::ranges::size(range))} {
        myindex = reserved_space.node_index;
        strings_ptr = reserved_space.strings_index;
        std::ranges::copy(std::forward<Range>(range),
                          ast.string_tokens.begin() + reserved_space.strings_index);
        ast.tree[myindex].info(size());
        ast.tree[myindex].payload_index(strings_ptr);
    }

    template <concepts::is_ast_primary TAst, std::ranges::sized_range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, std::string>)
    Array(TAst& ast, Range&& range, private_tag_t)
        : Array(detail::AST_privates::core(ast), reserve_space(ast, std::ranges::size(range)),
                std::forward<Range>(range)) {}

    struct MovableStrings {
        using container_t = std::vector<std::string>;
        container_t v;

        template <std::ranges::sized_range Range>
        MovableStrings(Range&& range) {
            v.reserve(std::ranges::size(range));
            v.insert(v.end(), std::forward<Range>(range).begin(), std::forward<Range>(range).end());
        }
        template <std::ranges::range Range>
            requires(!std::ranges::sized_range<Range>)
        MovableStrings(Range&& range)
            : v(std::forward<Range>(range).begin(), std::forward<Range>(range).end()) {}

        auto begin() { return std::make_move_iterator(v.begin()); }
        auto end() { return std::make_move_iterator(v.end()); }
        size_t size() const { return v.size(); }
    };

public:
    template <concepts::is_ast_primary TAst, std::ranges::sized_range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, std::string>)
    Array(TAst& ast, Range&& range) : Array(ast, std::forward<Range>(range), private_tag_t{}) {}
    template <concepts::is_ast_primary TAst, std::ranges::range Range>
        requires(std::same_as<std::ranges::range_value_t<Range>, std::string> &&
                 !std::ranges::sized_range<Range>)
    Array(TAst& ast, Range&& range)
        : Array(ast, MovableStrings(std::forward<Range>(range)), private_tag_t{}) {}
    template <concepts::is_ast_primary TAst>
    Array(TAst& ast, std::initializer_list<std::string> lst) : Array(ast, lst, private_tag_t{}) {}
    template <concepts::is_ast_primary TAst>
    Array(TAst& ast, std::initializer_list<std::string_view> lst)
        : Array(ast, MovableStrings(lst), private_tag_t{}) {}
    template <concepts::is_ast_primary TAst>
    Array(TAst& ast, std::initializer_list<const char*> lst)
        : Array(ast, MovableStrings(lst), private_tag_t{}) {}
};

/**************/
/* BNF Labels */
/**************/

namespace detail {

enum class LabelFieldLocation : char { Inline, Extra };
using LabelFieldBytePos = std::pair<LabelFieldLocation, size_t>;

static consteval LabelFieldBytePos label_field_pos_advance(LabelFieldBytePos pos, size_t delta,
                                                           size_t maxinlinepos) {
    pos.second += delta;
    if (pos.first == LabelFieldLocation::Inline && pos.second > maxinlinepos)
        return {LabelFieldLocation::Extra, 0UL};
    return pos;
}

static_assert(sizeof(Double) == 8);
static_assert(sizeof(Integer) == 8);
static_assert(sizeof(Char) == 4);
static_assert(sizeof(Bool) == 1);

template <bool TStoresTag, size_t NPtrs, size_t NStrings, size_t NDoubles, size_t NInts,
          size_t NChars, size_t NBools>
struct LabelLayout {
public:
    using Location = LabelFieldLocation;
    using BytePos = LabelFieldBytePos;

private:
    static constexpr size_t InlineSpaceAssumingNoExtra = sizeof(detail::ASTNodeItem) -
                                                         !!TStoresTag * sizeof(uint32_t) -
                                                         !!NStrings * sizeof(uint32_t);
    static constexpr size_t TotalSpaceTaken = NPtrs * sizeof(uint32_t) + NDoubles * sizeof(Double) +
                                              NInts * sizeof(Integer) + NChars * sizeof(Char) +
                                              (NBools * sizeof(Bool) + 3) / 4 * 4;
    static constexpr size_t InlineSpace =
        InlineSpaceAssumingNoExtra - !!(InlineSpaceAssumingNoExtra < TotalSpaceTaken) * 4;

    using scalars_layout_t =
        std::tuple<std::array<LabelFieldBytePos, NPtrs>, std::array<LabelFieldBytePos, NDoubles>,
                   std::array<LabelFieldBytePos, NInts>, std::array<LabelFieldBytePos, NChars>,
                   std::array<LabelFieldBytePos, NBools>>;
    static consteval std::tuple<scalars_layout_t, size_t, int> make_scalars_layout() {
        scalars_layout_t res;
        size_t inline_pos = sizeof(detail::ASTNodeItem) - InlineSpace;
        size_t iptr = 0;
        size_t idouble = 0;
        size_t iint = 0;
        size_t ichar = 0;
        size_t ibool = 0;
        // Tag (at pos 0) is not needed in the label
        int place_to_store_node_index = TStoresTag ? 0 : -1;
        while (inline_pos < sizeof(detail::ASTNodeItem)) {
            if (iptr < NPtrs) {
                get<0>(res)[iptr++] = {Location::Inline, inline_pos};
                inline_pos += sizeof(uint32_t);
                continue;
            }
            if (inline_pos % 8 == 0) {
                if (iint < NInts) {
                    get<2>(res)[iint++] = {Location::Inline, inline_pos};
                    inline_pos += sizeof(Integer);
                    continue;
                }
                if (idouble < NDoubles) {
                    get<1>(res)[idouble++] = {Location::Inline, inline_pos};
                    inline_pos += sizeof(Double);
                    continue;
                }
            }
            if (ichar < NChars) {
                get<3>(res)[ichar++] = {Location::Inline, inline_pos};
                inline_pos += sizeof(Char);
                continue;
            }
            if (ibool < NBools) {
                size_t boolcount = std::min(4UL, NBools - ibool);
                auto& bool_array = get<4>(res);
                for (size_t i = 0; i < boolcount; i++)
                    bool_array[ibool + i] = {Location::Inline, inline_pos + i};
                ibool += boolcount;
                inline_pos += 4UL;
                continue;
            }
            if (place_to_store_node_index == -1) place_to_store_node_index = inline_pos;
            inline_pos += 4UL;
        }
        size_t extra_pos = 0;
        for (; iint < NInts; iint++) {
            get<2>(res)[iint] = {Location::Extra, extra_pos};
            extra_pos += sizeof(Integer);
        }
        for (; idouble < NDoubles; idouble++) {
            get<1>(res)[idouble] = {Location::Extra, extra_pos};
            extra_pos += sizeof(Double);
        }
        for (; iptr < NPtrs; iptr++) {
            get<0>(res)[iptr] = {Location::Extra, extra_pos};
            extra_pos += sizeof(uint32_t);
        }
        for (; ichar < NChars; ichar++) {
            get<3>(res)[ichar] = {Location::Extra, extra_pos};
            extra_pos += sizeof(Char);
        }
        for (; ibool < NBools; ibool++) {
            get<4>(res)[ibool] = {Location::Extra, extra_pos};
            extra_pos += sizeof(Bool);
        }
        return {res, extra_pos, place_to_store_node_index};
    }
    static constexpr std::tuple<scalars_layout_t, size_t, int> ScalarsResult_ =
        make_scalars_layout();
    static constexpr scalars_layout_t ScalarsLayout = get<0>(ScalarsResult_);

public:
    static constexpr bool StoresTag = TStoresTag;
    static constexpr size_t TagOffset()
        requires StoresTag
    {
        return 0UL;
    }
    static constexpr size_t StringPtrOffset()
        requires(NStrings > 0)
    {
        return 4UL * !!TStoresTag;
    }
    static constexpr size_t StringCount = NStrings;
    static constexpr size_t ExtraWords = extra_words(get<1>(ScalarsResult_));
    static constexpr int PlaceToStoreNodeIndex = get<2>(ScalarsResult_);
    static constexpr size_t ExtraPtrOffset()
        requires(ExtraWords > 0)
    {
        return 4UL * (!!TStoresTag + !!NStrings);
    }
    template <class TScalar>
    static consteval BytePos ScalarPos(size_t index) {
        constexpr int tuple_index = pack_find_v<TScalar, Double, Integer, Char, Bool>;
        static_assert(tuple_index >= 0, "Bad scalar");
        return get<tuple_index + 1>(ScalarsLayout)[index];
    }
    static constexpr BytePos PointerPos(size_t index) { return get<0>(ScalarsLayout)[index]; }
};

template <bool Enabled>
struct ConditionalIndex {
private:
    uint32_t index;

public:
    uint32_t& separately_stored_index() { return index; }
    uint32_t separately_stored_index() const { return index; }
};

template <>
struct ConditionalIndex<false> {
public:
    uint32_t separately_stored_index() const { return -1; }
};

template <bool TStoresTag, size_t NPtrs, size_t NStrings, size_t NDoubles, size_t NInts,
          size_t NChars, size_t NBools>
class Label {
public:
    ASTCore* astcore;

    using layout_t = LabelLayout<TStoresTag, NPtrs, NStrings, NDoubles, NInts, NChars, NBools>;

private:
    ASTNodeItem inline_data{};
    ConditionalIndex<layout_t::PlaceToStoreNodeIndex == -1> cond_index [[no_unique_address]];

    template <class TScalar, size_t Pos>
    TScalar get_inline_scalar() const {
        return load<TScalar>(inline_data.data, Pos);
    }

    uint32_t extras_offset() const {
        return get_inline_scalar<uint32_t, layout_t::ExtraPtrOffset()>();
    }

    uint32_t strings_offset() const {
        return get_inline_scalar<uint32_t, layout_t::StringPtrOffset()>();
    }

    void set_index(uint32_t value) {
        if constexpr (layout_t::PlaceToStoreNodeIndex == -1)
            cond_index.separately_stored_index() = value;
        else
            store(inline_data.data, layout_t::PlaceToStoreNodeIndex, value);
    }

    template <class TScalar, LabelFieldBytePos Pos>
    TScalar get_scalar() const {
        if constexpr (Pos.first == LabelFieldLocation::Inline)
            return get_inline_scalar<TScalar, Pos.second>();
        else
            return astcore->load_extra<TScalar>(extras_offset(), Pos.second);
    }

public:
    Label(ASTCore& ast, const decltype(inline_data)& data, decltype(cond_index) cond_index)
        : astcore{&ast}, inline_data{data}, cond_index{cond_index} {}

    uint32_t index() const {
        if constexpr (layout_t::PlaceToStoreNodeIndex == -1)
            return cond_index.separately_stored_index();
        else
            return get_inline_scalar<uint32_t, layout_t::PlaceToStoreNodeIndex>();
    }

private:
    template <class TScalar, size_t Pos, bool Commit = true>
    void set_inline_scalar(TScalar value) {
        store(inline_data.data, Pos, value);
        if constexpr (Commit) store(astcore->tree[index()].data, Pos, value);
    }

    template <class TScalar, LabelFieldBytePos Pos, bool Commit = true>
    void set_scalar(TScalar value) {
        if constexpr (Pos.first == LabelFieldLocation::Inline)
            set_inline_scalar<TScalar, Pos.second, Commit>(value);
        else
            astcore->store_extra(extras_offset(), Pos.second, value);
    }

public:
    using creation_params_t = pack_to_tuple_t<
        concat_packs_t<repeat_pack_t<NPtrs, uint32_t>, repeat_pack_t<NStrings, std::string>,
                       repeat_pack_t<NDoubles, Double>, repeat_pack_t<NInts, Integer>,
                       repeat_pack_t<NChars, Char>, repeat_pack_t<NBools, Bool>>>;

private:
    void initialize(ASTNewNodeInfo new_node_info, uint32_t tag_if_needed, creation_params_t&& vals);

public:
    ASTRef<> ast() const { return ASTRef<>(*astcore); }

    template <size_t Index>
    std::string& string() const
        requires(NStrings > 0)
    {
        return astcore->string_tokens[strings_offset() + Index];
    }

    template <size_t Index>
    uint32_t pointer() const {
        return get_scalar<uint32_t, layout_t::PointerPos(Index)>();
    }
    template <size_t Index, bool Commit = true>
    void pointer(uint32_t value) {
        set_scalar<uint32_t, layout_t::PointerPos(Index), Commit>(value);
    }
    template <class TScalar, size_t Index>
    TScalar get_scalar_token() const {
        return get_scalar<TScalar, layout_t::template ScalarPos<TScalar>(Index)>();
    }
    template <class TScalar, size_t Index, bool Commit = true>
    void set_scalar_token(TScalar value) {
        set_scalar<TScalar, layout_t::template ScalarPos<TScalar>(Index), Commit>(value);
    }

    Label(ASTCore& ast, uint32_t index) : astcore{&ast}, inline_data{ast.tree[index]} {
        set_index(index);
    }
    static ASTNewNodeInfo reserve_space(concepts::is_ast_primary auto& ast) {
        return AST_privates::emplace_back(ast, layout_t::ExtraWords, NStrings);
    }
    Label(concepts::is_ast_primary auto& ast, uint32_t tag_if_needed, creation_params_t&& vals)
        : astcore{&AST_privates::core(ast)} {
        initialize(reserve_space(ast), tag_if_needed, std::move(vals));
    }
    Label(ASTCore& ast, ASTNewNodeInfo reserved_space, uint32_t tag_if_needed,
          creation_params_t&& vals)
        : astcore{&ast} {
        initialize(reserved_space, tag_if_needed, std::move(vals));
    }
};

// to instantiate elsewhere
template <bool TStoresTag, size_t NPtrs, size_t NStrings, size_t NDoubles, size_t NInts,
          size_t NChars, size_t NBools>
void Label<TStoresTag, NPtrs, NStrings, NDoubles, NInts, NChars, NBools>::initialize(
    ASTNewNodeInfo new_node_info, uint32_t tag_if_needed, creation_params_t&& vals) {
    if constexpr (TStoresTag)
        set_inline_scalar<uint32_t, layout_t::TagOffset(), false>(tag_if_needed);
    if constexpr (layout_t::ExtraWords)
        set_inline_scalar<uint32_t, layout_t::ExtraPtrOffset(), false>(new_node_info.extras_index);
    if constexpr (NStrings)
        set_inline_scalar<uint32_t, layout_t::StringPtrOffset(), false>(
            new_node_info.strings_index);
    {
        [&]<size_t... Indices>(std::index_sequence<Indices...>) {
            (pointer<Indices, false>(std::get<Indices>(vals)), ...);
        }(std::make_index_sequence<NPtrs>());
    }
    static constexpr size_t StringsStart = NPtrs;
    {
        std::string* mystrings = astcore->string_tokens.data() + new_node_info.strings_index;
        [&]<size_t... Indices>(std::index_sequence<Indices...>) {
            ((mystrings[Indices] = std::move(std::get<StringsStart + Indices>(vals))), ...);
        }(std::make_index_sequence<NStrings>());
    }
    static constexpr size_t ScalarsStart = StringsStart + NStrings;
    static constexpr size_t ScalarKindStarts[] = {
        ScalarsStart,
        ScalarsStart + NDoubles,
        ScalarsStart + NDoubles + NInts,
        ScalarsStart + NDoubles + NInts + NChars,
    };
    [&]<size_t... TokenIndices>(std::index_sequence<TokenIndices...>) {
        (
            [&]() {
                static constexpr size_t AbsIndex = ScalarsStart + TokenIndices;
                auto value = std::get<AbsIndex>(vals);
                static constexpr size_t KindAbsStart = []() consteval {
                    for (size_t i = std::size(ScalarKindStarts); i; --i) {
                        if (ScalarKindStarts[i - 1] <= AbsIndex) return ScalarKindStarts[i - 1];
                    }
                    return 0UL;
                }();
                set_scalar_token<decltype(value), AbsIndex - KindAbsStart, false>(value);
            }(),
            ...);
    }(std::make_index_sequence<NDoubles + NInts + NChars + NBools>());
    astcore->tree[new_node_info.node_index] = inline_data;
    set_index(new_node_info.node_index);
}

template <concepts::is_label TLabel>
struct label_pointer_fields;

template <concepts::is_label TLabel>
using label_pointer_fields_t = label_pointer_fields<TLabel>::type;

template <concepts::is_label TLabel>
struct label_tuple_size;

}  // namespace detail

/*****************************/
/* Subtree cloning functions */
/*****************************/

namespace detail {
namespace {
template <bool TMove, concepts::is_node_ptr TPtr>
[[maybe_unused]] inline void copy_annots_for_node(concepts::is_ast auto& source_ast,
                                                  concepts::is_ast auto& dest_ast, TPtr source_ptr,
                                                  TPtr dest_ptr) {
    [&]<class... SourceTypes, class... DestTypes>(const AST<SourceTypes...>&,
                                                  const AST<DestTypes...>&) {
        (
            [&] {
                if constexpr (pack_find_v<DestTypes, SourceTypes...> != -1) {
                    dest_ast.template annotation<DestTypes>(dest_ptr) =
                        static_cast<std::conditional_t<TMove, DestTypes&&, DestTypes&>>(
                            source_ast.template annotation<DestTypes>(source_ptr));
                }
            }(),
            ...);
    }(source_ast, dest_ast);
}
}  // namespace
}  // namespace detail

enum class DFSOrder { PreOrder, PostOrder };

// to instantiate elsewhere
template <DFSOrder TOrder = DFSOrder::PreOrder, bool TMove = false, concepts::is_ast TSourceAst,
          concepts::is_ast_primary TDestAst, concepts::is_node_ptr TPtr>
TPtr deep_copy(TSourceAst& source_ast, TDestAst& dest_ast, TPtr ptr) {
    auto rec_copy = [&](auto&& obj) -> auto {  // return by value
        if constexpr (concepts::is_node_ptr<std::remove_cvref_t<decltype(obj)>>)
            return deep_copy<TOrder, TMove>(source_ast, dest_ast, obj);
        else
            return std::forward<decltype(obj)>(obj);
    };
    auto& dest_ast_core = detail::AST_privates::core(dest_ast);
    TPtr res = [&] {
        if constexpr (concepts::is_variant_ptr<TPtr>) {
            return source_ast.visit(ptr)([&](auto obj) {
                using obj_t = decltype(obj);
                static constexpr size_t argcount = std::tuple_size_v<obj_t>;
                return [&]<size_t... Indices>(std::index_sequence<Indices...>) {
                    detail::ASTNewNodeInfo reserved_space{};
                    if constexpr (TOrder == DFSOrder::PreOrder)
                        reserved_space =
                            detail::AnyAstNode_privates::reserve_space<obj_t>(dest_ast);
                    // copies_or_refs is evaluated in the correct order
                    // Makes copies of strings if TMove = false and moves them otherwise.
                    std::tuple<std::remove_cvref_t<std::tuple_element_t<Indices, obj_t>>...>
                        copies_or_refs{rec_copy(std::move(obj.template get<Indices, TMove>()))...};
                    if constexpr (TOrder == DFSOrder::PreOrder)
                        return detail::AnyAstNode_privates::create_label<obj_t>(
                                   dest_ast_core, reserved_space,
                                   std::move(std::get<Indices>(copies_or_refs))...)
                            .pointer();
                    else
                        return obj_t(dest_ast, std::move(std::get<Indices>(copies_or_refs))...)
                            .pointer();
                }(std::make_index_sequence<argcount>());
            });
        } else {  // array
            auto arr = source_ast.get(ptr);
            using array_t = decltype(arr);
            auto&& optionally_movable_arr = [](auto& obj) -> decltype(auto) {
                if constexpr (TMove &&
                              std::is_same_v<traits::ast_array_value_t<array_t>, std::string>)
                    return std::ranges::subrange(std::make_move_iterator(obj.begin()),
                                                 std::make_move_iterator(obj.end()));
                else
                    return static_cast<const array_t&>(obj);
            }(arr);
            if constexpr (TOrder == DFSOrder::PreOrder) {
                auto reserved_space =
                    detail::AnyAstNode_privates::reserve_space<array_t>(dest_ast, arr.size());
                return detail::AnyAstNode_privates::create_array<array_t>(
                           dest_ast_core, reserved_space,
                           optionally_movable_arr | std::views::transform(rec_copy))
                    .pointer();
            } else
                return array_t(dest_ast, optionally_movable_arr | std::views::transform(rec_copy))
                    .pointer();
        }
    }();
    detail::copy_annots_for_node<TMove>(source_ast, dest_ast, ptr, res);
    return res;
}

// to instantiate elsewhere
template <bool TMove = false, concepts::is_ast TAst, concepts::is_node_ptr TPtr>
TPtr shallow_copy(TAst& ast, TPtr ptr) {
    TPtr res = [&] {
        if constexpr (concepts::is_variant_ptr<TPtr>) {
            return ast.visit(ptr)([&](auto obj) {
                using obj_t = decltype(obj);
                static constexpr size_t argcount = std::tuple_size_v<obj_t>;
                [&]<size_t... Indices>(std::index_sequence<Indices...>) {
                    return obj_t(ast, std::move(obj.template get<Indices, TMove>())...).pointer();
                }(std::make_index_sequence<argcount>());
            });
        } else {  // array
            auto arr = ast.get(ptr);
            using array_t = decltype(arr);
            auto make_optionally_movable = [](auto& obj) -> decltype(auto) {
                if constexpr (TMove &&
                              std::is_same_v<traits::ast_array_value_t<array_t>, std::string>)
                    return std::ranges::subrange(std::make_move_iterator(obj.begin()),
                                                 std::make_move_iterator(obj.end()));
                else
                    return static_cast<const array_t>(obj);
            };
            return array_t(ast, make_optionally_movable(arr)).pointer();
        }
    }();
    detail::copy_annots_for_node<TMove>(ast, ast, ptr, res);
    return res;
}

/**************************/
/* AST method definitions */
/**************************/

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <class TAnnot, concepts::is_node_ptr TPtr>
    requires(std::same_as<TAnnot, TAnnotations> || ...)
inline TAnnot& AST<TAnnotations...>::annotation(TPtr ptr)
    requires(sizeof...(TAnnotations) > 0)
{
    return std::get<std::pmr::vector<TAnnot>>(annots)[detail::NodePtr_privates::Index(ptr)];
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <class TAnnot, concepts::is_node_ptr TPtr>
    requires(std::same_as<TAnnot, TAnnotations> || ...)
inline const TAnnot& AST<TAnnotations...>::annotation(TPtr ptr) const
    requires(sizeof...(TAnnotations) > 0)
{
    return std::get<std::pmr::vector<TAnnot>>(annots)[detail::NodePtr_privates::Index(ptr)];
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_label TLabel, concepts::is_label... TLs>
    requires(concepts::detail::same_as_any_of<TLabel, TLs...> && sizeof...(TLs) > 1)
inline TLabel AST<TAnnotations...>::unchecked_get(NodePtr<TLs...> ptr) {
    return detail::AnyAstNode_privates::create_label<TLabel>(core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_label TLabel, concepts::is_label... TLs>
    requires(concepts::detail::same_as_any_of<TLabel, TLs...>)
inline std::optional<TLabel> AST<TAnnotations...>::checked_get(NodePtr<TLs...> ptr) {
    if constexpr (sizeof...(TLs) == 1)
        return get(ptr);
    else {
        uint32_t index = detail::NodePtr_privates::Index(ptr);
        static constexpr int NeedTag = detail::pack_find_v<TLabel, TLs...>;
        if (NeedTag != -1 && (int)core.tree[index].info() == NeedTag)
            return {detail::AnyAstNode_privates::create_label<TLabel>(core, index)};
        else
            return {};
    }
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_label TLabel>
inline TLabel AST<TAnnotations...>::get(NodePtr<TLabel> ptr) {
    return detail::AnyAstNode_privates::create_label<TLabel>(core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_array TArray>
inline TArray AST<TAnnotations...>::get(NodePtr<TArray> ptr) {
    return detail::AnyAstNode_privates::create_array<TArray>(core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_node_ptr TPtr>
inline std::pair<AST<TAnnotations...>, TPtr> AST<TAnnotations...>::preorder(TPtr root) & {
    AST res_ast;
    res_ast.reserve_at_least(core.tree.size());
    res_ast.extras_reserve_at_least(core.extra.size());
    res_ast.strings_reserve_at_least(core.string_tokens.size());
    auto res_ptr = deep_copy<DFSOrder::PreOrder, false>(*this, res_ast, root);
    return {std::move(res_ast), res_ptr};
}

template <concepts::detail::default_constructible... TAnnotations>
    requires(detail::pairwise_different_v<TAnnotations...>)
template <concepts::is_node_ptr TPtr>
inline std::pair<AST<TAnnotations...>, TPtr> AST<TAnnotations...>::preorder(TPtr root) && {
    AST res_ast;
    res_ast.reserve_at_least(core.tree.size());
    res_ast.extras_reserve_at_least(core.extra.size());
    res_ast.strings_reserve_at_least(core.string_tokens.size());
    auto res_ptr = deep_copy<DFSOrder::PreOrder, true>(*this, res_ast, root);
    return {std::move(res_ast), res_ptr};
}

/*****************************/
/* ASTRef method definitions */
/*****************************/

template <class... TAnnotations>
template <class TAnnot, concepts::is_node_ptr TPtr>
    requires(std::same_as<TAnnot, TAnnotations> || ...)
inline TAnnot& ASTRef<TAnnotations...>::annotation(TPtr ptr) const
    requires(sizeof...(TAnnotations) > 0)
{
    return (*std::get<std::pmr::vector<TAnnot>*>(annots))[detail::NodePtr_privates::Index(ptr)];
}

template <class... TAnnotations>
template <concepts::is_label TLabel, concepts::is_label... TLs>
    requires(concepts::detail::same_as_any_of<TLabel, TLs...> && sizeof...(TLs) > 1)
inline TLabel ASTRef<TAnnotations...>::unchecked_get(NodePtr<TLs...> ptr) const {
    return detail::AnyAstNode_privates::create_label<TLabel>(*core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <class... TAnnotations>
template <concepts::is_label TLabel, concepts::is_label... TLs>
    requires(concepts::detail::same_as_any_of<TLabel, TLs...>)
inline std::optional<TLabel> ASTRef<TAnnotations...>::checked_get(NodePtr<TLs...> ptr) const {
    if constexpr (sizeof...(TLs) == 1)
        return get(ptr);
    else {
        uint32_t index = detail::NodePtr_privates::Index(ptr);
        static constexpr int NeedTag = detail::pack_find_v<TLabel, TLs...>;
        if (NeedTag != -1 && (int)(core->tree)[index].info() == NeedTag)
            return {detail::AnyAstNode_privates::create_label<TLabel>(*core, index)};
        else
            return {};
    }
}

template <class... TAnnotations>
template <concepts::is_label TLabel>
inline TLabel ASTRef<TAnnotations...>::get(NodePtr<TLabel> ptr) const {
    return detail::AnyAstNode_privates::create_label<TLabel>(*core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <class... TAnnotations>
template <concepts::is_array TArray>
inline TArray ASTRef<TAnnotations...>::get(NodePtr<TArray> ptr) const {
    return detail::AnyAstNode_privates::create_array<TArray>(*core,
                                                             detail::NodePtr_privates::Index(ptr));
}

template <class... TAnnotations>
template <bool Move, concepts::is_node_ptr TPtr>
inline std::pair<AST<TAnnotations...>, TPtr> ASTRef<TAnnotations...>::preorder(TPtr root) const {
    AST res_ast;
    auto res_ptr = deep_copy<DFSOrder::PreOrder, Move>(*this, res_ast, root);
    return {std::move(res_ast), res_ptr};
}

/**************/
/* Functional */
/**************/

namespace func {

template <class T>
constexpr inline std::type_identity<T> type;

template <concepts::is_ast_primary TAst, class... Annotations>
    requires(concepts::ast_annotated_by<TAst, Annotations...> &&
             detail::pairwise_different_v<Annotations...>)
class Construct {
    TAst* m_ast;
    std::tuple<Annotations...> m_annot;

public:
    explicit Construct(TAst& ast, Annotations... annot_values)
        : m_ast(&ast), m_annot{std::move(annot_values)...} {}

    template <concepts::is_node TNode, class... Args>
    auto operator()(std::type_identity<TNode>, Args&&... args) const {
        auto ptr = TNode(*m_ast, std::forward<Args>(args)...).pointer();
        [&]<size_t... I>(std::index_sequence<I...>) {
            ([&]() { m_ast->template annotation<Annotations>(ptr) = std::get<I>(m_annot); }(), ...);
        }(std::make_index_sequence<sizeof...(Annotations)>());
        return ptr;
    }

    template <concepts::detail::same_as_any_of<Annotations...> Annot>
    Annot& annotation() { return std::get<Annot>(m_annot); }
    template <concepts::detail::same_as_any_of<Annotations...> Annot>
    const Annot& annotation() const { return std::get<Annot>(m_annot); }
};

template <concepts::is_ast_primary TAst, class... Annotations>
    requires(concepts::ast_annotated_by<TAst, Annotations...> &&
             detail::pairwise_different_v<Annotations...>)
class ConstructAndAnnotate {
    TAst* m_ast;

public:
    explicit ConstructAndAnnotate(TAst& ast) : m_ast(&ast) {}

    template <concepts::is_node TNode, class... Args>
    auto operator()(std::type_identity<TNode>, Annotations... annot_values, Args&&... args) const {
        // Take annotations by value before node creation can reallocate their vectors.
        auto ptr = TNode(*m_ast, std::forward<Args>(args)...).pointer();
        ((m_ast->template annotation<Annotations>(ptr) = std::move(annot_values)), ...);
        return ptr;
    }
};

template <class... Annotations>
ConstructAndAnnotate(AST<Annotations...>&)
    -> ConstructAndAnnotate<AST<Annotations...>, Annotations...>;

template <concepts::is_ast_primary TAst, DFSOrder TOrder = DFSOrder::PreOrder, bool TMove = false>
class Clone {
    TAst* m_ast;

public:
    explicit Clone(TAst& ast) : m_ast(&ast) {}

    auto operator()(concepts::is_node_ptr auto ptr) const -> decltype(ptr) {
        return deep_copy<TOrder, TMove>(*m_ast, *m_ast, ptr);
    }
    auto operator()(const concepts::is_token auto& token) const
        -> std::remove_cvref_t<decltype(token)> {
        return token;
    }
};

}  // namespace func

}  // namespace lib

}  // namespace ast

namespace std {

template <ast::lib::concepts::is_label TLabel>
struct tuple_size<TLabel>
    : public integral_constant<size_t, ast::lib::detail::label_tuple_size<TLabel>::value> {};
template <size_t I, ast::lib::concepts::is_label TLabel>
struct tuple_element<I, TLabel> {
    using type = decltype(std::declval<TLabel>().template get<I>());
};

}  // namespace std
