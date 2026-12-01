#include "droop.h"
#include "tools/tools.h"

void spatial_droop_proportionality::prepare(
	const positions_election & p_e) {

	sorted_voters_pos.clear();
	candidates_pos.clear();

	// This must be 1D.

	if (p_e.candidates_pos.empty()
		|| p_e.voters_pos.empty()) {
		throw std::invalid_argument("spatial_droop_proportionality: "
			"Empty candidates or voter positions list!");
	}

	if (p_e.candidates_pos[0].size() != 1
		|| p_e.voters_pos[0].size() != 1) {
		throw std::invalid_argument("spatial_droop_proportionality: "
			"Candidate and voter positions must be 1D");
	}

	for (const std::vector<double> & pos:
		p_e.candidates_pos) {

		candidates_pos.push_back(pos[0]);
	}

	for (const std::vector<double> & pos:
		p_e.voters_pos) {

		sorted_voters_pos.push_back(pos[0]);
	}

	std::sort(sorted_voters_pos.begin(), sorted_voters_pos.end());
}

// Suppose the index is i + rem where i is an integer and rem is a
// fraction 0 <= rem < 1. Then this returns in_vector[i] * (1-rem) +
// in_vector[i+1] * rem.

double spatial_droop_proportionality::get_interpolated(
	std::vector<double> & in_vector, double idx) const {

	// Clamp to bounds
	if (idx < 0) {
		idx = 0;
	}

	if (idx >= in_vector.size() - 1) {
		idx = in_vector.size() - 1;
	}

	int idx_floor = idx;
	double rem = idx - idx_floor;

	if ((size_t)idx_floor + 1 == in_vector.size()) {
		return in_vector[idx_floor];
	}

	return in_vector[idx_floor] * (1-rem) +
		in_vector[idx_floor+1] * rem;
}


double spatial_droop_proportionality::get_error(
	const council_t & outcome) {

	size_t num_seats = outcome.size(),
		   num_voters = sorted_voters_pos.size();

	double error = 0;

	// We'll sort the elected candidates' positions
	// and then compare them to the k/(n+1)-th quantile
	// in turn. Note that this is (i+1) below because the
	// k is one-indexed whereas i is zero-indexed.

	// E.g. for a single seat, the best position is 1/2,
	// the median voter, but i=0 at that point.

	std::vector<double> sorted_outcome_pos;

	for (const auto cand_idx: outcome) {
		sorted_outcome_pos.push_back(candidates_pos[cand_idx]);
	}

	std::sort(sorted_outcome_pos.begin(), sorted_outcome_pos.end());

	for (size_t i = 0; i < num_seats; ++i) {
		double ideal_pos = get_interpolated(sorted_voters_pos,
				num_voters * (i+1)/(num_seats + 1.0));

		error += square(ideal_pos - sorted_outcome_pos[i]);
	}

	// Return Euclidean distance. Squared Euclidean distance is
	// also a possibility.
	return sqrt(error);
}
