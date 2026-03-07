#ifndef SAMPLE_TOP_HPP
#define SAMPLE_TOP_HPP

#include "cadmium/modeling/distributed/coupled.hpp"
#include "generator.hpp"
#include "processor.hpp"

using namespace cadmium;

struct top_coupled : public Coupled {

    /**
     * Constructor function for the top model.
     * @param id ID of the top model.
     */
    top_coupled(const std::string& id) : Coupled(id) {
        auto G = addComponent<genr>("genr");
        auto P = addComponent<proc>("transd");

        addCoupling(G->out, P->in);
    }
};

#endif