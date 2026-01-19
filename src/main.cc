#include <boost/sml.hpp>
#include <fmt/core.h>

#include "Logger.h"

namespace sml = boost::sml;

struct tracking {};
struct searching {};
struct keeping {};
struct idle {};

struct step {};

struct Conditions {
    bool c1{false};
    bool c2{false};
    bool c3{false};
    bool c4{false};
    bool c5{false};
    bool c6{false};
    bool c7{false};
    bool c8{false};
};

struct StateMachine {
    auto operator()() const {
        using namespace sml;

        auto on_tracking = [] { LOG_INFO("enter tracking"); };
        auto on_searching = [] { LOG_INFO("enter searching"); };
        auto on_keeping = [] { LOG_INFO("enter keeping"); };
        auto on_idle = [] { LOG_INFO("enter idle"); };

        auto is_c1 = [](const Conditions& c) { LOG_INFO("checking c1"); return c.c1; };
        auto is_c2 = [](const Conditions& c) { LOG_INFO("checking c2"); return c.c2; };
        auto is_c3 = [](const Conditions& c) { LOG_INFO("checking c3"); return c.c3; };
        auto is_c4 = [](const Conditions& c) { LOG_INFO("checking c4"); return c.c4; };
        auto is_c5 = [](const Conditions& c) { LOG_INFO("checking c5"); return c.c5; };
        auto is_c6 = [](const Conditions& c) { LOG_INFO("checking c6"); return c.c6; };
        auto is_c7 = [](const Conditions& c) { LOG_INFO("checking c7"); return c.c7; };
        auto is_c8 = [](const Conditions& c) { LOG_INFO("checking c8"); return c.c8; };

        return make_transition_table(
            *state<idle> + event<step> [is_c1] = state<tracking>,

            state<tracking> + event<step> [is_c3] = state<searching>,
            state<tracking> + event<step> [is_c6] = state<searching>,
            state<tracking> + event<step> [is_c5] = state<keeping>,
            state<tracking> + event<step> [is_c2] = state<idle>,

            state<searching> + event<step> [is_c4] = state<tracking>,
            state<searching> + event<step> [is_c8] = state<tracking>,
            state<searching> + event<step> [is_c2] = state<idle>,

            state<keeping> + event<step> [is_c7] = state<tracking>,
            state<keeping> + event<step> [is_c2] = state<idle>,

            state<tracking> + on_entry<_> / on_tracking,
            state<searching> + on_entry<_> / on_searching,
            state<keeping> + on_entry<_> / on_keeping,
            state<idle> + on_entry<_> / on_idle
        );
    }
};

int main() {
    LOG_INFO("Application started");

    Conditions cond{};
    sml::sm<StateMachine> sm{cond};

    cond.c1 = true;
    sm.process_event(step{});
    sm.process_event(step{});
    sm.process_event(step{});

    cond = Conditions{};
    cond.c3 = true;
    sm.process_event(step{});

    cond = Conditions{};
    cond.c4 = true;
    sm.process_event(step{});

    cond = Conditions{};
    cond.c5 = true;
    sm.process_event(step{});

    cond = Conditions{};
    cond.c7 = true;
    sm.process_event(step{});

    cond = Conditions{};
    cond.c6 = true;
    sm.process_event(step{});

    cond = Conditions{};
    cond.c2 = true;
    sm.process_event(step{});

    return 0;
}
