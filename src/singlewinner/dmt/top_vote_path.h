// Implement the monotone resistant set method, tentatively labeled
// "Top Vote Path" (TVP) for its use of paths of first preferences over
// different subelections.
// The election is a list of ballots: each ballot is a list containing
// the weight of the ballot, followed by the candidates in ranked order.

// Equal-rank has not been implemented. One way to do so would be to use
// fractional rank (where D>A=B>C gives half a point to A and B in the
// subelection {A, B, C}), but this produces surprising outcomes in
// certain cases.
// If a ballot equal-ranks every candidate in a subelection, it should
// be considered exhausted and thus ignored.

// Truncation should work, but the resulting method fails the Plurality
// criterion.

// The method should be monotone, as should Condorcet//TVP and Smith,TVP.
// For more information, see the proof note at
// https://munsterhjelm.no/km/voting/tvp/tvp_proof_note.pdf.

#pragma once

#include "singlewinner/method.h"

#include "resistant/subelections.h" // For the subelections class

class top_vote_path : public election_method {
	private:
		void recurse_path(const std::vector<bool> & hopefuls,
			std::vector<size_t> & non_leaves, size_t leaf,
			const subelections & se,
			std::vector<bool> & has_path_to,
			std::vector<bool> & is_on_path) const;

		std::vector<std::vector<bool> > get_path_matrix(
			const std::vector<bool> & hopefuls,
			const subelections & se) const;

	public:
		std::pair<ordering, bool> elect_inner(
			const election_t & papers,
			const std::vector<bool> & hopefuls,
			int num_candidates, cache_map * cache,
			bool winner_only) const;

		virtual std::string name() const {
			return "Top Vote Path";
		}
};
