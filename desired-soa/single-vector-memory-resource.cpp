#include "astlib.hpp"

#include <memory>

namespace ast::lib::pmr {

SingleVectorMemoryResource::SingleVectorMemoryResource(void* buffer, std::size_t size,
                                               std::pmr::memory_resource* upstream) noexcept
    : m_buffer(static_cast<std::byte*>(buffer)),
      m_size(size),
      m_upstream(upstream),
      m_back_begin(size) {}

void* SingleVectorMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    // Give even a zero-byte allocation a distinct address.
    const auto length = bytes == 0 ? 1 : bytes;
    if (void* p = try_alloc_front(length, alignment)) {
        return p;
    }
    if (void* p = try_alloc_back(length, alignment)) {
        return p;
    }
    return m_upstream->allocate(bytes, alignment);
}

void* SingleVectorMemoryResource::try_alloc_front(std::size_t length, std::size_t alignment) noexcept {
    if (m_front || length > m_back_begin) {
        return nullptr;
    }
    auto space = m_back_begin;
    void* p = m_buffer;
    if (!std::align(alignment, length, p, space)) {
        return nullptr;
    }
    m_front_end = m_back_begin - space + length;
    m_front = p;
    return m_front;
}

void* SingleVectorMemoryResource::try_alloc_back(std::size_t length, std::size_t alignment) noexcept {
    auto space = m_size - m_front_end;
    if (m_back || length > space) {
        return nullptr;
    }
    void* p = m_buffer + m_front_end;
    if (!std::align(alignment, length, p, space)) {
        return nullptr;
    }
    // Advance from the first aligned address to the last one that fits.
    const auto slack = space - length;
    m_back_begin = m_size - length - slack % alignment;
    m_back = m_buffer + m_back_begin;
    return m_back;
}

void SingleVectorMemoryResource::do_deallocate(void* p, std::size_t bytes,
                                           std::size_t alignment) noexcept {
    if (p == m_front) {
        m_front = nullptr;
        m_front_end = 0;
    } else if (p == m_back) {
        m_back = nullptr;
        m_back_begin = m_size;
    } else {
        m_upstream->deallocate(p, bytes, alignment);
    }
}

bool SingleVectorMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

}  // namespace ast::lib::pmr
