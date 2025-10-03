#pragma once

#include <cstddef>
#include <utility>

#include "TypeTraits.hpp"
#include "Utility.hpp"

template<typename... Types>
class Tuple;

template<typename Head, typename... Tail>
class Tuple<Head, Tail...> {
public:
    template<typename H, typename... T>
    Tuple(H&& head, T&&... tail) 
            : head_(std::forward<H>(head)), tail_(std::forward<T>(tail)...) {}
    
    template <std::size_t Index>
    decltype(auto) Get() & {
        if constexpr (Index == 0) {
            return head_;
        } else {
            return tail_.template Get<Index - 1>();
        }
    }

    template<std::size_t Index>
    decltype(auto) Get() const & {
        if constexpr (Index == 0) {
            return head_;
        } else {
            return tail_.template Get<Index - 1>();
        }
    }
    template<std::size_t Index>
    decltype(auto) Get() && {
        if constexpr(Index == 0) {
            if constexpr (IsLvalueReferenceV<Head>) {
                return head_;
            } else {
                return std::move(head_);
            }   
        } else {
            return std::move(tail_).template Get<Index - 1>();
        }
    }

private:
    Head head_;
    Tuple<Tail...> tail_;
};

template<typename Head>
class Tuple<Head> {
public:
    template<typename H>
    Tuple(H&& head) : head_(std::forward<H>(head)) {}

    template<std::size_t Index>
    Head& Get() & {
        static_assert(Index == 0, "Index out of range");
        return head_;
    }

    template<std::size_t Index>
    const Head& Get() const & {
        static_assert(Index == 0, "Index out of range");
        return head_;
    }
    template<std::size_t Index>
    decltype(auto) Get() && {
        static_assert(Index == 0, "Index out of range");
        if constexpr (IsLvalueReferenceV<Head>) {
            return head_;
        } else {
            return std::move(head_);
        }   
    }
    
private:
    Head head_;
};

template<>
class Tuple<> {
public:
    Tuple() = default;
};

namespace detail {
template<typename T>
struct TupleSizeHelper;

template<typename... Args>
struct TupleSizeHelper<Tuple<Args...>> {
    static constexpr std::size_t size() noexcept {
        return sizeof...(Args); 
    }
};
}

template<std::size_t Index, typename... Args>
decltype(auto) Get(Tuple<Args...>& t) {
    return t.template Get<Index>();
}

template<std::size_t Index, typename... Args>
decltype(auto) Get(Tuple<Args...>&& t) {
    return std::move(t).template Get<Index>();
}

template<typename TupleT>
constexpr std::size_t TupleSize() noexcept {
    return detail::TupleSizeHelper<RemoveCVRefT<TupleT>>::size();
} 

template<typename... Types>
Tuple<Types&...> Tie(Types&... references) {
    return {references...};
}

namespace detail {
template<typename F, typename TupleArgs, std::size_t... Indices>
decltype(auto) ApplyHelper(F&& functor, TupleArgs&& args, 
                           IndexSequence<Indices...>) {
    return Invoke(std::forward<F>(functor), 
                  Get<Indices>(std::forward<TupleArgs>(args))...);
}
}

template<typename F, typename TupleArgs>
decltype(auto) Apply(F&& functor, TupleArgs&& t) {
    return detail::ApplyHelper(std::forward<F>(functor), 
                               std::forward<TupleArgs>(t),
                               MakeIndexSequence<TupleSize<TupleArgs>()>{});
}
