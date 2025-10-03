#include <exception>
#include <memory>

#include "TypeTraits.hpp"

class Any {
public:
    Any() : ptr_(nullptr) {}

    template <typename T>
    Any(const T& value) : ptr_(std::make_unique<AnyType<T>>(value)) {}

    template <typename T>
    Any& operator=(const T& value) {
        ptr_ = std::make_unique<AnyType<T>>(value);
        return *this;
    }

    template <typename T>
    Any(T&& value) : ptr_(std::make_unique<AnyType<T>>(std::move(value))) {}

    template <typename T>
    Any& operator=(T&& value) {
        ptr_ = std::make_unique<AnyType<T>>(std::move(value));
        return *this;
    }

    template <typename T>
    explicit operator T&() {
        return Cast<T>();
    }

    template <typename T>
    explicit operator const T&() const {
        return Cast<T>();
    }

    template <typename T>
    T& Cast() {
        auto result = dynamic_cast<AnyType<RemoveCVRefT<T>>*>(ptr_.get());
        if (result == nullptr)
            throw std::bad_cast();

        return result->value;
    }

    template <typename T>
    const T& Cast() const {
        auto result = dynamic_cast<AnyType<RemoveCVRefT<T>>*>(ptr_.get());
        if (result == nullptr)
            throw std::bad_cast();

        return result->value;
    }

    ~Any() = default;

private:
    struct BaseAnyType {
        virtual ~BaseAnyType() = default;
        virtual std::unique_ptr<BaseAnyType> Copy() const = 0;
    };

    template <typename T>
    struct AnyType : BaseAnyType {
        AnyType() = default;

        AnyType(const T& val) : value(val) {} 
        AnyType& operator=(const T& val) {
            value = val;
            return *this;
        }

        AnyType(T&& val) : value(std::move(val)) {}
        AnyType& operator=(T&& val) {
            value = std::move(val);
            return *this;
        }

        ~AnyType() override = default;
        std::unique_ptr<BaseAnyType> Copy() const override {
            return std::make_unique<AnyType<T>>(value);
        }

        T value;
    };

    std::unique_ptr<BaseAnyType> ptr_;
};
