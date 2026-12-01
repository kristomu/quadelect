#include "quota_helper.h"

void quota_helper::add_method_scores(const combo::it & start,
	const combo::it & end, score_aggregate & positive_valid) {

	if (is_droop_proportional(start, end)) {
		positive_valid.insert(1, 1000);
	} else {
		positive_valid.insert(1, -1000);
	}
}

bool quota_helper::is_droop_proportional(
	const combo::it & council_start,
	const combo::it & council_end) const {

	std::set<size_t> council(council_start, council_end);

	// Assumes that we can get the total weight from the first solid
	// coalition, i.e. that they're in sorted order. TODO, fix so that
	// if I change this later, it will trigger instead of silently fail.
	// Or get the total weight (num voters) from somewhere else.

	double total_weight = solid_coalitions.begin()->support;

	if (council_size == 0) {
		throw std::runtime_error("Quota helper: council size not set!");
	}

	for (auto cc_pos = solid_coalitions.begin();
		cc_pos != solid_coalitions.end(); ++cc_pos) {

		// See PSC-CLE.
		size_t minimum = ceil(cc_pos->support *
				(council_size + 1) / total_weight - 1);

		size_t elect_constraint = std::min(
				cc_pos->coalition.size(),
				minimum);

		if (elect_constraint == 0) {
			continue;
		}

		std::set<size_t> proposed_in_coalition;
		std::set_intersection(
			council.begin(), council.end(),
			cc_pos->coalition.begin(), cc_pos->coalition.end(),
			std::inserter(proposed_in_coalition,
				proposed_in_coalition.begin()));

		if (proposed_in_coalition.size() < elect_constraint) {
			return false;
		}
	}

	return true;
}