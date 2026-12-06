#include "top_vote_path.h"

#include "resistant/subelections.h"

std::pair<ordering, bool> top_vote_path::elect_inner(
	const election_t & papers, const std::vector<bool> & hopefuls,
	int num_candidates, cache_map * cache, bool winner_only) const {

	// Stub to check that tests will fail.

	ordering outcome;

	for (size_t i = 0; i < (size_t)num_candidates; ++i) {
		outcome.insert(candscore(i, i));
	}

	return std::pair<ordering, bool>(outcome, false);
}