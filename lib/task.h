#pragma once
#include "any.h"

class BaseFutureTaskResult {};

class BaseTask {
public:
    virtual void Execute() = 0;
};

template<typename Function, typename ParameterType1=Space, typename ParameterType2=Space>
class Task: public BaseTask {
public:
    explicit Task(Function function, const ParameterType1& param_1=Space{}, const ParameterType2& param_2=Space{}): function_(function), param_1_(param_1), param_2_(param_2), is_executed_(false) {};

    ~Task() = default;

    void Execute() override {
        if constexpr (std::is_same<ParameterType1, Space>::value) {
            result_ = function_();
            return;
        } else if constexpr (std::is_same<ParameterType2, Space>::value) {
            if constexpr(std::derived_from<ParameterType2, BaseFutureTaskResult>) {
                result_ = f(param_1_.GetResult());
                return;
            }
            result_ = function_(param_1_);
            return;
        } else {
            if constexpr (std::derived_from<ParameterType1, BaseFutureTaskResult> && std::derived_from<ParameterType2, BaseFutureTaskResult>) {
                result_ = function_(param_1_.GetResult(), param_2_.GetResult());
                return;
            } else if constexpr (std::derived_from<ParameterType1, BaseFutureTaskResult>) {
                result_ = function_(param_1_.GetResult(), param_2_);
                return;
            } else if constexpr (std::derived_from<ParameterType2, BaseFutureTaskResult>) {
                result_ = function_(param_1_, param_2_.GetResult());
                return;
            } else {
                result_ = function_(param_1_, param_2_);
            }
        }
    }

    template<typename Type>
    Type GetResult() {
        if (!is_executed_) {
            Execute();
            is_executed_ = true;
        }
        return result_.cast<Type>();
    };
private:
    Function function_;
    ParameterType1 param_1_;
    ParameterType2 param_2_;
    bool is_executed_;
    any result_;
};


template<typename Type, typename Function, typename ParameterType1=Space, typename ParameterType2=Space>
class FutureTaskResult: public BaseFutureTaskResult {
public:
    explicit FutureTaskResult(std::shared_ptr<Task<Function, ParameterType1, ParameterType2>> task) : task_(task) {}

    ~FutureTaskResult() = default;

    Type GetResult() {
        return task_->template GetResult<Type>();
    }
private:
    std::shared_ptr<Task<Function, ParameterType1, ParameterType2>> task_;
};