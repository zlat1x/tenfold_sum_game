#include "tenfold_sum_game.h"
#include <iostream>
#include <climits>

namespace tenfold_sum_game {
    game_state::game_state(long long first_value, long long second_value)
        : first(first_value),
        second(second_value),
        initial_sum(first_value + second_value),
        target_sum(initial_sum * 10),
        finished(false),
        winner_index(-1),
        total_moves(0) {}

    namespace {
        long long current_sum(const game_state& state) {
            return state.first + state.second;
        }

        void fill_order_for_player(int player_index, action_kind (&order)[3]) {
            switch (player_index) {
                case 0:
                    order[0] = action_kind::add_one;
                    order[1] = action_kind::multiply_two;
                    order[2] = action_kind::divide_three;
                    break;
                case 1:
                    order[0] = action_kind::multiply_two;
                    order[1] = action_kind::divide_three;
                    order[2] = action_kind::add_one;
                    break;
                default:
                    order[0] = action_kind::divide_three;
                    order[1] = action_kind::add_one;
                    order[2] = action_kind::multiply_two;
                    break;
            }
        }

        bool can_use_divide_three(const game_state& state) {
            return (state.first % 3 == 0) || (state.second % 3 == 0);
        }

        action_kind choose_action(const game_state& state,
                                action_kind last_action,
                                int player_index) {
            action_kind order[3];
            fill_order_for_player(player_index, order);

            for (int i = 0; i < 3; ++i) {
                action_kind candidate = order[i];
                if (candidate == last_action) {
                    continue;
                }
                if (candidate == action_kind::divide_three && !can_use_divide_three(state)) {
                    continue;
                }
                return candidate;
            }

            if (last_action != action_kind::add_one) {
                return action_kind::add_one;
            }
            return action_kind::multiply_two;
        }

        int choose_index(const game_state& state,
                        action_kind action,
                        int last_index) {
            if (action == action_kind::divide_three) {
                bool first_ok = (state.first % 3 == 0);
                bool second_ok = (state.second % 3 == 0);

                if (first_ok && !second_ok) {
                    return 0;
                }
                if (!first_ok && second_ok) {
                    return 1;
                }
                if (first_ok && second_ok) {
                    return last_index == 0 ? 1 : 0;
                }
                return 0;
            }

            return last_index == 0 ? 1 : 0;
        }

        void apply_action(game_state& state,
                        action_kind action,
                        int index,
                        int player_index) {
            long long& chosen = (index == 0) ? state.first : state.second;
            const long long before_first = state.first;
            const long long before_second = state.second;

            ++state.total_moves;

            const char* number_name = (index == 0) ? "first" : "second";

            switch (action) {
                case action_kind::add_one:
                    chosen += 1;
                    std::cout << "Move " << state.total_moves << ": player "
                            << (player_index + 1)
                            << " added 1 to " << number_name;
                    break;
                case action_kind::multiply_two:
                    chosen *= 2;
                    std::cout << "Move " << state.total_moves << ": player "
                            << (player_index + 1)
                            << " multiplied " << number_name << " by 2";
                    break;
                case action_kind::divide_three:
                    chosen /= 3;
                    std::cout << "Move " << state.total_moves << ": player "
                            << (player_index + 1)
                            << " divided " << number_name << " by 3";
                    break;
                default:
                    break;
            }

            std::cout << "  [" << before_first << ", " << before_second << "] -> ["
                    << state.first << ", " << state.second << "]\n";
        }

        bool reached_target(const game_state& state) {
            return current_sum(state) >= state.target_sum;
        }

    } 

    player_task make_player(game_state& state, int player_index) {
        action_kind last_action = action_kind::none;
        int last_index = 1; 

        while (!state.finished) {
            const action_kind action = choose_action(state, last_action, player_index);
            const int index = choose_index(state, action, last_index);

            apply_action(state, action, index, player_index);

            last_action = action;
            last_index = index;

            if (reached_target(state)) {
                state.finished = true;
                state.winner_index = player_index;

                std::cout << "Player " << (player_index + 1)
                        << " wins! Sum = " << current_sum(state)
                        << ", target = " << state.target_sum << ".\n";

                co_return;
            }

            co_await 0;
        }

        co_return;
    }
}