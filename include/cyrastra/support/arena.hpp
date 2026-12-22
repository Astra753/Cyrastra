#pragma once

#include <cstddef>
#include <memory_resource>
#include <stdexcept>
#include <new>
#include <type_traits>
#include <utility>

namespace cyrastra::support {

// Compilation-lifetime storage for objects that do not require individual destruction.
// The current contract deliberately accepts only trivially destructible types.
// Every pointer is invalidated by reset() or Arena destruction.
class Arena final {
public:
    explicit Arena(std::size_t initial_size = 4096)
        : resource_(initial_size) {}

    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;
    Arena(Arena&&) = delete;
    Arena& operator=(Arena&&) = delete;

    template <typename T, typename... Args>
    [[nodiscard]] T* create(Args&&... args) {
        static_assert(std::is_trivially_destructible_v<T>,
                      "Arena::create requires a trivially destructible type");
        void* storage = resource_.allocate(sizeof(T), alignof(T));
        return ::new (storage) T(std::forward<Args>(args)...);
    }

    [[nodiscard]] void* allocate_bytes(std::size_t size, std::size_t alignment) {
        if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
            throw std::invalid_argument("Arena allocation alignment must be a nonzero power of two");
        }
        return resource_.allocate(size, alignment);
    }

    void reset() noexcept {
        resource_.release();
    }

private:
    std::pmr::monotonic_buffer_resource resource_;
};

} // namespace cyrastra::support
