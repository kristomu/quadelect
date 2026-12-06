// A Range variant of STV. It goes like this:
// While the council has empty seats:
// 	1. Elect whoever has the greatest score and is not already elected.
// 	2. Reweight every ballot by max(0, (N-D(rN/R))/N)
// 		where N is number of voters, D is the Droop quota, r is
// 		that ballot's Range score for the winner, and R is the
// 		electorate's total (first round) score for the winner.

#pragma once

#include "methods.h"
#include <list>

class LRangeSTV : public multiwinner_method {
	private:
		std::vector<double> count_score(
			const election_t & ballots, size_t num_candidates,
			const std::list<double> & weights) const;

		ordering get_possible_winners(
			const election_t & ballots, size_t num_candidates,
			const std::list<double> & weights) const;

		int elect_next(election_t & altered_ballots,
			std::vector<bool> & elected,
			size_t num_candidates, size_t council_size) const;

	public:
		council_t get_council(const election_t & ballots,
			size_t num_candidates, size_t council_size) const;

		std::string name() const {
			return ("?Linear Range STV");
		}
};
