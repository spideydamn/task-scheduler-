#pragma once
#include "space.h"

class any {
public:
    template<typename Type>
    explicit any(const Type& value) : held_(new holder<Type>(value)) {}

    template<typename Type>
    any& operator=(const Type& value) {
        if (static_cast<holder<Type>*>(held_.get())->value != value) {
            held_ = std::shared_ptr<holder<Type>>(new holder<Type>(value));
        }
        return *this;
    }

    any() : held_(new holder<Space>(Space{})) {}

    ~any() = default;

    template<typename Type>
    Type cast() const {
        return static_cast<holder<Type>*>(held_.get())->value;
    }
private:
    class base_holder {
    public:
        virtual ~base_holder() = default;
    };

    template<typename Type>
    class holder: public base_holder {
    public:
        explicit holder(const Type& given_value) : value(given_value) {}
        Type value;
    };

    std::shared_ptr<base_holder> held_;
};