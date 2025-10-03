#pragma once

template<typename T>
struct RemoveReference {
    using type = T;
};

template<typename T>
struct RemoveReference<T&> {
    using type = T;
};

template<typename T>
struct RemoveReference<T&&> {
    using type = T;
};

template<typename T>
using RemoveReferenceT = typename RemoveReference<T>::type;

template<typename T>
struct RemoveConst {
    using type = T;
};

template<typename T>
struct RemoveConst<const T> {
    using type = T;
};

template<typename T>
using RemoveConstT = typename RemoveConst<T>::type;

template<typename T>
struct RemoveVolatile {
    using type = T;
};

template<typename T>
struct RemoveVolatile<volatile T> {
    using type = T;
};

template<typename T>
using RemoveVolatileT = typename RemoveVolatile<T>::type;

template<typename T>
using RemoveCVT = RemoveVolatileT<RemoveConstT<T>>;

template<typename T>
using RemoveCVRefT = RemoveCVT<RemoveReferenceT<T>>;

template<typename T, typename U>
struct IsSame {
    static constexpr bool value = false;
};

template<typename T>
struct IsSame<T, T> {
    static constexpr bool value = true;
};

template<typename T, typename U>
constexpr bool IsSameV = IsSame<T, U>::value;

template<typename T>
struct IsVoid : IsSame<void, RemoveCVRefT<T>>{};

template<typename T>
constexpr bool IsVoidV = IsVoid<T>::value;

template<typename T> 
struct IsLvalueReference {
    static constexpr bool value = false;
};

template<typename T> 
struct IsLvalueReference<T&> {
    static constexpr bool value = true;
};

template<typename T>
constexpr bool IsLvalueReferenceV = IsLvalueReference<T>::value;
