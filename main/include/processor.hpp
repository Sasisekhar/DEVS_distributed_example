#ifndef PROCESSOR_MODEL_HPP
#define PROCESSOR_MODEL_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/distributed/atomic.hpp"

using namespace cadmium;

struct procState {
    int num_arrivals;
    double avg_arrival_rate;
    double clock;

    explicit procState(): num_arrivals(0), avg_arrival_rate(0), clock(.0) {
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const procState& state) {
    out  << "{num_arrivals: " << state.num_arrivals;
    out << ", avg_arrival_rate: " << state.avg_arrival_rate;
    out << ", clock: " << state.clock << "}";
    return out;
}
#endif

class proc : public Atomic<procState> {
    public:

    //Declare your ports here
    Port<int> in;

    proc(const std::string id) : Atomic<procState>(id, procState()) {
        //Constructor of your atomic model. Initialize ports here.
        in = addInPort<int>("in");
    }

    // inernal transition
    void internalTransition(procState& state) const override {
        //your internal transition function goes here
    }

    // external transition
    void externalTransition(procState& state, double e) const override {
        //your external transition function hoes here

        state.num_arrivals++;
        state.clock += e;
        state.avg_arrival_rate = state.num_arrivals/state.clock;
    }
    
    
    // output function
    void output(const procState& state) const override {
        //your output function goes here
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const procState& state) const override {     
        return std::numeric_limits<double>::infinity();
    }
};

#endif //PROCESSOR_MODEL_HPP