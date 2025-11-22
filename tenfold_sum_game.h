#pragma once

#include <coroutine>
#include <cstdint>
#include <exception>

namespace tenfold_sum_game {
    struct game_state {
        long long first;
        long long second;
        long long initial_sum;
        long long target_sum;
        bool finished;
        int winner_index;
        int total_moves;

        game_state(long long first_value, long long second_value);
    };

    enum class action_kind {
        none,
        add_one,
        multiply_two,
        divide_three
    };

    struct player_task {
        struct promise_type;
        using handle_type = std::coroutine_handle<promise_type>;

        player_task(player_task const&) = delete;
        player_task& operator=(player_task const&) = delete;

        player_task(player_task&& other) noexcept
            : coro(other.coro) {
            other.coro = nullptr;
        }

        player_task& operator=(player_task&& other) noexcept {
            if (this != &other) {
                if (coro) {
                    coro.destroy();
                }
                coro = other.coro;
                other.coro = nullptr;
            }
            return *this;
        }

        ~player_task() {
            if (coro) {
                coro.destroy();
            }
        }

        bool resume() {
            if (coro && !coro.done()) {
                coro.resume();
            }
            return coro && !coro.done();
        }

        bool is_done() const {
            return !coro || coro.done();
        }

        private:
        explicit player_task(handle_type h) : coro(h) {}

        handle_type coro = nullptr;

        friend struct promise_type;
    };

    struct player_task::promise_type {
        int stops = 0;

        void unhandled_exception() { std::terminate(); }

        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        void return_void() {}

        player_task get_return_object() {
            return player_task{handle_type::from_promise(*this)};
        }

        struct awaiter {
            promise_type* p;

            bool await_ready() const noexcept { return false; }

            bool await_suspend(handle_type) noexcept {
                if (p) {
                    ++(p->stops);
                }
                return true; 
            }

            void await_resume() const noexcept {}
        };

        awaiter await_transform(int) noexcept {
            return awaiter{this};
        }
    };

    player_task make_player(game_state& state, int player_index);

    void run_game();
}