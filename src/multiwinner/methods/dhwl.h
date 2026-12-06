#pragma once

#include "dhwl_mat.h"
#include "methods.h"
#include "singlewinner/pairwise/method.h"

#include <list>
#include <memory>

class reweighted_condorcet : public multiwinner_method {
	private:
		std::shared_ptr<pairwise_method> base;

	public:
		council_t get_council(const election_t & ballots,
			size_t num_candidates, size_t council_size) const;

		std::string name() const {
			return ("DHwL(" + base->name() + ")");
		}

		reweighted_condorcet(std::shared_ptr<pairwise_method> base_in) {
			base = base_in;
		}

};