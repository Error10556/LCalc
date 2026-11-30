#pragma once
#include <algorithm>
#include <compare>
#include <concepts>

namespace ast::lib {

namespace locations {

// operator+ on *Diff, *Range, Dynamic*Annotation: NOT commutative; associative

struct TextLocationDiff;
using TextLocation = TextLocationDiff;

struct TextLocationDiff {
    unsigned int n_newlines{};
    unsigned int n_last_line_columns{};
    TextLocationDiff& operator+=(TextLocationDiff other) {
        if (other.n_newlines) {
            n_newlines += other.n_newlines;
            n_last_line_columns = other.n_last_line_columns;
        } else
            n_last_line_columns += other.n_last_line_columns;
        return *this;
    }
    TextLocationDiff operator+(TextLocationDiff other) const {
        return TextLocationDiff(*this) += other;
    }
    static TextLocationDiff Difference(TextLocation begin, TextLocation end) {
        if (begin.n_newlines > end.n_newlines) [[unlikely]]
            return {};
        if (begin.n_newlines < end.n_newlines)
            return {end.n_newlines - begin.n_newlines, end.n_last_line_columns};
        if (begin.n_last_line_columns > end.n_last_line_columns) [[unlikely]]
            return {};
        return {0U, end.n_last_line_columns - begin.n_last_line_columns};
    }
    std::strong_ordering operator<=>(const TextLocationDiff& other) const = default;
    bool operator==(const TextLocationDiff& other) const = default;
    bool operator!=(const TextLocationDiff& other) const = default;
    void add_newline() {
        ++n_newlines;
        n_last_line_columns = 0;
    }
    void add_column() { ++n_last_line_columns; }
};

/*
static_assert((TextLocation{0, 0} <=> TextLocation{0, 0}) == 0);
static_assert((TextLocation{0, 1} <=> TextLocation{0, 0}) > 0);
static_assert((TextLocation{1, 0} <=> TextLocation{0, 0}) > 0);
static_assert((TextLocation{1, 1} <=> TextLocation{0, 0}) > 0);
static_assert((TextLocation{0, 0} <=> TextLocation{0, 1}) < 0);
static_assert((TextLocation{0, 1} <=> TextLocation{0, 1}) == 0);
static_assert((TextLocation{1, 0} <=> TextLocation{0, 1}) > 0);
static_assert((TextLocation{1, 1} <=> TextLocation{0, 1}) > 0);
static_assert((TextLocation{0, 0} <=> TextLocation{1, 0}) < 0);
static_assert((TextLocation{0, 1} <=> TextLocation{1, 0}) < 0);
static_assert((TextLocation{1, 0} <=> TextLocation{1, 0}) == 0);
static_assert((TextLocation{1, 1} <=> TextLocation{1, 0}) > 0);
static_assert((TextLocation{0, 0} <=> TextLocation{1, 1}) < 0);
static_assert((TextLocation{0, 1} <=> TextLocation{1, 1}) < 0);
static_assert((TextLocation{1, 0} <=> TextLocation{1, 1}) < 0);
static_assert((TextLocation{1, 1} <=> TextLocation{1, 1}) == 0);
*/

using ByteLocationDiff = unsigned long;
using ByteLocation = ByteLocationDiff;

struct CombinedLocationDiff;
using CombinedLocation = CombinedLocationDiff;

struct CombinedLocationDiff {
    TextLocationDiff text;
    ByteLocationDiff byte{};
    CombinedLocationDiff& operator+=(const CombinedLocationDiff& other) {
        text += other.text;
        byte += other.byte;
        return *this;
    }
    CombinedLocationDiff operator+(const CombinedLocationDiff& other) const {
        return CombinedLocationDiff(*this) += other;
    }
    static CombinedLocationDiff Difference(const CombinedLocation& begin,
                                           const CombinedLocation& end) {
        return {TextLocationDiff::Difference(begin.text, end.text), end.byte - begin.byte};
    }
    constexpr bool operator<(const CombinedLocationDiff& other) const {
        return text < other.text && byte < other.byte;
    }
    constexpr std::partial_ordering operator<=>(const CombinedLocationDiff& other) const {
        if (*this == other) return std::partial_ordering::equivalent;
        if (*this < other) return std::partial_ordering::less;
        if (other < *this) return std::partial_ordering::greater;
        return std::partial_ordering::unordered;
    }
    constexpr bool operator==(const CombinedLocationDiff& other) const {
        return text == other.text && byte == other.byte;
    }
    constexpr bool operator!=(const CombinedLocationDiff& other) const {
        return text != other.text || byte != other.byte;
    }
};

struct TextRange {
    TextLocation start;
    TextLocation end;
    TextRange& operator+=(const TextRange& other) {
        end = std::max(end, other.end);
        return *this;
    }
    TextRange operator+(const TextRange& other) const { return TextRange(*this) += other; }
    constexpr bool operator<(const TextRange& other) const {
        return start <= other.start && end <= other.end && *this != other;
    }
    bool operator==(const TextRange& other) const = default;
    bool operator!=(const TextRange& other) const = default;
    constexpr std::partial_ordering operator<=>(const TextRange& other) const {
        if (*this == other) return std::partial_ordering::equivalent;
        if (*this < other) return std::partial_ordering::less;
        if (other < *this) return std::partial_ordering::greater;
        return std::partial_ordering::unordered;
    }
    bool Intersects(const TextRange& other) const {
        return !(end <= other.start || other.end <= start);
    }
    TextRange Intersection(const TextRange& other) const {
        return {std::max(start, other.start), std::min(end, other.end)};
    }
    bool Contains(const TextRange& other) const { return start <= other.start && other.end <= end; }
    TextRange Union(const TextRange& other) const {
        return {std::min(start, other.start), std::max(end, other.end)};
    }
};

struct ByteRange {
    ByteLocation start{};
    ByteLocation end{};
    ByteRange& operator+=(const ByteRange& other) {
        end = std::max(end, other.end);
        return *this;
    }
    ByteRange operator+(const ByteRange& other) const { return ByteRange(*this) += other; }
    bool operator==(const ByteRange& other) const = default;
    bool operator!=(const ByteRange& other) const = default;
    constexpr bool operator<(const ByteRange& other) const {
        return start <= other.start && end <= other.end && *this != other;
    }
    constexpr std::partial_ordering operator<=>(const ByteRange& other) const {
        if (*this == other) return std::partial_ordering::equivalent;
        if (*this < other) return std::partial_ordering::less;
        if (other < *this) return std::partial_ordering::greater;
        return std::partial_ordering::unordered;
    }
    bool Intersects(const ByteRange& other) const {
        return !(end <= other.start || other.end <= start);
    }
    ByteRange Intersection(const ByteRange& other) const {
        return {std::max(start, other.start), std::min(end, other.end)};
    }
    bool Contains(const ByteRange& other) const { return start <= other.start && other.end <= end; }
    ByteRange Union(const ByteRange& other) const {
        return {std::min(start, other.start), std::max(end, other.end)};
    }
};

struct CombinedRange {
    TextRange text;
    ByteRange byte;
    CombinedRange& operator+=(const CombinedRange& other) {
        text += other.text;
        byte += other.byte;
        return *this;
    }
    CombinedRange operator+(const CombinedRange& other) const {
        return CombinedRange(*this) += other;
    }
    bool operator==(const CombinedRange& other) const = default;
    bool operator!=(const CombinedRange& other) const = default;
    constexpr bool operator<(const CombinedRange& other) const {
        return text < other.text && byte < other.byte;
    }
    constexpr std::partial_ordering operator<=>(const CombinedRange& other) const {
        if (*this == other) return std::partial_ordering::equivalent;
        if (*this < other) return std::partial_ordering::less;
        if (other < *this) return std::partial_ordering::greater;
        return std::partial_ordering::unordered;
    }
    bool Intersects(const CombinedRange& other) const {
        return text.Intersects(other.text) && byte.Intersects(other.byte);
    }
    CombinedRange Intersection(const CombinedRange& other) const {
        return {text.Intersection(other.text), byte.Intersection(other.byte)};
    }
    bool Contains(const CombinedRange& other) const {
        return text.Contains(other.text) && byte.Contains(other.byte);
    }
    CombinedRange Union(const CombinedRange& other) const {
        return {text.Union(other.text), byte.Union(other.byte)};
    }
    CombinedLocation Start() const {
        return {text.start, byte.start};
    }
    CombinedLocation End() const {
        return {text.end, byte.end};
    }
};

struct DynamicTextRangeAnnotation {
    TextLocationDiff preWhitespace;
    TextLocationDiff total;
    DynamicTextRangeAnnotation& operator+=(const DynamicTextRangeAnnotation& other) {
        total += other.total;
        return *this;
    }
    DynamicTextRangeAnnotation operator+(const DynamicTextRangeAnnotation& other) const {
        return DynamicTextRangeAnnotation(*this) += other;
    }
    TextRange Bake(TextLocation whitespaceStart) const {
        return {whitespaceStart + preWhitespace, whitespaceStart + total};
    }
};

struct DynamicByteRangeAnnotation {
    ByteLocationDiff preWhitespace;
    ByteLocationDiff total;
    DynamicByteRangeAnnotation& operator+=(const DynamicByteRangeAnnotation& other) {
        total += other.total;
        return *this;
    }
    DynamicByteRangeAnnotation operator+(const DynamicByteRangeAnnotation& other) const {
        return DynamicByteRangeAnnotation(*this) += other;
    }
    ByteRange Bake(ByteLocation whitespaceStart) const {
        return {whitespaceStart + preWhitespace, whitespaceStart + total};
    }
};

}  // namespace locations

namespace traits {

enum class LocationStructCompleteness {
    Start,
    Range,
    None,
};

enum class LocationStructMedium {
    Text,
    Byte,
    Combined,
    None,
};

template <class T>
struct location_struct_traits {
    static constexpr bool is_location_struct = false;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::None;
    static constexpr LocationStructMedium medium = LocationStructMedium::None;
};

template <>
struct location_struct_traits<locations::TextLocation> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Start;
    static constexpr LocationStructMedium medium = LocationStructMedium::Text;
};

template <>
struct location_struct_traits<locations::ByteLocation> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Start;
    static constexpr LocationStructMedium medium = LocationStructMedium::Byte;
};

template <>
struct location_struct_traits<locations::CombinedLocation> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Start;
    static constexpr LocationStructMedium medium = LocationStructMedium::Combined;
};

template <>
struct location_struct_traits<locations::TextRange> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Range;
    static constexpr LocationStructMedium medium = LocationStructMedium::Text;
};

template <>
struct location_struct_traits<locations::ByteRange> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Range;
    static constexpr LocationStructMedium medium = LocationStructMedium::Byte;
};

template <>
struct location_struct_traits<locations::CombinedRange> {
    static constexpr bool is_location_struct = true;
    static constexpr LocationStructCompleteness completeness = LocationStructCompleteness::Range;
    static constexpr LocationStructMedium medium = LocationStructMedium::Combined;
};

template <LocationStructCompleteness, LocationStructMedium>
struct location_struct_with;

template <>
struct location_struct_with<LocationStructCompleteness::Start, LocationStructMedium::Text> {
    using type = locations::TextLocation;
};

template <>
struct location_struct_with<LocationStructCompleteness::Start, LocationStructMedium::Byte> {
    using type = locations::ByteLocation;
};

template <>
struct location_struct_with<LocationStructCompleteness::Start, LocationStructMedium::Combined> {
    using type = locations::CombinedLocation;
};

template <>
struct location_struct_with<LocationStructCompleteness::Range, LocationStructMedium::Text> {
    using type = locations::TextRange;
};

template <>
struct location_struct_with<LocationStructCompleteness::Range, LocationStructMedium::Byte> {
    using type = locations::ByteRange;
};

template <>
struct location_struct_with<LocationStructCompleteness::Range, LocationStructMedium::Combined> {
    using type = locations::CombinedRange;
};

namespace {

template <class T>
constexpr LocationStructMedium location_medium_of_v = location_struct_traits<T>::medium;

template <class T>
constexpr LocationStructCompleteness location_completeness_of_v =
    location_struct_traits<T>::completeness;

}  // namespace

}  // namespace traits

namespace concepts {

template <class T>
concept is_location_struct = traits::location_struct_traits<T>::is_location_struct;

}  // namespace concepts

namespace locations {

namespace {

template <concepts::is_location_struct TInto, concepts::is_location_struct TFrom>
constexpr inline TInto location_cast(const TFrom& loc) {
    const auto& decombined = [&loc] {
        if constexpr (traits::location_medium_of_v<TFrom> == traits::location_medium_of_v<TInto>)
            return loc;
        else {
            static_assert(
                traits::location_medium_of_v<TFrom> == traits::LocationStructMedium::Combined,
                "Cannot location_cast into a different medium");
            if constexpr (traits::location_medium_of_v<TInto> == traits::LocationStructMedium::Text)
                return loc.text;
            else
                return loc.byte;
        }
    }();
    if constexpr (traits::location_completeness_of_v<TFrom> ==
                  traits::location_completeness_of_v<TInto>)
        return decombined;
    else {
        static_assert(
            traits::location_completeness_of_v<TFrom> == traits::LocationStructCompleteness::Range,
            "Cannot location_cast from a position into a range");
        if constexpr (traits::location_medium_of_v<TInto> == traits::LocationStructMedium::Combined)
            return {decombined.text.start, decombined.byte.start};
        else
            return decombined.start;
    }
}

/*
static_assert(location_cast<TextLocation, TextLocation>({1, 2}) == TextLocation{1, 2});
static_assert(location_cast<TextLocation, CombinedLocation>({{1, 2}, 3}) == TextLocation{1, 2});
static_assert(location_cast<TextLocation, TextRange>({{1, 2}, {3, 4}}) == TextLocation{1, 2});
static_assert(location_cast<TextLocation, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              TextLocation{1, 2});

static_assert(location_cast<ByteLocation, ByteLocation>(1) == ByteLocation{1});
static_assert(location_cast<ByteLocation, CombinedLocation>({{1, 2}, 3}) == ByteLocation{3});
static_assert(location_cast<ByteLocation, ByteRange>({1, 2}) == ByteLocation{1});
static_assert(location_cast<ByteLocation, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              ByteLocation{5});

static_assert(location_cast<CombinedLocation, CombinedLocation>({{1, 2}, 3}) ==
              CombinedLocation{{1, 2}, 3});
static_assert(location_cast<CombinedLocation, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              CombinedLocation{{1, 2}, 5});

static_assert(location_cast<TextRange, TextRange>({{1, 2}, {3, 4}}) == TextRange{{1, 2}, {3, 4}});
static_assert(location_cast<TextRange, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              TextRange{{1, 2}, {3, 4}});

static_assert(location_cast<ByteRange, ByteRange>({1, 2}) == ByteRange{1, 2});
static_assert(location_cast<ByteRange, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              ByteRange{5, 6});

static_assert(location_cast<CombinedRange, CombinedRange>({{{1, 2}, {3, 4}}, {5, 6}}) ==
              CombinedRange{{{1, 2}, {3, 4}}, {5, 6}});
*/

}  // namespace

}  // namespace locations

}  // namespace ast::lib
