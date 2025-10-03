#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Any.hpp"
#include "TypeTraits.hpp"
#include "Tuple.hpp"
#include "Utility.hpp"

class TTaskScheduler;

namespace detail {
struct BaseTask {
    virtual ~BaseTask() = default;
    virtual void Calculate() = 0;
    virtual Any& result() = 0;
    virtual bool calculated() = 0;
};  

template<typename Functor, typename... Args>
class Task : public BaseTask {
public:
    Task(Functor functor, Args&&... args) 
        : functor_(std::move(functor)),
          args_(std::forward<Args>(args)...),
          calculated_(false) {}

    void Calculate() override {
        if (calculated_)
            return;
        calculated_ = true;
        result_ = Apply(functor_, std::move(args_));
    }

    Any& result() override {
        return result_;
    }
    bool calculated() override {
        return calculated_;
    }

private:
    Functor functor_;
    Tuple<Args...> args_;
    Any result_;
    bool calculated_;
};

class TaskId {
public:
    std::size_t id() const {
        return id_;
    }
    operator std::size_t() const {
        return id_;
    }

private:
    TaskId(std::size_t id) : id_(id) {}
    std::size_t id_;

    friend TTaskScheduler;
};

template <typename T>
class FutureResult {
public:
    FutureResult(BaseTask* t) : task(t) {};
    operator T&() {
        return task->result().template Cast<T>();
    }
    operator const T&() const {
        return task->result().template Cast<T>();
    }

private:
    BaseTask* task;
};

struct EmptyT {};

template <>
struct FutureResult<void> {
public:
    FutureResult(BaseTask* t) : task(t) {};
    operator EmptyT&() {
        return task->result().template Cast<EmptyT>();
    }
    operator const EmptyT&() const {
        return task->result().template Cast<EmptyT>();
    }

private:
    BaseTask* task;
};
}

class TTaskScheduler {
public:
    TTaskScheduler() : is_sorted_(false) {}

    template <typename Functor, typename... Args>
    detail::TaskId add(Functor&& functor, Args&&... args) {
        if constexpr (IsVoidV<InvokeResultT<Functor, Args...>>) {
            auto invoker = [f = std::forward<Functor>(functor)](auto&&... a) {
                Invoke(f, std::forward<decltype(a)>(a)...); 
                return detail::EmptyT{};
            };
            return add_impl(std::move(invoker), std::forward<Args>(args)...);
        } else {
            return add_impl(std::forward<Functor>(functor), 
                            std::forward<Args>(args)...);
        }
    }

    template<typename T>
    T getResult(detail::TaskId id) {
        if (tasks_[id]->calculated())
            return tasks_[id]->result().template Cast<T>();
        if (!is_sorted_)
            TopologicallySort();
        for (std::size_t i : topology_order_) {
            if (!tasks_[i]->calculated())
                tasks_[i]->Calculate();
            if (i == id)
                break;
        }
        return tasks_[id]->result().template Cast<T>();
    }

    template<>
    void getResult<void>(detail::TaskId id) {
        if (tasks_[id]->calculated())
            return;
        if (!is_sorted_)
            TopologicallySort();
        for (std::size_t i : topology_order_) {
            if (!tasks_[i]->calculated())
                tasks_[i]->Calculate();
            if (i == id)
                break;
        }
    }

    template<typename T>
    detail::FutureResult<T> getFutureResult(detail::TaskId id) {
        is_sorted_ = false;
        graph_[id].push_back(tasks_.size());
        return detail::FutureResult<T>(tasks_[id].get());
    }

    void executeAll() {
        if (!is_sorted_)
            TopologicallySort();
        for (std::size_t id : topology_order_) {
            if (!tasks_[id]->calculated())
                tasks_[id]->Calculate();
        }
    }

private:
    template<typename Functor, typename... Args>
    detail::TaskId add_impl(Functor&& functor, Args&&... args) {
        std::size_t current_task_ = tasks_.size();
        if (is_sorted_) 
            topology_order_.push_back(current_task_);
        tasks_.emplace_back(
            std::make_unique<detail::Task<RemoveCVRefT<Functor>, Args...>>(
                std::forward<RemoveCVRefT<Functor>>(functor), 
                std::forward<Args>(args)...));
        graph_.emplace_back();
        return detail::TaskId(current_task_);
    }

    void RunDepthFindSearch(std::size_t id, std::vector<bool>& used) {
        used[id] = true;
        for (std::size_t to : graph_[id]) {
            if (!used[to])
                RunDepthFindSearch(to, used);
        }
        topology_order_.push_back(id);
    }

    void TopologicallySort() {
        std::vector<bool> used(tasks_.size());
        topology_order_.clear();
        for (std::size_t i = 0; i < tasks_.size(); ++i) {
            if (!used[i]) {
                RunDepthFindSearch(i, used);
            }
        }
        for (std::size_t i = 0; i < topology_order_.size() / 2; ++i) {
            std::swap(topology_order_[i], 
                      topology_order_[topology_order_.size() - 1 - i]);
        }
        is_sorted_ = true;
    }

    std::vector<std::unique_ptr<detail::BaseTask>> tasks_;

    std::vector<std::vector<std::size_t>> graph_;
    std::vector<std::size_t> topology_order_;

    bool is_sorted_;
};
