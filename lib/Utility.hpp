#pragma once

#include <cstddef>

#include "TypeTraits.hpp"

template <typename F, typename... Args>
decltype(auto) Invoke(F&& functor, Args&&... args) {
    return std::forward<F>(functor)(std::forward<Args>(args)...);
}

template <typename R, typename C, typename T, typename... Args>
decltype(auto) Invoke(R C::* method, T&& object, Args&&... args) {
    return (std::forward<T>(object).*method)(std::forward<Args>(args)...);
}

template <typename R, typename C, typename T, typename... Args>
decltype(auto) Invoke(R C::* method, T* object, Args&&... args) {
    return (object->*method)(std::forward<Args>(args)...);
}

namespace detail {
    template <typename F, typename... Args>
    concept Invocable = requires(F&& functor, Args&&... args) {
        { Invoke(std::forward<F>(functor), std::forward<Args>(args)...) };
    };
}

template <typename F, typename... Args>
requires detail::Invocable<F, Args...>
using InvokeResultT = decltype(Invoke(std::declval<F>(), std::declval<Args>()...));

template <std::size_t... Other>
struct IndexSequence {
    static constexpr std::size_t size() noexcept {
        return sizeof...(Other);
    };
};

namespace detail {
template <std::size_t Index, std::size_t... Other>
struct IndexSequenceHelper 
    : IndexSequenceHelper<Index - 1, Index - 1, Other...> {};

template <std::size_t... Other>
struct IndexSequenceHelper<0, Other...> {
    using type = IndexSequence<Other...>;
};
}

template<std::size_t N>
using MakeIndexSequence = typename detail::IndexSequenceHelper<N>::type;

template<typename T>
T MakeCopy(const T& value) {
    return value;
}
