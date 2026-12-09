#include "top_vote_path.h"

// To determine what candidates a given candidate A has a path to,
// we need to pick a possible candidate to extend the path into. This
// candidate must not have been picked before.

// Then we have to iterate over every subelection that imposes a constraint
// on the path, i.e. every subelection containing all candidates of
// a suffix of the path (and no candidate of any longer suffix).

// This is a pretty straightforward port of the Python code.

void top_vote_path::recurse_path(const std::vector<bool> & hopefuls,
	std::vector<size_t> & non_leaves, size_t leaf,
	const subelections & se,
	std::vector<bool> & has_path_to,
	std::vector<bool> & is_on_path) const {

	// Do some sanity checks. There must be at least one
	// non-leaf, and it must be on the path, but the leaf
	// can't be on the path yet, as the point is to find out
	// if the path can be extended to include the leaf.
	assert(non_leaves.size() > 0);
	assert(!is_on_path[leaf]);
	assert(is_on_path[*non_leaves.rbegin()]);

	size_t num_subelections = se.get_num_subelections(),
		   num_candidates = se.num_candidates;

	size_t i = 0;

	for (size_t subelection_idx = 0; subelection_idx <
		num_subelections; ++subelection_idx) {

		// The compiler should (I think) optimize these assignments
		// away.
		std::vector<bool> subelection =
			se.hopeful_power_set[subelection_idx];
		std::vector<double> subelection_first_prefs =
			se.first_pref_scores[subelection_idx];
		double subelection_voters = se.num_remaining_voters[
		 subelection_idx];
		size_t subelection_cands =
			se.num_remaining_candidates[subelection_idx];

		// To impose any constraint on the path, the subelection
		// must contain at least the last non-leaf (to be
		// *some* suffix) and the leaf (to test it). If it
		// doesn't, skip,
		if (!subelection[leaf] || !subelection[*non_leaves.rbegin()]) {
			continue;
		}

		// Find the first non-leaf candidate in the subelection.
		size_t first_inside_idx = subelection_cands; // sentinel value

		for (i = 0; i < non_leaves.size() &&
			first_inside_idx == subelection_cands; ++i) {
			if (subelection[non_leaves[i]]) {
				first_inside_idx = i;
			}
		}

		assert(i != subelection_cands);

		// Check that every subsequent candidate in the path is also
		// in the subelection. If there are "skips", then the
		// subelection doesn't correspond to a valid suffix set
		// and imposes no constraint.
		bool valid_suffix_set = true;
		for (i = first_inside_idx; i < non_leaves.size(); ++i) {
			valid_suffix_set &= subelection[non_leaves[i]];
		}

		if (!valid_suffix_set) {
			continue;
		}

		// Get the sum of first preferences over the suffix set.
		double Q_first_preferences = 0;

		for (i = first_inside_idx; i < non_leaves.size(); ++i) {
			Q_first_preferences +=
				subelection_first_prefs[non_leaves[i]];
		}

		// Let Q be the largest suffix set, |S| be the number of
		// candidates in the subelection, and v_S the number of
		// voters not indifferent between every candidate in the
		// subelection. Then the subelection imposes the constraint that
		// (sum first prefs over candidates X in Q: fpX) > v_S * |Q|/|S|.

		// If we fail a constraint, that indicates that the path we're
		// trying to build is non-viable, so return without recursing.
		size_t suffix_set_length = non_leaves.size() - first_inside_idx;

		if (subelection_cands * Q_first_preferences <=
			subelection_voters * suffix_set_length) {
			return;
		}
	}

	// If we get here, then every subelection that imposes a constraint
	// on our proposed extension passes. Mark that we have a path from
	// the root to the leaf and add the leaf to the path.
	has_path_to[leaf] = true;
	is_on_path[leaf] = true;
	non_leaves.push_back(leaf);

	// Recurse on every candidate that's not already on our path.
	for (size_t next_leaf = 0; next_leaf < num_candidates; ++next_leaf) {
		if (!hopefuls[next_leaf] || is_on_path[next_leaf]) {
			continue;
		}

		recurse_path(hopefuls, non_leaves, next_leaf, se,
			has_path_to, is_on_path);
	}

	// We're done recursing down this branch, so clean up.
	non_leaves.pop_back();
	is_on_path[leaf] = false;
}

std::vector<std::vector<bool> > top_vote_path::get_path_matrix(
	const std::vector<bool> & hopefuls,
	const subelections & se) const {

	size_t num_candidates = se.num_candidates;

	std::vector<std::vector<bool> > path_matrix(
		num_candidates, std::vector<bool>(
			num_candidates, false));

	for (size_t cand = 0; cand < num_candidates; ++cand) {

		if (!hopefuls[cand]) {
			continue;
		}

		for (size_t leaf_cand = 0; leaf_cand < num_candidates;
			++leaf_cand) {

			if (!hopefuls[leaf_cand]) {
				continue;
			}

			// Skip paths that we know can't happen.

			// 1. Irreflexivity makes A==>A impossible.
			if (cand == leaf_cand) {
				continue;
			}

			// 2. Antisymmetry makes A==>B impossible if
			//    we already have B==>A.

			if (path_matrix[leaf_cand][cand]) {
				continue;
			}

			std::vector<size_t> non_leaves = {cand};
			std::vector<bool> is_on_path(num_candidates, false);
			is_on_path[cand] = true;

			recurse_path(hopefuls, non_leaves, leaf_cand, se,
				path_matrix[cand], is_on_path);
		}
	}

	return path_matrix;
}

std::pair<ordering, bool> top_vote_path::elect_inner(
	const election_t & papers, const std::vector<bool> & hopefuls,
	int num_candidates, cache_map * cache, bool winner_only) const {

	// Calculate the subelections for the given papers. This will
	// default to fractional-rank.
	subelections se;
	se.count_subelections(papers, hopefuls, false);

	std::vector<std::vector<bool> > path_matrix =
		get_path_matrix(hopefuls, se);

	// Count the number of paths from each candidate.
	std::vector<double> scores(se.num_candidates, 0);

	for (size_t i = 0; i < se.num_candidates; ++i) {
		for (size_t j = 0; j < se.num_candidates; ++j) {
			if (path_matrix[i][j]) {
				++scores[i];
			}
		}
	}

	ordering outcome;

	for (size_t i = 0; i < (size_t)num_candidates; ++i) {
		outcome.insert(candscore(i, scores[i]));
	}

	return std::pair<ordering, bool>(outcome, false);
}
