#pragma once
#include <list>
#include <memory>
#include "task.h"

class TTaskScheduler {
public:
    TTaskScheduler() = default;
    ~TTaskScheduler() = default;

    template<typename Function, typename ParameterType1=Space, typename ParameterType2=Space>
    std::shared_ptr<Task<Function, ParameterType1, ParameterType2>> add(const Function& function, const ParameterType1& param_1=Space{}, const ParameterType2& param_2=Space{}) {
        static_assert(std::is_copy_constructible_v<ParameterType1>);
        static_assert(std::is_copy_constructible_v<ParameterType2>);
        auto result = std::shared_ptr<Task<Function, ParameterType1, ParameterType2>>(new Task<Function, ParameterType1, ParameterType2>(function, param_1, param_2));
        tasks_.push_back(result);
        return result;
    }

    template<typename Type, typename Function, typename ParameterType1, typename ParameterType2>
    Type getResult(std::shared_ptr<Task<Function, ParameterType1, ParameterType2>> task) {
        return task->template GetResult<Type>();
    }

    template<typename Type, typename Function, typename ParameterType1, typename ParameterType2>
    FutureTaskResult<Type, Function, ParameterType1, ParameterType2> getFutureResult(std::shared_ptr<Task<Function, ParameterType1, ParameterType2>> task) {
        return FutureTaskResult<Type, Function, ParameterType1, ParameterType2>(task);
    }

    void executeAll() {
        for (auto &task: tasks_) {
            task->Execute();
        }
    }
private:
    std::list<std::shared_ptr<BaseTask>> tasks_;
};