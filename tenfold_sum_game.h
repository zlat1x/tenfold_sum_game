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
}