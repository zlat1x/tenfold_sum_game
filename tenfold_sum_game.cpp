#include "tenfold_sum_game.h"
#include <iostream>

namespace tenfold_sum_game {
    game_state::game_state(long long first_value, long long second_value)
        : first(first_value),
        second(second_value),
        initial_sum(first_value + second_value),
        target_sum(initial_sum * 10),
        finished(false),
        winner_index(-1),
        total_moves(0) {}
}