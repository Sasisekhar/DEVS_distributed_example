#ifndef GENERATOR_MODEL_HPP
#define GENERATOR_MODEL_HPP

#include <random>
#include <iostream>
#include "cadmium/modeling/distributed/atomic.hpp"

using namespace cadmium;

struct genrState {
    int value;

    explicit genrState(): value(0){
    }
};

#ifndef NO_LOGGING
std::ostream& operator<<(std::ostream &out, const genrState& state) {
    out  << "{value: " << state.value << "}";
    return out;
}
#endif

class genr : public Atomic<genrState> {
    public:

    //Declare your ports here
    Port<int> out;
    // Port<double> outD;

    genr(const std::string id) : Atomic<genrState>(id, genrState()) {
        //Constructor of your atomic model. Initialize ports here.
        out = addOutPort<int>("out");
        // outD = addOutPort<double>("outDouble");
    }

    // inernal transition
    void internalTransition(genrState& state) const override {
        //your internal transition function goes here
        state.value++;
    }

    // external transition
    void externalTransition(genrState& state, double e) const override {
        //your external transition function hoes here
    }
    
    
    // output function
    void output(const genrState& state) const override {
        //your output function goes here
        out->addMessage(state.value);

        // outD->addMessage((double)50.367);
    }

    // time_advance function
    [[nodiscard]] double timeAdvance(const genrState& state) const override {     
        return 1;
    }
};

#endif //GENERATOR_MODEL_HPP